COMMENT =	reliable event logging protocol library

V =		2.0.1
DISTNAME =	librelp-$V

SHARED_LIBS +=  relp                      6.3 # 7.0

CATEGORIES =	sysutils

HOMEPAGE =	https://www.rsyslog.com/librelp/

# Apache 2.0
PERMIT_PACKAGE =	Yes

WANTLIB =  gmp gnutls hogweed iconv idn2 intl nettle p11-kit pthread
WANTLIB += tasn1 unistring crypto ssl

SITES =		https://github.com/rsyslog/librelp/releases/download/v$V/

LIB_DEPENDS =	security/gnutls
TEST_DEPENDS =	shells/bash \
		sysutils/coreutils \
		sysutils/ggrep \
		lang/python/3

SEPARATE_BUILD = Yes

CONFIGURE_STYLE = gnu
CONFIGURE_ARGS =  --disable-valgrind
CONFIGURE_ENV =   CPPFLAGS="-I${LOCALBASE}/include" \
		  LDFLAGS="-L${LOCALBASE}/lib"

post-extract:
	sed -i s,#!/bin/bash,#!${LOCALBASE}/bin/bash, ${WRKSRC}/tests/*.sh

pre-test:
	ln -sf ${LOCALBASE}/bin/gtimeout ${WRKDIR}/bin/timeout
	ln -sf ${LOCALBASE}/bin/ggrep ${WRKDIR}/bin/grep
	ln -sf ${LOCALBASE}/bin/ghead ${WRKDIR}/bin/head

.include <bsd.port.mk>
