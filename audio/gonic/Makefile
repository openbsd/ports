COMMENT =	music streaming server / subsonic server API implementation

MODGO_MODNAME =	go.senan.xyz/gonic
MODGO_VERSION =	v0.23.0

DISTNAME =	gonic-${MODGO_VERSION}
TEST_TARGET =	./...

# for patches
WRKDIST =	${WRKSRC}

CATEGORIES =	audio

HOMEPAGE =	https://github.com/sentriz/gonic

MAINTAINER =	Andrew Kloet <andrew@kloet.net>

# GPL3
PERMIT_PACKAGE =	Yes

WANTLIB +=		c pthread

MODULES =		lang/go

post-install:
		${INSTALL_DATA_DIR} ${PREFIX}/share/examples/gonic
		${SUBST_DATA} ${WRKSRC}/contrib/config \
			${PREFIX}/share/examples/gonic/gonic.toml

.include "modules.inc"

.include <bsd.port.mk>
