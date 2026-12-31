/*
 * OpenSSL SSL-plugin for purple
 *
 * Copyright (c) 2004, 2026 Brad Smith <brad@comstyle.com>
 *
 * Permission to use, copy, modify, and distribute this software for any
 * purpose with or without fee is hereby granted, provided that the above
 * copyright notice and this permission notice appear in all copies.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
 * WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
 * ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
 * WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
 * ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
 * OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
 */

#include "internal.h"
#include "certificate.h"
#include "debug.h"
#include "plugin.h"
#include "sslconn.h"
#include "util.h"
#include "version.h"

#define SSL_OPENSSL_PLUGIN_ID "ssl-openssl"

#include <openssl/bio.h>
#include <openssl/err.h>
#include <openssl/evp.h>
#include <openssl/pem.h>
#include <openssl/ssl.h>
#include <openssl/x509.h>
#include <openssl/x509_vfy.h>
#include <openssl/x509v3.h>

typedef struct
{
	SSL	*ssl;
	guint	handshake_handler;
	guint	handshake_timer;
	PurpleInputCondition handshake_cond;
	guchar	*pending;
	size_t	pending_len;
	size_t	ahead;
} PurpleSslOpensslData;

#define PURPLE_SSL_OPENSSL_DATA(gsc) ((PurpleSslOpensslData *)gsc->private_data)

static SSL_CTX *ssl_ctx = NULL;

/* CA certificates registered as trusted by libpurple */
static X509_STORE *ca_store = NULL;

static PurpleCertificateScheme x509_openssl;

#define X509_OPENSSL_DATA(pcrt) ((X509 *)(pcrt)->data)

static void ssl_openssl_handshake_cb(gpointer, gint, PurpleInputCondition);

/*
 * log and empty the OpenSSL error queue
 */
static void
ssl_openssl_log_errors(const char *what)
{
	unsigned long err;
	char buf[256];

	while ((err = ERR_get_error()) != 0) {
		ERR_error_string_n(err, buf, sizeof(buf));
		purple_debug_error("openssl", "%s: %s\n", what, buf);
	}
}

/*
 * ssl_openssl_init
 */
static gboolean
ssl_openssl_init(void)
{
	return (TRUE);
}

/*
 * ssl_openssl_uninit
 */
static void
ssl_openssl_uninit(void)
{
}

static void
ssl_openssl_fail(PurpleSslConnection *gsc, PurpleSslErrorType error)
{
	if (gsc->error_cb != NULL)
		gsc->error_cb(gsc, error, gsc->connect_cb_data);

	purple_ssl_close(gsc);
}

static void
ssl_openssl_verified_cb(PurpleCertificateVerificationStatus st,
    gpointer userdata)
{
	PurpleSslConnection *gsc = (PurpleSslConnection *)userdata;

	if (st == PURPLE_CERTIFICATE_VALID)
		gsc->connect_cb(gsc->connect_cb_data, gsc, PURPLE_INPUT_READ);
	else
		ssl_openssl_fail(gsc, PURPLE_SSL_CERTIFICATE_INVALID);
}

static void
ssl_openssl_handshake_input(PurpleSslConnection *gsc, PurpleInputCondition cond)
{
	PurpleSslOpensslData *openssl_data = PURPLE_SSL_OPENSSL_DATA(gsc);

	if (openssl_data->handshake_handler) {
		if (openssl_data->handshake_cond == cond)
			return;
		purple_input_remove(openssl_data->handshake_handler);
	}

	openssl_data->handshake_cond = cond;
	openssl_data->handshake_handler = purple_input_add(gsc->fd, cond,
	    ssl_openssl_handshake_cb, gsc);
}

/*
 * ssl_openssl_handshake_cb
 */
