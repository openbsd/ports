COMMENT =		lightweight, high-performance Wayland compositor

V =			0.19.12
DIST_TUPLE =		github mangowm mango ${V} .

CATEGORIES =		wayland

HOMEPAGE =		https://mangowm.github.io/

MAINTAINER =		Volker Schlecht <volker@openbsd.org>

# GPLv3
PERMIT_PACKAGE =	Yes

WANTLIB += GLESv2 c cairo cjson glib-2.0 gobject-2.0 input m pango-1.0
WANTLIB += pangocairo-1.0 pcre2-8 pixman-1 scenefx-0.5 wayland-client
WANTLIB += wayland-server xcb xcb-icccm xcb-randr xkbcommon

COMPILER =		base-clang ports-gcc

MODULES =		devel/meson wayland/wlroots

MODWLROOTS_VERSION =	0.20

BUILD_DEPENDS =		wayland/wayland-protocols

LIB_DEPENDS =		\
			devel/cjson \
			devel/pango \
			devel/pcre2 \
			graphics/cairo \
			wayland/libinput-openbsd \
			wayland/scenefx \
			wayland/wayland \
			x11/xkbcommon

RUN_DEPENDS =		\
			wayland/foot \
			wayland/fuzzel \
			wayland/xwayland

post-install:
	rm -r ${PREFIX}/lib/systemd
	${INSTALL_DATA_DIR} ${PREFIX}/share/examples/mango/
	${INSTALL_DATA} ${WRKSRC}/assets/config.{conf,toml} \
		${PREFIX}/share/examples/mango/
	${INSTALL_DATA_DIR} ${PREFIX}/share/doc/mango \
		${PREFIX}/share/doc/mango/bindings \
		${PREFIX}/share/doc/mango/configuration \
		${PREFIX}/share/doc/mango/visuals \
		${PREFIX}/share/doc/mango/window-management
	${INSTALL_DATA} ${WRKSRC}/docs/{faq,ipc,screenshot,quick-start}.md \
		${PREFIX}/share/doc/mango
	${INSTALL_DATA} ${WRKSRC}/docs/bindings/*.md \
		${PREFIX}/share/doc/mango/bindings/
	${INSTALL_DATA} ${WRKSRC}/docs/configuration/*.md \
		${PREFIX}/share/doc/mango/configuration/
	${INSTALL_DATA} ${WRKSRC}/docs/visuals/*.md \
		${PREFIX}/share/doc/mango/visuals/
	${INSTALL_DATA} ${WRKSRC}/docs/window-management/*.md \
		${PREFIX}/share/doc/mango/window-management/

.include <bsd.port.mk>

