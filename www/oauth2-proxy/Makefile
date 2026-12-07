COMMENT=	reverse proxy that provides authentication via OAuth2

MODGO_MODNAME=	github.com/oauth2-proxy/oauth2-proxy/v7
MODGO_VERSION=	v7.15.6

DISTNAME=	oauth2-proxy-${MODGO_VERSION}

CATEGORIES=	www net

HOMEPAGE=	https://oauth2-proxy.github.io/oauth2-proxy/

MAINTAINER=	Chaz Kettleson <chaz@pyr3x.com>

# MIT
PERMIT_PACKAGE=	Yes

WANTLIB += 	c pthread

MODULES=	lang/go

post-install:
	${INSTALL_DATA_DIR} ${PREFIX}/share/examples/oauth2-proxy/
	${INSTALL_DATA} ${FILESDIR}/oauth2-proxy.cfg \
		${PREFIX}/share/examples/oauth2-proxy/

.include "modules.inc"
.include <bsd.port.mk>
