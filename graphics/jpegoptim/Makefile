COMMENT =	utility to optimize jpeg files

V =		1.5.7
DISTNAME =	jpegoptim-$V

HOMEPAGE =	https://github.com/tjko/jpegoptim
SITES =		https://github.com/tjko/jpegoptim/releases/download/v$V/

CATEGORIES =	graphics

# GPLv2+
PERMIT_PACKAGE = Yes

WANTLIB =	c jpeg m

LIB_DEPENDS =	graphics/jpeg

CONFIGURE_STYLE = gnu
CONFIGURE_ARGS = --with-libjpeg=${LOCALBASE}

USE_GMAKE =	Yes

TEST_DEPENDS =	lang/python/3
TEST_TARGET =	test

.include <bsd.port.mk>