static void
ssl_openssl_handshake_cb(gpointer data, gint source, PurpleInputCondition cond)
{
	PurpleSslConnection *gsc = (PurpleSslConnection *)data;
	PurpleSslOpensslData *openssl_data = PURPLE_SSL_OPENSSL_DATA(gsc);
	GList *peers;
	int ret, err = SSL_ERROR_NONE;

	/*
	 * do the negotiation that sets up the SSL connection between
	 * here and there.
	 */
	ERR_clear_error();
	ret = SSL_connect(openssl_data->ssl);
	if (ret <= 0) {
		err = SSL_get_error(openssl_data->ssl, ret);

		if (err == SSL_ERROR_WANT_READ) {
			ssl_openssl_handshake_input(gsc, PURPLE_INPUT_READ);
			return;
		}
		if (err == SSL_ERROR_WANT_WRITE) {
			ssl_openssl_handshake_input(gsc, PURPLE_INPUT_WRITE);
			return;
		}
	}

	if (openssl_data->handshake_handler) {
		purple_input_remove(openssl_data->handshake_handler);
		openssl_data->handshake_handler = 0;
	}

	if (ret <= 0) {
		purple_debug_error("openssl", "SSL_connect failed: %d\n", err);
		ssl_openssl_log_errors("SSL_connect");
		ssl_openssl_fail(gsc, PURPLE_SSL_HANDSHAKE_FAILED);
		return;
	}

	purple_debug_info("openssl", "Connected to %s using %s, %s\n",
	    gsc->host ? gsc->host : "(null)", SSL_get_version(openssl_data->ssl),
	    SSL_get_cipher_name(openssl_data->ssl));

	/*
	 * purple_certificate_verify() does not call back if it is missing
	 * any of these, so fail here instead.
	 */
	peers = purple_ssl_get_peer_certificates(gsc);
	if (gsc->verifier == NULL || gsc->host == NULL || peers == NULL) {
		purple_debug_error("openssl",
		    "Unable to verify the peer: no %s\n",
		    gsc->verifier == NULL ? "verifier" :
		    gsc->host == NULL ? "host name" : "certificate");
		purple_certificate_destroy_list(peers);
		ssl_openssl_fail(gsc, PURPLE_SSL_CERTIFICATE_INVALID);
		return;
	}

	/* gsc can be gone once this returns */
	purple_certificate_verify(gsc->verifier, gsc->host, peers,
	    ssl_openssl_verified_cb, gsc);
	purple_certificate_destroy_list(peers);
}

static gboolean
ssl_openssl_start_handshake_cb(gpointer data)
{
	PurpleSslConnection *gsc = (PurpleSslConnection *)data;
	PurpleSslOpensslData *openssl_data = PURPLE_SSL_OPENSSL_DATA(gsc);

	openssl_data->handshake_timer = 0;

	if (openssl_data->ssl == NULL) {
		ssl_openssl_fail(gsc, PURPLE_SSL_HANDSHAKE_FAILED);
		return (FALSE);
	}

	purple_debug_info("openssl", "Connecting to %s\n",
	    gsc->host ? gsc->host : "(null)");

	ssl_openssl_handshake_cb(gsc, gsc->fd, PURPLE_INPUT_READ);
	return (FALSE);
}

/*
 * ssl_openssl_connect
 *
 * given a socket, put an openssl connection around it.
 */
static void
ssl_openssl_connect(PurpleSslConnection *gsc)
{
	PurpleSslOpensslData *openssl_data;

	/*
	 * allocate some memory to store variables for the openssl connection.
	 * the memory comes zero'd from g_new0 so we don't need to null the
	 * pointers held in this struct.
	 */
	openssl_data = g_new0(PurpleSslOpensslData, 1);
	gsc->private_data = openssl_data;

	/*
	 * The caller does not have gsc yet, so errors must not be reported
	 * (and gsc freed) from here. Always leave that to the timer.
	 */
	openssl_data->handshake_timer = purple_timeout_add(0,
	    ssl_openssl_start_handshake_cb, gsc);

	/*
	 * allocate a new SSL object
	 */
	ERR_clear_error();
	openssl_data->ssl = SSL_new(ssl_ctx);
	if (openssl_data->ssl == NULL) {
		ssl_openssl_log_errors("SSL_new");
		return;
	}

	/*
	 * now we associate the file descriptor we have with the SSL connection
	 */
	if (SSL_set_fd(openssl_data->ssl, gsc->fd) == 0) {
		ssl_openssl_log_errors("SSL_set_fd");
		SSL_free(openssl_data->ssl);
		openssl_data->ssl = NULL;
		return;
	}

	/* SNI */
	if (gsc->host != NULL && !g_hostname_is_ip_address(gsc->host) &&
	    SSL_set_tlsext_host_name(openssl_data->ssl, gsc->host) != 1)
		ssl_openssl_log_errors("SSL_set_tlsext_host_name");
}

