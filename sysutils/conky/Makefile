ONLY_FOR_ARCHS= ${APM_ARCHS}

COMMENT=	light-weight system monitor

GH_ACCOUNT=	brndnmtthws
GH_PROJECT=	conky
GH_TAGNAME=	v1.27.1
REVISION=	0

CATEGORIES=	sysutils

# mostly GPLv3; see COPYING
PERMIT_PACKAGE=	Yes

# C++
COMPILER=	base-clang ports-gcc

WANTLIB += ${COMPILER_LIBCXX} ${MODLUA_WANTLIB}
WANTLIB += c curses intl kvm m ossaudio curl xml2

FLAVORS=	no_x11
FLAVOR?=

.if ! ${FLAVOR:Mno_x11}
LIB_DEPENDS +=	graphics/imlib2 \
		x11/xcb-util-errors
WANTLIB += ICE Imlib2 SM X11 Xdamage Xext Xfixes Xft Xinerama Xi Xrandr
WANTLIB += Xrender fontconfig xcb xcb-errors
.endif

MODULES=	devel/cmake \
		lang/lua

MODLUA_VERSION=	5.3
MODLUA_SA=	Yes

BUILD_DEPENDS=	devel/gperf \
		textproc/lowdown \
		textproc/py-yaml \
		www/py-jinja2

LIB_DEPENDS +=	devel/gettext,-runtime \
		net/curl \
		textproc/libxml \
		${MODLUA_LIB_DEPENDS}

CONFIGURE_ARGS=	-DBUILD_AUDACIOUS=OFF \
		-DBUILD_HDDTEMP=OFF \
		-DBUILD_IBM=OFF \
		-DBUILD_MOC=OFF \
		-DBUILD_IOSTATS=OFF \
		-DBUILD_PORT_MONITORS=OFF \
		\
		-DBUILD_RSS=ON \
		-DBUILD_CURL=ON \
		\
		-DUSE_CCACHE=OFF \
		-DBUILD_DOCS=ON \
		-DBUILD_TESTING=ON \
		-DRELEASE=ON # disables looking for git

.if ${FLAVOR:Mno_x11}
CONFIGURE_ARGS +=	-DBUILD_X11=OFF
.else
CONFIGURE_ARGS +=	-DBUILD_X11=ON
.endif

post-install:
	rm -f ${PREFIX}/lib/libconky_core.a

.include <bsd.port.mk>
