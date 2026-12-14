COMMENT-main=	web search application
COMMENT-gmime=	xapian-omega indexer: gmime
COMMENT-poppler=xapian-omega indexer: poppler/spectre
COMMENT-epub=	xapian-omega indexer: epub
COMMENT-tesseract=xapian-omega indexer: tesseract OCR

V=		2.2.1
REVISION-epub=	0
PORTROACH=	limitw:1,even
DISTNAME=	xapian-omega-${V}
EXTRACT_SUFX=	.tar.xz

CATEGORIES=	www textproc

HOMEPAGE=	https://xapian.org/
SITES=		https://oligarchy.co.uk/xapian/${V}/

# GPLv2
PERMIT_PACKAGE=	Yes

WANTLIB += ${COMPILER_LIBCXX}

# C++17 minimum
COMPILER=       base-clang ports-gcc

MULTI_PACKAGES=	-main -gmime -poppler -epub -tesseract

RUN_DEPENDS=	www/xapian-omega=${V}
WANTLIB +=	${COMPILER_LIBCXX}

RUN_DEPENDS-main=
LIB_DEPENDS-main= ${LIB_DEPENDS} \
		databases/xapian-core>=${V} \
		archivers/libarchive \
		converters/libiconv \
		devel/pcre2 \
		devel/libmagic
WANTLIB-main += ${WANTLIB}
WANTLIB-main += archive b2 bz2 c crypto expat iconv icudata icuuc lz4
WANTLIB-main += lzma m magic pcre2-8 xapian z zstd

LIB_DEPENDS-epub= ${LIB_DEPENDS} \
		databases/xapian-core>=${V} \
		x11/gnome/libgepub
# + drm_intel but only on some archs...
WANTLIB-epub += ${WANTLIB}
WANTLIB-epub += EGL GL LLVM X11 X11-xcb XRes Xau Xcomposite Xcursor
WANTLIB-epub += Xdamage Xdmcp Xext Xfixes Xi Xinerama Xrandr Xrender
WANTLIB-epub += Xxf86vm aom archive atk-1.0 atk-bridge-2.0 atspi avif
WANTLIB-epub += b2 brotlicommon brotlidec brotlienc bz2 c cairo cairo-gobject
WANTLIB-epub += crypto dav1d dbus-1 drm drm_amdgpu elf enchant-2
WANTLIB-epub += epoll-shim epoxy execinfo expat ffi fontconfig freetype
WANTLIB-epub += fribidi gbm gcrypt gdk-3 gdk_pixbuf-2.0 gepub-0.7 gio-2.0
WANTLIB-epub += glapi glib-2.0 gmodule-2.0 gobject-2.0 gpg-error graphite2
WANTLIB-epub += gstallocators-1.0 gstapp-1.0 gstaudio-1.0 gstbase-1.0
WANTLIB-epub += gstfft-1.0 gstgl-1.0 gstpbutils-1.0 gstreamer-1.0 gsttag-1.0
WANTLIB-epub += gstvideo-1.0 gtk-3 harfbuzz harfbuzz-icu hwy hyphen
WANTLIB-epub += iconv icudata icui18n icuuc idn2 intl javascriptcoregtk-4.1
WANTLIB-epub += jpeg jxl jxl_cms lcms2 lz4 lzma m nghttp2 orc-0.4 pango-1.0
WANTLIB-epub += pangocairo-1.0 pangoft2-1.0 pciaccess pcre2-8 pixman-1
WANTLIB-epub += png psl secret-1 sharpyuv soup-3.0 sqlite3 tasn1 unistring
WANTLIB-epub += wayland-client wayland-cursor wayland-egl wayland-server
WANTLIB-epub += webkit2gtk-4.1 webp webpdemux webpmux woff2common woff2dec
WANTLIB-epub += xapian xcb xcb-dri2 xcb-dri3 xcb-glx xcb-present xcb-randr
WANTLIB-epub += xcb-render xcb-shm xcb-sync xcb-xfixes xkbcommon xml2
WANTLIB-epub += xshmfence xslt z zstd

LIB_DEPENDS-gmime= ${LIB_DEPENDS} \
		databases/xapian-core>=${V} \
		mail/gmime30
WANTLIB-gmime += ${WANTLIB}
WANTLIB-gmime += assuan c ffi gio-2.0 glib-2.0 gmime-3.0 gmodule-2.0
WANTLIB-gmime += gobject-2.0 gpg-error gpgme gthread-2.0 iconv icudata
WANTLIB-gmime += icuuc idn2 intl m pcre2-8 unistring xapian z

LIB_DEPENDS-poppler= ${LIB_DEPENDS} \
		print/libspectre \
		print/poppler
WANTLIB-poppler += ${WANTLIB}
WANTLIB-poppler += ICE Lerc SM X11 Xau Xdmcp Xext Xrender avahi-common
WANTLIB-poppler += brotlicommon brotlidec c cairo dbus-1 expat ffi fontconfig
WANTLIB-poppler += freetype gio-2.0 glib-2.0 gmodule-2.0 gobject-2.0 graphite2
WANTLIB-poppler += gs harfbuzz harfbuzz-subset iconv intl jpeg lcms2 lzma
WANTLIB-poppler += m openjp2 pcre2-8 pixman-1 png poppler poppler-glib
WANTLIB-poppler += spectre tiff xcb xcb-render xcb-shm z zstd

LIB_DEPENDS-tesseract= ${LIB_DEPENDS} \
		graphics/tesseract/tesseract
WANTLIB-tesseract += ${WANTLIB}
WANTLIB-tesseract += archive b2 bz2 c crypto curl expat gif iconv jpeg leptonica
WANTLIB-tesseract += lz4 lzma m nghttp2 nghttp3 ngtcp2 ngtcp2_crypto_libressl
WANTLIB-tesseract += openjp2 png ssl tesseract tiff webp webpmux z zstd

CONFIGURE_STYLE= gnu
CONFIGURE_ENV=	CPPFLAGS="-I${LOCALBASE}/include" \
		LDFLAGS="-L${LOCALBASE}/lib"
MAKE_FLAGS=	pkglibbindir=${PREFIX}/libexec/xapian-omega
FAKE_FLAGS=	sysconfdir=${PREFIX}/share/examples/xapian-omega \
		pkglibbindir=${PREFIX}/libexec/xapian-omega

post-install:
	${INSTALL_DATA_DIR} ${PREFIX}/share/omega/templates
	${INSTALL_DATA} ${WRKBUILD}/templates/godmode ${PREFIX}/share/omega/templates
	${INSTALL_DATA} ${WRKBUILD}/templates/opensearch ${PREFIX}/share/omega/templates
	${INSTALL_DATA} ${WRKBUILD}/templates/query ${PREFIX}/share/omega/templates
	${INSTALL_DATA} ${WRKBUILD}/templates/topterms ${PREFIX}/share/omega/templates
	${INSTALL_DATA} ${WRKBUILD}/templates/xml ${PREFIX}/share/omega/templates
	${INSTALL_DATA_DIR} ${PREFIX}/share/omega/templates/inc
	${INSTALL_DATA} ${WRKBUILD}/templates/inc/* ${PREFIX}/share/omega/templates/inc

.include <bsd.port.mk>
