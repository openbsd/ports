COMMENT =	terminal-based tetris clone in vein of nintendo tetris
CATEGORIES =	games

GH_TAGNAME =	v0.59.1
GH_ACCOUNT =	vicgeralds
GH_PROJECT =	vitetris

REVISION =	0

HOMEPAGE =	https://www.victornils.net/tetris/

MAINTAINER =	Ryan Freeman <ryan@slipgate.org>

# BSD
PERMIT_PACKAGE =	Yes

WANTLIB =	c curses

RUN_DEPENDS =	devel/desktop-file-utils

CONFIGURE_STYLE =	simple
CONFIGURE_ARGS =	--prefix=${PREFIX} \
			curses="-lncurses" \
			xlib=no

ALL_TARGET =	# empty
NO_TEST =	Yes

CFLAGS+=	-fsigned-char

post-extract:
	sed -i 's,Exec=tetris,Exec=vitetris,' ${WRKSRC}/vitetris.desktop

.include <bsd.port.mk>
