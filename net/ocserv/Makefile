COMMENT=	server implementing the AnyConnect SSL VPN protocol

VERSION = 	1.6.0
DISTNAME=	ocserv-${VERSION}
EXTRACT_SUFX=	.tar.gz

CATEGORIES=	net

HOMEPAGE=	https://ocserv.openconnect-vpn.net/

MAINTAINER =	Renaud Allard <renaud@allard.it>

# GPLv2+
PERMIT_PACKAGE=	Yes

# Uses nettle
COMPILER=	base-clang ports-gcc
COMPILER_LANGS=	c

WANTLIB+=	c ev gnutls llhttp lz4 nettle oath pam protobuf-c
WANTLIB+=	radcli readline talloc

SITES=		https://gitlab.com/openconnect/ocserv/-/archive/${VERSION}/

MODULES=	devel/meson \
		lang/ruby
MODRUBY_RUNDEP=	No

BUILD_DEPENDS=	devel/gperf \
		textproc/groff \
		textproc/ruby-ronn
LIB_DEPENDS=	archivers/lz4 \
		devel/libev \
		devel/libtalloc \
		devel/protobuf-c \
		net/radcli>=1.2.5 \
		security/gnutls \
		security/oath-toolkit \
		security/openpam \
		www/llhttp
TEST_DEPENDS=	net/openconnect \
		shells/bash \
		sysutils/coreutils \
		textproc/gsed

CONFIGURE_ARGS=	-Dgeoip=disabled \
		-Dgssapi=disabled \
		-Dlibnl=disabled \
		-Dlocal-llhttp=false \
		-Dmaxmind=disabled \
		-Dnamespaces=disabled \
		-Dseccomp=disabled \
		-Dsock-diag=disabled \
		-Dsystemd=disabled

CONFIGURE_ENV=	CPPFLAGS="-I${LOCALBASE}/include" \
		LDFLAGS="-L${LOCALBASE}/lib"

TEST_ENV=	OPENCONNECT=${LOCALBASE}/sbin/openconnect

post-extract:
	find ${WRKSRC}/tests -type f -perm -+x -exec \
	    sed -i 's,#!/bin/bash,#!${LOCALBASE}/bin/bash,' {} +
	sed -i 's,/etc/ocserv,${SYSCONFDIR}/ocserv,' \
	    ${WRKSRC}/doc/ocpasswd.8.md \
	    ${WRKSRC}/doc/ocserv.8.md \
	    ${WRKSRC}/doc/sample.config \
	    ${WRKSRC}/src/ocpasswd/ocpasswd.c

# the man page embeds sample.config, so substitute it before the build
pre-configure:
	ln -sf ${LOCALBASE}/bin/ronn${MODRUBY_BINREV} ${WRKDIR}/bin/ronn
	${SUBST_CMD} ${WRKSRC}/doc/sample.config

post-install:
	${INSTALL_DATA_DIR} ${PREFIX}/share/examples/ocserv
	cd ${WRKSRC}/doc; ${INSTALL_DATA} profile.xml sample.config \
	    sample.passwd ${PREFIX}/share/examples/ocserv/
	mv ${PREFIX}/libexec/ocserv-fw ${PREFIX}/share/examples/ocserv/

# XXX server-cert-ed25519, server-cert-rsa-pss, owasp-headers are known to fail.
# These tests use socket_wrapper, which is not in ports.
pre-test:
	ln -fs ${LOCALBASE}/bin/gtimeout ${WRKDIR}/bin/timeout
	ln -fs ${LOCALBASE}/bin/gsed ${WRKDIR}/bin/sed
	sed -i 's#\/bin\/true#\/usr\/bin\/true#g' ${WRKSRC}/tests/test-*

post-test:
	@[ `id -u` == 0 ] || printf \
	 "\n*** NOTE: ocserv has loopback tests which require root ***\n\n"

.include <bsd.port.mk>