static void
ssl_openssl_close(PurpleSslConnection *gsc)
{
	PurpleSslOpensslData *openssl_data = PURPLE_SSL_OPENSSL_DATA(gsc);

	if (openssl_data == NULL)
		return;

	if (openssl_data->handshake_handler)
		purple_input_remove(openssl_data->handshake_handler);
	if (openssl_data->handshake_timer)
		purple_timeout_remove(openssl_data->handshake_timer);

	if (openssl_data->ssl != NULL) {
		/* Send a close notify, but do not wait for the peer's */
		if (SSL_is_init_finished(openssl_data->ssl))
			SSL_shutdown(openssl_data->ssl);
		SSL_free(openssl_data->ssl);
		ERR_clear_error();
	}

	g_free(openssl_data->pending);
	g_free(openssl_data);
	gsc->private_data = NULL;
}

/*
 * Set errno for a failed SSL_read() or SSL_write(). Returns 0 if the
 * connection was closed, otherwise -1.
 */
static int
ssl_openssl_io_error(SSL *ssl, int ret, const char *what)
{
	int saved_errno = errno;

	switch (SSL_get_error(ssl, ret)) {
	case SSL_ERROR_ZERO_RETURN:
		return (0);
	case SSL_ERROR_WANT_READ:
	case SSL_ERROR_WANT_WRITE:
		errno = EAGAIN;
		return (-1);
	case SSL_ERROR_SYSCALL:
		/*
		 * Some servers close the connection without sending a
		 * close notify. Treat it as a clean close.
		 */
		if (ERR_peek_error() == 0 && saved_errno == 0) {
			purple_debug_warning("openssl",
			    "%s: closed without a close notify\n", what);
			return (0);
		}
		break;
	default:
		saved_errno = 0;
		break;
	}

	if (saved_errno == 0)
		saved_errno = EIO;
	ssl_openssl_log_errors(what);
	purple_debug_error("openssl", "%s failed: %s\n", what,
	    g_strerror(saved_errno));
	errno = saved_errno;
	return (-1);
}

static size_t
ssl_openssl_read(PurpleSslConnection *gsc, void *data, size_t len)
{
	PurpleSslOpensslData *openssl_data = PURPLE_SSL_OPENSSL_DATA(gsc);
	int ret;

	if (openssl_data == NULL || openssl_data->ssl == NULL)
		return (0);

	ERR_clear_error();
	errno = 0;
	ret = SSL_read(openssl_data->ssl, data, MIN(len, G_MAXINT));
	if (ret <= 0)
		return (ssl_openssl_io_error(openssl_data->ssl, ret,
		    "SSL_read"));

	return (ret);
}

/*
 * Once SSL_write() wants a retry it must be given the same data, and at
 * least as much of it. Callers resend from their own buffer and can pass in
 * less than before, so keep a copy of the data to retry with.
 */
static size_t
ssl_openssl_write(PurpleSslConnection *gsc, const void *data, size_t len)
{
	PurpleSslOpensslData *openssl_data = PURPLE_SSL_OPENSSL_DATA(gsc);
	size_t s;
	int ret;

	if (openssl_data == NULL || openssl_data->ssl == NULL)
		return (0);

	/* Already sent by an earlier retry */
	if (openssl_data->ahead > 0) {
		s = MIN(openssl_data->ahead, len);
		openssl_data->ahead -= s;
		return (s);
	}

	ERR_clear_error();
	errno = 0;
	if (openssl_data->pending != NULL)
		ret = SSL_write(openssl_data->ssl, openssl_data->pending,
		    openssl_data->pending_len);
	else {
		/* No more than one record at a time */
		len = MIN(len, SSL3_RT_MAX_PLAIN_LENGTH);
		ret = SSL_write(openssl_data->ssl, data, len);
	}

	if (ret <= 0) {
		ret = ssl_openssl_io_error(openssl_data->ssl, ret,
		    "SSL_write");
		if (ret == -1 && errno == EAGAIN &&
		    openssl_data->pending == NULL) {
			openssl_data->pending = g_malloc(len);
			memcpy(openssl_data->pending, data, len);
			openssl_data->pending_len = len;
			errno = EAGAIN;
		}
		return (ret);
	}

	g_free(openssl_data->pending);
	openssl_data->pending = NULL;
	openssl_data->pending_len = 0;

	s = ret;
	if (s > len) {
		openssl_data->ahead = s - len;
		s = len;
	}

	return (s);
}

