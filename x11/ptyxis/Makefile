COMMENT=		container oriented terminal

GNOME_PROJECT=		ptyxis
GNOME_VERSION=		50.1

CATEGORIES=		x11

HOMEPAGE=		https://devsuite.app/ptyxis/

MAINTAINER=		Antoine Jacoutot <ajacoutot@openbsd.org>

# GPLv3
PERMIT_PACKAGE=		Yes

WANTLIB += adwaita-1 c cairo gio-2.0 glib-2.0 gobject-2.0 gtk-4
WANTLIB += intl json-glib-1.0 m pango-1.0 vte-2.91-gtk4

MODULES=		devel/dconf \
			devel/meson \
			x11/gnome

MODGNOME_TOOLS= 	desktop-file-utils gtk-update-icon-cache

BUILD_DEPENDS=		devel/appstream

LIB_DEPENDS=		devel/json-glib \
			devel/vte3,-gtk4 \
			x11/gnome/libadwaita

DEBUG_PACKAGES=		${BUILD_PACKAGES}

.include <bsd.port.mk>
