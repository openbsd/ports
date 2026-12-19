COMMENT=	lightweight CalDAV and CardDAV server

VERSION=	0.13.1
DISTNAME=	baikal-${VERSION}
EXTRACT_SUFX=	.zip
SITES=		https://github.com/sabre-io/Baikal/releases/download/${VERSION}/
CATEGORIES=	productivity www

HOMEPAGE=	https://sabre.io/baikal/

MAINTAINER=	Martin Reindl <martin@catai.org>

# GPLv3
PERMIT_PACKAGE=	Yes

MODULES=	lang/php

RUN_DEPENDS=	lang/php/${MODPHP_VERSION},-pdo_sqlite

WRKDIST=	${WRKDIR}/baikal
NO_BUILD=	Yes
NO_TEST=	Yes
PKG_ARCH=	*

PREFIX=		${VARBASE}/www
INSTDIR=	${PREFIX}/baikal
SUBST_VARS=	INSTDIR

do-install:
	${INSTALL_DATA_DIR} ${INSTDIR}
	cd ${WRKSRC} && pax -rw . ${INSTDIR}
	find ${INSTDIR} -type f -exec chmod ${SHAREMODE} {} +
	find ${INSTDIR} -type d -exec chmod ${DIRMODE} {} +
	chown -R ${SHAREOWN}:${SHAREGRP} ${INSTDIR}

.include <bsd.port.mk>