/************************************************************************/
/* X.509 functionality                                                  */
/************************************************************************/

/*
 * Wrap an X509 in a PurpleCertificate. Takes over the caller's reference.
 */
static PurpleCertificate *
x509_wrap(X509 *x)
{
	PurpleCertificate *crt;

	crt = g_new0(PurpleCertificate, 1);
	crt->scheme = &x509_openssl;
	crt->data = x;

	return (crt);
}

static GList *
ssl_openssl_peer_certs(PurpleSslConnection *gsc)
{
	PurpleSslOpensslData *openssl_data = PURPLE_SSL_OPENSSL_DATA(gsc);
	STACK_OF(X509) *chain;
	GList *peers = NULL;
	X509 *x;
	int i;

	if (openssl_data == NULL || openssl_data->ssl == NULL)
		return (NULL);

	/* On the client side this includes the peer's own certificate */
	chain = SSL_get_peer_cert_chain(openssl_data->ssl);
	for (i = 0; i < sk_X509_num(chain); i++) {
		x = sk_X509_value(chain, i);
		X509_up_ref(x);
		peers = g_list_append(peers, x509_wrap(x));
	}

	return (peers);
}

static PurpleCertificate *
x509_import_from_file(const gchar *filename)
{
	BIO *bio;
	X509 *x;

	g_return_val_if_fail(filename != NULL, NULL);

	purple_debug_info("openssl/x509", "Loading certificate from %s\n",
	    filename);

	ERR_clear_error();
	if ((bio = BIO_new_file(filename, "r")) == NULL) {
		ssl_openssl_log_errors(filename);
		return (NULL);
	}
	x = PEM_read_bio_X509(bio, NULL, NULL, NULL);
	BIO_free(bio);
	if (x == NULL) {
		ssl_openssl_log_errors(filename);
		return (NULL);
	}

	return (x509_wrap(x));
}

static GSList *
x509_importcerts_from_file(const gchar *filename)
{
	GSList *crts = NULL;
	unsigned long err;
	BIO *bio;
	X509 *x;

	g_return_val_if_fail(filename != NULL, NULL);

	purple_debug_info("openssl/x509", "Loading certificates from %s\n",
	    filename);

	ERR_clear_error();
	if ((bio = BIO_new_file(filename, "r")) == NULL) {
		ssl_openssl_log_errors(filename);
		return (NULL);
	}

	for (;;) {
		x = PEM_read_bio_X509(bio, NULL, NULL, NULL);
		if (x != NULL) {
			crts = g_slist_prepend(crts, x509_wrap(x));
			continue;
		}

		/* This is how the end of the file is reported */
		err = ERR_peek_last_error();
		if (err == 0 || (ERR_GET_LIB(err) == ERR_LIB_PEM &&
		    ERR_GET_REASON(err) == PEM_R_NO_START_LINE))
			break;

		/* Skip over a bad certificate */
		ssl_openssl_log_errors(filename);
	}
	ERR_clear_error();
	BIO_free(bio);

	return (crts);
}

static gboolean
x509_export_certificate(const gchar *filename, PurpleCertificate *crt)
{
	gboolean ret = FALSE;
	char *buf;
	long len;
	BIO *bio;

	g_return_val_if_fail(filename != NULL, FALSE);
	g_return_val_if_fail(crt != NULL, FALSE);
	g_return_val_if_fail(crt->scheme == &x509_openssl, FALSE);

	purple_debug_info("openssl/x509", "Exporting certificate to %s\n",
	    filename);

	ERR_clear_error();
	if ((bio = BIO_new(BIO_s_mem())) != NULL &&
	    PEM_write_bio_X509(bio, X509_OPENSSL_DATA(crt)) &&
	    (len = BIO_get_mem_data(bio, &buf)) > 0)
		ret = purple_util_write_data_to_file_absolute(filename, buf,
		    len);
	else
		ssl_openssl_log_errors("PEM_write_bio_X509");
	BIO_free(bio);

	return (ret);
}

static PurpleCertificate *
x509_copy_certificate(PurpleCertificate *crt)
{
	g_return_val_if_fail(crt != NULL, NULL);
	g_return_val_if_fail(crt->scheme == &x509_openssl, NULL);

	X509_up_ref(X509_OPENSSL_DATA(crt));

	return (x509_wrap(X509_OPENSSL_DATA(crt)));
}

