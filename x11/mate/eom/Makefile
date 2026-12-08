USE_WXNEEDED=		Yes

COMMENT=		image viewer for the MATE desktop

CATEGORIES=		graphics

MATE_PROJECT=		eom
MATE_VERSION=		1.28.1
REVISION=		0
MATE_GITHUB=		Yes

# GPLv2
PERMIT_PACKAGE=	Yes

WANTLIB += ${COMPILER_LIBCXX} ICE MagickCore-6.Q16 MagickWand-6.Q16
WANTLIB += SM X11 X11-xcb XRes Xau Xcomposite Xcursor Xdamage
WANTLIB += Xdmcp Xext Xfixes Xi Xinerama Xrandr Xrender Xt atk-1.0
WANTLIB += atk-bridge-2.0 atspi bz2 c cairo cairo-gobject dav1d
WANTLIB += dbus-1 dconf djvulibre epoll-shim epoxy exempi exif
WANTLIB += expat ffi fontconfig freetype fribidi gdk-3 gdk_pixbuf-2.0
WANTLIB += gio-2.0 girepository-1.0 girepository-2.0 glib-2.0
WANTLIB += gmodule-2.0 gobject-2.0 graphite2 gthread-2.0 gtk-3
WANTLIB += harfbuzz heif iconv intl jbig jpeg lcms2 lzma m mate-desktop-2
WANTLIB += openjp2 pango-1.0 pangocairo-1.0 pangoft2-1.0 pcre2-8
WANTLIB += peas-1.0 peas-gtk-1.0 pixman-1 png raw_r rsvg-2 startup-notification-1
WANTLIB += tiff wayland-client wayland-cursor wayland-egl webp
WANTLIB += webpdemux webpmux xcb xcb-render xcb-shm xcb-util xkbcommon
WANTLIB += xml2 z

MODULES=		devel/dconf \
			x11/gnome

LIB_DEPENDS=		devel/libpeas \
			graphics/ImageMagick \
			graphics/lcms2 \
			graphics/libexif \
			textproc/exempi \
			x11/mate/desktop

BUILD_DEPENDS=		devel/autoconf-archive \
			textproc/gtk-doc \
			x11/mate/common

MODGNOME_TOOLS=		desktop-file-utils gobject-introspection \
			gtk-update-icon-cache yelp

CONFIGURE_STYLE=	autoreconf
AUTORECONF=		./autogen.sh
AUTOCONF_VERSION=	2.71
AUTOMAKE_VERSION=	1.16
CONFIGURE_ARGS=		--enable-thumbnailer \
			--without-gdk-pixbuf-thumbnailer

.include <bsd.port.mk>
