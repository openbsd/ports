COMMENT =		OpenSSL based signcode utility

GH_ACCOUNT =		mtrojnar
GH_PROJECT =		osslsigncode
GH_TAGNAME =		2.16

CATEGORIES =		security

HOMEPAGE =		https://github.com/mtrojnar/osslsigncode

MAINTAINER =		Kevin Lo <kevlo@openbsd.org>

# GPLv3
PERMIT_PACKAGE =	Yes

WANTLIB =		c lib/eopenssl35/crypto lib/eopenssl35/ssl z

MODULES =		devel/cmake

BUILD_DEPENDS =		shells/bash-completion

# uses openssl/store.h and other API not provided by LibreSSL
LIB_DEPENDS = 		security/openssl/3.5

CONFIGURE_ARGS =	-DOPENSSL_INCLUDE_DIR=${LOCALBASE}/include/eopenssl35 \
			-DCMAKE_LIBRARY_PATH=${LOCALBASE}/lib/eopenssl35
			
# py-cryptography must be installed before the build, otherwise no tests 
# are built and run.
TEST_DEPENDS =		lang/python/3 \
			security/py-cryptography

.include <bsd.port.mk>