static void
x509_destroy_certificate(PurpleCertificate *crt)
{
	if (crt == NULL)
		return;

	g_return_if_fail(crt->scheme == &x509_openssl);

	X509_free(X509_OPENSSL_DATA(crt));
	g_free(crt);
}

/*
 * Whether crt was issued and signed by issuer, which has to be a CA.
 */
static gboolean
x509_signed_by(PurpleCertificate *crt, PurpleCertificate *issuer)
{
	X509 *x, *ix;
	EVP_PKEY *pkey;
	gboolean ret;

	g_return_val_if_fail(crt != NULL, FALSE);
	g_return_val_if_fail(issuer != NULL, FALSE);
	g_return_val_if_fail(crt->scheme == &x509_openssl, FALSE);
	g_return_val_if_fail(issuer->scheme == &x509_openssl, FALSE);

	x = X509_OPENSSL_DATA(crt);
	ix = X509_OPENSSL_DATA(issuer);

	ERR_clear_error();
	ret = X509_check_issued(ix, x) == X509_V_OK &&
	    X509_check_ca(ix) != 0 &&
	    (pkey = X509_get0_pubkey(ix)) != NULL &&
	    X509_verify(x, pkey) == 1;
	ERR_clear_error();

	return (ret);
}

static GByteArray *
x509_digest(PurpleCertificate *crt, const EVP_MD *md)
{
	guchar buf[EVP_MAX_MD_SIZE];
	unsigned int len;
	GByteArray *hash;

	g_return_val_if_fail(crt != NULL, NULL);
	g_return_val_if_fail(crt->scheme == &x509_openssl, NULL);

	if (!X509_digest(X509_OPENSSL_DATA(crt), md, buf, &len)) {
		ssl_openssl_log_errors("X509_digest");
		return (NULL);
	}

	hash = g_byte_array_sized_new(len);
	g_byte_array_append(hash, buf, len);

	return (hash);
}

static GByteArray *
x509_sha1sum(PurpleCertificate *crt)
{
	return (x509_digest(crt, EVP_sha1()));
}

static GByteArray *
x509_sha256sum(PurpleCertificate *crt)
{
	return (x509_digest(crt, EVP_sha256()));
}

static gchar *
x509_name_to_string(const X509_NAME *name)
{
	gchar *ret = NULL;
	char *buf;
	long len;
	BIO *bio;

	if ((bio = BIO_new(BIO_s_mem())) == NULL)
		return (NULL);
	/* UTF-8, as is */
	if (X509_NAME_print_ex(bio, name, 0,
	    XN_FLAG_RFC2253 & ~ASN1_STRFLGS_ESC_MSB) >= 0) {
		len = BIO_get_mem_data(bio, &buf);
		ret = g_strndup(len > 0 ? buf : "", len > 0 ? len : 0);
	}
	BIO_free(bio);

	return (ret);
}

static gchar *
x509_dn(PurpleCertificate *crt)
{
	g_return_val_if_fail(crt != NULL, NULL);
	g_return_val_if_fail(crt->scheme == &x509_openssl, NULL);

	return (x509_name_to_string(
	    X509_get_subject_name(X509_OPENSSL_DATA(crt))));
}

static gchar *
x509_issuer_dn(PurpleCertificate *crt)
{
	g_return_val_if_fail(crt != NULL, NULL);
	g_return_val_if_fail(crt->scheme == &x509_openssl, NULL);

	return (x509_name_to_string(
	    X509_get_issuer_name(X509_OPENSSL_DATA(crt))));
}

static gchar *
x509_common_name(PurpleCertificate *crt)
{
	const X509_NAME *name;
	unsigned char *utf8 = NULL;
	gchar *ret = NULL;
	int i, len;

	g_return_val_if_fail(crt != NULL, NULL);
	g_return_val_if_fail(crt->scheme == &x509_openssl, NULL);

	name = X509_get_subject_name(X509_OPENSSL_DATA(crt));
	i = X509_NAME_get_index_by_NID(name, NID_commonName, -1);
	if (i < 0)
		return (NULL);

	len = ASN1_STRING_to_UTF8(&utf8,
	    X509_NAME_ENTRY_get_data(X509_NAME_get_entry(name, i)));
	if (len < 0) {
		ERR_clear_error();
		return (NULL);
	}

	/* Do not show a name that has been cut short by a NUL */
	if (memchr(utf8, '\0', len) == NULL)
		ret = g_strndup((char *)utf8, len);
	OPENSSL_free(utf8);

	return (ret);
}

