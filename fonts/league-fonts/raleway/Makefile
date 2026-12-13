COMMENT =	elegant variable sans-serif

V =		4.101
DISTNAME =	Raleway-$V
LEAGUE_FONT =	raleway
REVISION =	1

do-install:
	${INSTALL_DATA_DIR} ${FONTDIR}
	${INSTALL_DATA} ${WRKSRC}/static/TTF/*.ttf ${WRKSRC}/static/OTF/*.otf \
		${FONTDIR}

.include <bsd.port.mk>
