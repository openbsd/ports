# -z wxneeded and -z nobtcfi are also propagated to consumers via:
# patches/patch-Source_JavaScriptCore_javascriptcoregtk_pc_in
# patches/patch-Source_WebKit_gtk_webkitgtk-web-process-extension_pc_in
# patches/patch-Source_WebKit_gtk_webkitgtk_pc_in
USE_WXNEEDED =		Yes
USE_NOBTCFI =		Yes

# Only supports little endian (Skia).
# 32-bit archs do not have enough memory to build.
ONLY_FOR_ARCHS =	aarch64 amd64 riscv64

PORTROACH =		limitw:1,even

COMMENT =		GTK+ port of the WebKit (${API}) rendering engine

V =			2.54.6
DISTNAME =		webkitgtk-${V}
PKGNAME =		webkitgtk${API:S/.//}-${V}
FULLPKGNAME =		${PKGNAME}
REVISION =		1

EXTRACT_SUFX =		.tar.xz
SUBST_VARS =		API
DPB_PROPERTIES =	parallel

SHARED_LIBS +=  javascriptcoregtk-${API}     4.5
SHARED_LIBS +=  webkit2gtk-${API}            4.5
SHARED_LIBS +=  webkitgtk-6.0                0.7

CATEGORIES =		www

HOMEPAGE =		https://webkitgtk.org/

MAINTAINER =		Antoine Jacoutot <ajacoutot@openbsd.org>

# LGPLv2 and BSD
PERMIT_PACKAGE =	Yes

WANTLIB += ${COMPILER_LIBCXX} X11 avif c cairo cairo-gobject drm
WANTLIB += enchant-2 epoxy execinfo expat fontconfig freetype gbm
WANTLIB += gcrypt gdk_pixbuf-2.0 gio-2.0 glib-2.0 gmodule-2.0
WANTLIB += gobject-2.0 gpg-error gstallocators-1.0 gstapp-1.0
WANTLIB += gstaudio-1.0 gstbase-1.0 gstfft-1.0 gstgl-1.0 gstpbutils-1.0
WANTLIB += gstreamer-1.0 gsttag-1.0 gstvideo-1.0 harfbuzz harfbuzz-icu
WANTLIB += hyphen icudata icui18n icuuc intl jpeg jxl lcms2 m
WANTLIB += pango-1.0 pangocairo-1.0 png secret-1 sqlite3 tasn1
WANTLIB += wayland-client wayland-egl wayland-server webp webpdemux
WANTLIB += webpmux woff2dec xml2 xslt z

SITES =			https://webkitgtk.org/releases/

MODULES =		devel/cmake \
			lang/python \
			lang/ruby \
			x11/gnome

MODGNOME_TOOLS =	gi-docgen gobject-introspection
MODPY_RUNDEP =		No
MODRUBY_RUNDEP =	No

DEBUG_PACKAGES =	${BUILD_PACKAGES}

NO_TEST =		Yes

BUILD_DEPENDS =		devel/bison \
			devel/gettext,-tools \
			devel/gperf \
			geo/geoclue2 \
			wayland/wayland-protocols

# FindGStreamer.cmake treats OPTIONAL_COMPONENTS (mpegts) as required
BUILD_DEPENDS +=	multimedia/gstreamer1/plugins-bad

RUN_DEPENDS =		geo/geoclue2 \
			multimedia/gstreamer1/plugins-bad \
			multimedia/gstreamer1/plugins-good

LIB_DEPENDS =		archivers/woff2 \
			devel/harfbuzz,-icu \
			devel/libsoup3 \
			graphics/libavif \
			graphics/libjxl \
			graphics/libwebp \
			multimedia/gstreamer1/plugins-base \
			textproc/enchant2 \
			textproc/hyphen \
			textproc/libxslt \
			x11/gnome/libsecret

CONFIGURE_ENV =		WK_USE_CCACHE=NO
CONFIGURE_ARGS =	-DPORT=GTK \
			-DENABLE_MINIBROWSER=ON \
			-DENABLE_JOURNALD_LOG=OFF \
			-DUSE_SYSTEM_SYSPROF_CAPTURE=NO \
			-DUSE_SYSPROF_CAPTURE=OFF \
			-DENABLE_SPEECH_SYNTHESIS=OFF \
			-DUSE_FLITE=OFF \
			-DRUBY_EXECUTABLE=${RUBY}

# GNU libbacktrace (<backtrace.h>), not base execinfo(3) (enabled via PlatformHave.h)
CONFIGURE_ARGS +=	-DUSE_LIBBACKTRACE=OFF

# required for faking a better user-agent
.if ${MACHINE_ARCH} == "amd64"
CPUARCH =		x86_64
.else
CPUARCH =		${MACHINE_ARCH}
.endif
CONFIGURE_ARGS +=	-DUSER_AGENT_BRANDING="Linux ${CPUARCH}"

# Needs libmanette
CONFIGURE_ARGS +=	-DENABLE_GAMEPAD=OFF

# we don't want an allocation of 1GB, it's above the "default" class ulimit;
# see Source/JavaScriptCore/jit/ExecutableAllocator.cpp for default values
.if ${MACHINE_ARCH} == "amd64"
CXXFLAGS +=		-DFIXED_EXECUTABLE_MEMORY_POOL_SIZE_IN_MB=512
.endif

# default pthread stack on 64-bit OpenBSD is 512KB (384KB after JSC's 128KB
# softReservedZoneSize); match musl's 1MB worker stack default in
# Source/WTF/wtf/Threading.cpp
CXXFLAGS +=		-DDEFAULT_THREAD_STACK_SIZE_IN_KB=1024

# X11/Xlib.h
CXXFLAGS +=		-I${X11BASE}/include

.include <bsd.port.arch.mk>

FLAVORS =		webkitgtk60
FLAVOR ?=

.if ${FLAVOR:Mwebkitgtk60}
API =			6.0
WANTLIB += graphene-1.0 gtk-4 soup-3.0 vulkan
LIB_DEPENDS +=		x11/gtk+4
.else
API =			4.1
WANTLIB += atk-1.0 gdk-3 gtk-3 soup-3.0
LIB_DEPENDS +=		x11/gtk+3
CONFIGURE_ARGS +=	-DENABLE_WEBDRIVER=OFF \
			-DUSE_GTK4=OFF
.endif

.include <bsd.port.mk>