static gboolean
x509_check_name(PurpleCertificate *crt, const gchar *name)
{
	X509 *x;
	int ret;

	g_return_val_if_fail(crt != NULL, FALSE);
	g_return_val_if_fail(crt->scheme == &x509_openssl, FALSE);
	g_return_val_if_fail(name != NULL, FALSE);

	x = X509_OPENSSL_DATA(crt);

	ERR_clear_error();
	if (g_hostname_is_ip_address(name))
		ret = X509_check_ip_asc(x, name, 0);
	else
		ret = X509_check_host(x, name, strlen(name), 0, NULL);
	ERR_clear_error();

	return (ret == 1);
}

static gboolean
x509_time_to_time_t(const ASN1_TIME *at, time_t *t)
{
	struct tm tm;

	memset(&tm, 0, sizeof(tm));
	if (at == NULL || !ASN1_TIME_to_tm(at, &tm)) {
		ERR_clear_error();
		return (FALSE);
	}
	*t = timegm(&tm);

	return (TRUE);
}

static gboolean
x509_times(PurpleCertificate *crt, time_t *activation, time_t *expiration)
{
	X509 *x;

	g_return_val_if_fail(crt != NULL, FALSE);
	g_return_val_if_fail(crt->scheme == &x509_openssl, FALSE);

	x = X509_OPENSSL_DATA(crt);

	if (activation != NULL &&
	    !x509_time_to_time_t(X509_get0_notBefore(x), activation))
		return (FALSE);
	if (expiration != NULL &&
	    !x509_time_to_time_t(X509_get0_notAfter(x), expiration))
		return (FALSE);

	return (TRUE);
}

static gboolean
x509_register_trusted_tls_cert(PurpleCertificate *crt, gboolean ca)
{
	X509 *x;

	g_return_val_if_fail(crt != NULL, FALSE);
	g_return_val_if_fail(crt->scheme == &x509_openssl, FALSE);

	/*
	 * Accepted peer certificates are handled by libpurple's cache, which
	 * ties them to a host name. Do not trust them for anything else.
	 */
	if (!ca)
		return (TRUE);

	x = X509_OPENSSL_DATA(crt);

	if (X509_check_ca(x) == 0) {
		purple_debug_error("openssl/x509",
		    "Refusing to set non-CA cert as trusted CA\n");
		return (FALSE);
	}

	ERR_clear_error();
	if (!X509_STORE_add_cert(ca_store, x)) {
		ssl_openssl_log_errors("X509_STORE_add_cert");
		return (FALSE);
	}

	return (TRUE);
}

/*
 * Verify a chain against the trusted CAs. Returns an X509_V_ error code and
 * the depth it was found at.
 */
static int
x509_verify_chain(X509 *x, STACK_OF(X509) *untrusted, unsigned long flags,
    int *depth)
{
	X509_STORE_CTX *ctx;
	int err = X509_V_ERR_UNSPECIFIED;

	*depth = 0;

	ERR_clear_error();
	if ((ctx = X509_STORE_CTX_new()) != NULL &&
	    X509_STORE_CTX_init(ctx, ca_store, x, untrusted) &&
	    X509_STORE_CTX_set_default(ctx, "ssl_server")) {
		X509_STORE_CTX_set_flags(ctx, flags);
		if (X509_verify_cert(ctx) == 1)
			err = X509_V_OK;
		else {
			err = X509_STORE_CTX_get_error(ctx);
			*depth = X509_STORE_CTX_get_error_depth(ctx);
			/* Never let a failure pass as success */
			if (err == X509_V_OK)
				err = X509_V_ERR_UNSPECIFIED;
		}
	}
	X509_STORE_CTX_free(ctx);
	ERR_clear_error();

	return (err);
}

static gboolean
x509_is_self_signed(X509 *x)
{
	EVP_PKEY *pkey;
	gboolean ret;

	ret = X509_NAME_cmp(X509_get_subject_name(x),
	    X509_get_issuer_name(x)) == 0 &&
	    (pkey = X509_get0_pubkey(x)) != NULL &&
	    X509_verify(x, pkey) == 1;
	ERR_clear_error();

	return (ret);
}

