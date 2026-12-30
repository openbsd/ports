COMMENT =		lightweight C library for fast bi-directional websockets

GH_ACCOUNT =		warmcat
GH_PROJECT =		libwebsockets
#GH_TAGNAME =		v5.1.0
GH_COMMIT =		7e1dcf78280e6996836012c3c086e71ae8c0c944
DISTNAME =		libwebsockets-5.1.0pl20261229

SHARED_LIBS =		websockets 11.1

CATEGORIES =		www

HOMEPAGE =		https://libwebsockets.org

# MIT
PERMIT_PACKAGE =	Yes

WANTLIB +=		crypto execinfo m pthread ssl uv

LIB_DEPENDS =		devel/libuv

MODULES =		devel/cmake

CONFIGURE_ARGS +=	-DDISABLE_WERROR=ON \
			-DLWS_WITH_LIBUV=ON

# while openssl/compatible are used by default, if HTTP/3 is enabled the
# cmake config pushes towards using GnuTLS instead unless config is changed
# to use mbedTLS, BearSSL, Boring, AWSLC, etc.
CONFIGURE_ARGS +=	-DLWS_WITH_HTTP3=OFF \
			-DLWS_ROLE_QUIC=ON

# from TESTAPPS/TEST_SERVER. we want them built for "make test" but
# don't seem all that useful to install?
post-install:
	cd ${PREFIX}/bin; rm libwebsockets-test-* lws-crypto-susvalid
	rm -r ${PREFIX}/share/libwebsockets-test-server

.include <bsd.port.mk>
