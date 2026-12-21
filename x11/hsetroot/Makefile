COMMENT =	wallpaper changer, works with compositors
CATEGORIES =	x11

GH_ACCOUNT =	himdel
GH_PROJECT =	hsetroot
GH_TAGNAME =	1.1.0

MAINTAINER =	Stefan Hagen <sh+ports@codevoid.de>

# GPLv2 only
PERMIT_PACKAGE =	Yes

WANTLIB += Imlib2 X11 Xinerama Xrandr c

LIB_DEPENDS =	graphics/imlib2

USE_GMAKE =	Yes
MAKE_FLAGS =	CC="${CC}" IMLIB2_MIN=0

FAKE_FLAGS =	DESTDIR=

TEST_DEPENDS =	graphics/ImageMagick
TEST_TARGET =	check

post-install:
	${INSTALL_MAN} ${FILESDIR}/hsetroot.1 ${PREFIX}/man/man1

.include <bsd.port.mk>