static void
x509_verify_cert(PurpleCertificateVerificationRequest *vrq,
    PurpleCertificateInvalidityFlags *flags)
{
	PurpleCertificate *crt = vrq->cert_chain->data;
	STACK_OF(X509) *untrusted;
	GList *l;
	X509 *x = X509_OPENSSL_DATA(crt);
	int depth, err;

	if (!x509_check_name(crt, vrq->subject_name)) {
		purple_debug_error("openssl/x509",
		    "Certificate is not valid for %s\n", vrq->subject_name);
		*flags |= PURPLE_CERTIFICATE_NAME_MISMATCH;
	}

	if ((untrusted = sk_X509_new_null()) == NULL) {
		*flags |= PURPLE_CERTIFICATE_INVALID_CHAIN;
		return;
	}
	for (l = vrq->cert_chain->next; l != NULL; l = l->next) {
		if (!sk_X509_push(untrusted, X509_OPENSSL_DATA(
		    (PurpleCertificate *)l->data))) {
			sk_X509_free(untrusted);
			*flags |= PURPLE_CERTIFICATE_INVALID_CHAIN;
			return;
		}
	}

	/*
	 * Only one error is reported, so ignore the dates at first. This
	 * way an expired certificate does not hide that it is untrusted.
	 */
	err = x509_verify_chain(x, untrusted, X509_V_FLAG_NO_CHECK_TIME,
	    &depth);
	if (err == X509_V_OK) {
		if (X509_cmp_current_time(X509_get0_notBefore(x)) > 0)
			*flags |= PURPLE_CERTIFICATE_NOT_ACTIVATED;
		else if (X509_cmp_current_time(X509_get0_notAfter(x)) < 0)
			*flags |= PURPLE_CERTIFICATE_EXPIRED;
		else
			err = x509_verify_chain(x, untrusted, 0, &depth);
	}
	sk_X509_free(untrusted);

	if (err == X509_V_OK)
		return;

	purple_debug_error("openssl/x509",
	    "Verification of %s failed at depth %d: %s\n", vrq->subject_name,
	    depth, X509_verify_cert_error_string(err));

	switch (err) {
	case X509_V_ERR_DEPTH_ZERO_SELF_SIGNED_CERT:
	case X509_V_ERR_SELF_SIGNED_CERT_IN_CHAIN:
	case X509_V_ERR_UNABLE_TO_GET_ISSUER_CERT:
	case X509_V_ERR_UNABLE_TO_GET_ISSUER_CERT_LOCALLY:
	case X509_V_ERR_UNABLE_TO_VERIFY_LEAF_SIGNATURE:
	case X509_V_ERR_CERT_UNTRUSTED:
		if (x509_is_self_signed(x))
			*flags |= PURPLE_CERTIFICATE_SELF_SIGNED;
		else
			*flags |= PURPLE_CERTIFICATE_CA_UNKNOWN;
		break;
	case X509_V_ERR_CERT_REVOKED:
		*flags |= PURPLE_CERTIFICATE_REVOKED;
		break;
	default:
		*flags |= PURPLE_CERTIFICATE_INVALID_CHAIN;
		break;
	}
}

static gboolean
x509_compare_pubkeys(PurpleCertificate *crt1, PurpleCertificate *crt2)
{
	EVP_PKEY *pkey1, *pkey2;
	gboolean ret;

	g_return_val_if_fail(crt1 != NULL && crt2 != NULL, FALSE);
	g_return_val_if_fail(crt1->scheme == &x509_openssl, FALSE);
	g_return_val_if_fail(crt2->scheme == &x509_openssl, FALSE);

	pkey1 = X509_get0_pubkey(X509_OPENSSL_DATA(crt1));
	pkey2 = X509_get0_pubkey(X509_OPENSSL_DATA(crt2));

	ret = pkey1 != NULL && pkey2 != NULL && EVP_PKEY_cmp(pkey1, pkey2) == 1;
	ERR_clear_error();

	return (ret);
}

