COMMENT =		fast NTLM/NTLMv2 authenticating HTTP proxy

GH_ACCOUNT =		versat
GH_PROJECT =		cntlm
GH_TAGNAME =		0.94.1

CATEGORIES =		www

HOMEPAGE =		https://github.com/versat/cntlm

# GPLv2+
PERMIT_PACKAGE =	Yes

WANTLIB =		c m pthread

MAKE_FLAGS =		CC="${CC}" SYSCONFDIR="${SYSCONFDIR}/cntlm"

CONFIGURE_STYLE =	simple
ALL_TARGET =		cntlm
USE_GMAKE =		Yes

NO_TEST =		Yes

do-install:
	${INSTALL_DATA_DIR} ${PREFIX}/share/examples/cntlm
	${INSTALL_PROGRAM} ${WRKBUILD}/cntlm ${PREFIX}/sbin/
	${INSTALL_MAN} ${WRKSRC}/doc/cntlm.1 ${PREFIX}/man/man1/
	${INSTALL_DATA} ${WRKSRC}/doc/cntlm.conf ${PREFIX}/share/examples/cntlm/

.include <bsd.port.mk>
