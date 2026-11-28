COMMENT =		stacking window manager for wayland

V =			0.4
DISTNAME =		cow-${V}
SITES =			https://codeberg.org/cow-wm/cow/releases/download/${V}/

CATEGORIES =		wayland

HOMEPAGE =		https://cow-wm.codeberg.page/cow/

# ISC
PERMIT_PACKAGE =	Yes

WANTLIB += c cairo curses event_core fontconfig glib-2.0 gobject-2.0
WANTLIB += m pango-1.0 pangocairo-1.0 util wayland-client wayland-cursor
WANTLIB += xkbcommon xml2

COMPILER =		base-clang ports-gcc

MODULES =		devel/meson

BUILD_DEPENDS =		\
			devel/bison \
			textproc/lowdown \
			wayland/libinput-openbsd \
			wayland/wayland-protocols

LIB_DEPENDS =		\
			devel/glib2 \
			devel/libevent2 \
			devel/pango \
			graphics/cairo \
			wayland/wayland \
			x11/xkbcommon

RUN_DEPENDS =		\
			wayland/fnott \
			wayland/foot \
			wayland/fuzzel \
			wayland/river \
			wayland/waybar \
			wayland/wl-clipboard \
			wayland/wlr-randr \
			wayland/xwayland

CONFIGURE_ENV =		CPPFLAGS="-I${LOCALBASE}/include -I/usr/include"

DEBUG_PACKAGES =	${BUILD_PACKAGES}

post-install:
	rm -rf ${PREFIX}/etc
	${INSTALL_DATA_DIR} ${PREFIX}/share/examples/cow
	${INSTALL_DATA_DIR} ${PREFIX}/share/examples/cow/{river,themes,waybar}
	${INSTALL_DATA} ${WRKSRC}/config/cow/{cow.conf,cowbar.conf,cowclock.conf} \
		 ${PREFIX}/share/examples/cow/
	${INSTALL_DATA} ${WRKSRC}/config/waybar/{config,style.css} \
		 ${PREFIX}/share/examples/cow/waybar/
	${INSTALL_DATA} ${WRKSRC}/config/river/init \
		 ${PREFIX}/share/examples/cow/river/
	cp -R ${WRKSRC}/examples/themes/* \
		${PREFIX}/share/examples/cow/themes/


.include <bsd.port.mk>