static PurpleCertificateScheme x509_openssl = {
	"x509",					/* name */
	N_("X.509 Certificates"),		/* fullname */
	x509_import_from_file,			/* import_certificate */
	x509_export_certificate,		/* export_certificate */
	x509_copy_certificate,			/* copy_certificate */
	x509_destroy_certificate,		/* destroy_certificate */
	x509_signed_by,				/* signed_by */
	x509_sha1sum,				/* get_fingerprint_sha1 */
	x509_dn,				/* get_unique_id */
	x509_issuer_dn,				/* get_issuer_unique_id */
	x509_common_name,			/* get_subject_name */
	x509_check_name,			/* check_subject_name */
	x509_times,				/* get_times */
	x509_importcerts_from_file,		/* import_certificates */
	x509_register_trusted_tls_cert,		/* register_trusted_tls_cert */
	x509_verify_cert,			/* verify_cert */
	sizeof(PurpleCertificateScheme),	/* struct_size */
	x509_sha256sum,				/* get_fingerprint_sha256 */
	x509_compare_pubkeys			/* compare_pubkeys */
};

static PurpleSslOps ssl_ops = {
	ssl_openssl_init,
	ssl_openssl_uninit,
	ssl_openssl_connect,
	ssl_openssl_close,
	ssl_openssl_read,
	ssl_openssl_write,
	ssl_openssl_peer_certs,

	/* padding */
	NULL,
	NULL,
	NULL
};

static gboolean
plugin_load(PurplePlugin *plugin)
{
	ssl_ctx = SSL_CTX_new(TLS_client_method());
	ca_store = X509_STORE_new();
	if (ssl_ctx == NULL || ca_store == NULL) {
		ssl_openssl_log_errors("plugin_load");
		SSL_CTX_free(ssl_ctx);
		ssl_ctx = NULL;
		X509_STORE_free(ca_store);
		ca_store = NULL;
		return (FALSE);
	}

	/*
	 * libpurple can ask the user about a certificate, which can not be
	 * waited for here. It is verified once the handshake is done, before
	 * the connection is handed over.
	 */
	SSL_CTX_set_verify(ssl_ctx, SSL_VERIFY_NONE, NULL);

	/* Write retries are done from a copy of the data */
	SSL_CTX_set_mode(ssl_ctx, SSL_MODE_ENABLE_PARTIAL_WRITE |
	    SSL_MODE_ACCEPT_MOVING_WRITE_BUFFER);

#ifdef SSL_OP_IGNORE_UNEXPECTED_EOF
	SSL_CTX_set_options(ssl_ctx, SSL_OP_IGNORE_UNEXPECTED_EOF);
#endif

	if (!purple_ssl_get_ops())
		purple_ssl_set_ops(&ssl_ops);

	purple_certificate_register_scheme(&x509_openssl);

	return (TRUE);
}

static gboolean
plugin_unload(PurplePlugin *plugin)
{
	if (purple_ssl_get_ops() == &ssl_ops)
		purple_ssl_set_ops(NULL);

	purple_certificate_unregister_scheme(&x509_openssl);

	X509_STORE_free(ca_store);
	ca_store = NULL;
	SSL_CTX_free(ssl_ctx);
	ssl_ctx = NULL;

	return (TRUE);
}

static PurplePluginInfo info = {
	PURPLE_PLUGIN_MAGIC,
	PURPLE_MAJOR_VERSION,
	PURPLE_MINOR_VERSION,
	PURPLE_PLUGIN_STANDARD,				/* type */
	NULL,						/* ui_requirement */
	PURPLE_PLUGIN_FLAG_INVISIBLE,			/* flags */
	NULL,						/* dependencies */
	PURPLE_PRIORITY_DEFAULT,				/* priority */

	SSL_OPENSSL_PLUGIN_ID,				/* id */
	N_("OpenSSL"),					/* name */
	DISPLAY_VERSION,				/* version */

	N_("Provides SSL support through OpenSSL."),	/* description */
	N_("Provides SSL support through OpenSSL."),
	"OpenSSL",
	NULL,						/* homepage */

	plugin_load,					/* load */
	plugin_unload,					/* unload */
	NULL,						/* destroy */

	NULL,						/* ui_info */
	NULL,						/* extra_info */
	NULL,						/* prefs_info */
	NULL,						/* actions */

	/* padding */
	NULL,
	NULL,
	NULL,
	NULL
};

static void
init_plugin(PurplePlugin *plugin)
{
}

PURPLE_INIT_PLUGIN(ssl_openssl, init_plugin, info)
