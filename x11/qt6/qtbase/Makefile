QT6NAME =		QtBase

COMMENT-main =		C++ general-purpose toolkit
COMMENT-global =	global Qt6 documentation internals
COMMENT-mysql =		MySQL plugin for Qt6
COMMENT-psql =		PostgresSQL plugin for Qt6
COMMENT-gtk =		GTK platform theme plugin for Qt6

PKGSPEC-main =		qt6-qtbase-${QT6_PKGSPEC}

PKGNAME-mysql =		qt6-mysql-${VERSION}
PKGNAME-global =	qt6-global-${VERSION}
PKGNAME-psql =		qt6-postgresql-${VERSION}
PKGNAME-gtk =		qt6-gtk-${VERSION}

REVISION-main =		0
REVISION-mysql =	0

PKG_ARCH-global =	*

DPB_PROPERTIES =	parallel

SHARED_LIBS +=  Qt6Concurrent                0.1 # 6.7
SHARED_LIBS +=  Qt6Core                      11.0 # 6.7
SHARED_LIBS +=  Qt6DBus                      3.1 # 6.7
SHARED_LIBS +=  Qt6Gui                       13.0 # 6.7
SHARED_LIBS +=  Qt6Network                   9.0 # 6.7
SHARED_LIBS +=  Qt6OpenGL                    3.0 # 6.7
SHARED_LIBS +=  Qt6PrintSupport              1.1 # 6.7
SHARED_LIBS +=  Qt6Sql                       3.1 # 6.7
SHARED_LIBS +=  Qt6Test                      5.3 # 6.7
SHARED_LIBS +=  Qt6Widgets                   9.0 # 6.7
SHARED_LIBS +=  Qt6Xml                       1.0 # 6.7
SHARED_LIBS +=  Qt6EglFSDeviceIntegration    2.0 # 6.7
SHARED_LIBS +=  Qt6EglFsKmsSupport           2.0 # 6.7
SHARED_LIBS +=  Qt6XcbQpa                    5.0 # 6.7
SHARED_LIBS +=  Qt6EglFsKmsGbmSupport        1.0 # 6.7
SHARED_LIBS +=  Qt6OpenGLWidgets             1.0 # 6.7
SHARED_LIBS +=  Qt6WaylandClient             11.0 # 6.7
SHARED_LIBS +=  Qt6WlShellIntegration        5.0 # 6.7

WANTLIB-main += ${COMPILER_LIBCXX} EGL GL ICE SM X11 X11-xcb b2 brotlicommon
WANTLIB-main += brotlidec c crypto cups dbus-1 double-conversion drm
WANTLIB-main += execinfo fontconfig freetype gbm gio-2.0 glib-2.0 gobject-2.0
WANTLIB-main += gthread-2.0 harfbuzz icudata icui18n icuuc iodbc jpeg
WANTLIB-main += m pcre2-16 png proxy sqlite3 ssl wayland-client wayland-cursor
WANTLIB-main += wayland-egl xcb xcb-cursor xcb-glx xcb-icccm xcb-image
WANTLIB-main += xcb-keysyms xcb-randr xcb-render xcb-render-util xcb-shape
WANTLIB-main += xcb-shm xcb-sync xcb-util xcb-xfixes xcb-xinput xcb-xkb
WANTLIB-main += xkbcommon xkbcommon-x11 z zstd

WANTLIB-mysql += ${COMPILER_LIBCXX} Qt6Core Qt6Sql execinfo m mariadb

WANTLIB-psql += ${COMPILER_LIBCXX} Qt6Core Qt6Sql execinfo m pq

WANTLIB-gtk += ${COMPILER_LIBCXX} GL Qt6Core Qt6DBus Qt6Gui X11 atk-1.0
WANTLIB-gtk += cairo cairo-gobject execinfo gdk-3 gdk_pixbuf-2.0 gio-2.0
WANTLIB-gtk += glib-2.0 gobject-2.0 gtk-3 harfbuzz intl m pango-1.0
WANTLIB-gtk += pangocairo-1.0 xkbcommon

MULTI_PACKAGES =	-main -global -mysql -psql -gtk

MODULES =		lang/python
CONFIGURE_STYLE =	cmake
MODPY_RUNDEP =		No

LIB_DEPENDS-main =	archivers/brotli \
			archivers/zstd \
			databases/iodbc \
			databases/sqlite3 \
			devel/harfbuzz \
			devel/pcre2 \
			graphics/jpeg \
			math/double-conversion \
			net/libproxy \
			print/cups,-libs \
			security/libb2 \
			textproc/icu4c \
			wayland/wayland \
			x11/dbus \
			x11/xkbcommon \
			${LIB_DEPENDS}

LIB_DEPENDS-global =

LIB_DEPENDS-mysql =	${BASE_PKGPATH},-main \
			databases/mariadb \
			${LIB_DEPENDS}

LIB_DEPENDS-psql =	${BASE_PKGPATH},-main \
			databases/postgresql \
			${LIB_DEPENDS}

LIB_DEPENDS-gtk =	${BASE_PKGPATH},-main \
			devel/pango \
			graphics/cairo \
			graphics/gdk-pixbuf2 \
			x11/gnome/at-spi2-core \
			x11/gtk+3 \
			${LIB_DEPENDS}

BUILD_DEPENDS =		graphics/vulkan-headers \
			wayland/wayland-protocols

.include <bsd.port.arch.mk>
.if ${PROPERTIES:Mclang}
CONFIGURE_ARGS +=	-DQT_QMAKE_TARGET_MKSPEC=openbsd-clang
.else
CONFIGURE_ARGS +=	-DQT_QMAKE_TARGET_MKSPEC=openbsd-g++
.endif

# cmake/configure-cmake-mapping.md
CONFIGURE_ARGS +=	-DBUILD_WITH_PCH=OFF \
			-DCMAKE_INSTALL_PREFIX=${PREFIX} \
			-DFEATURE_dtls=OFF \
			-DFEATURE_journald=OFF \
			-DFEATURE_libinput=OFF \
			-DFEATURE_libproxy=ON \
			-DFEATURE_libudev=OFF \
			-DFEATURE_openssl_linked=ON \
			-DFEATURE_system_sqlite=ON \
			-DFEATURE_system_xcb_xinput=ON \
			-DFEATURE_wayland=ON \
			-DINSTALL_ARCHDATADIR=lib/qt6 \
			-DINSTALL_BINDIR=lib/qt6/bin \
			-DINSTALL_DATADIR=share/qt6 \
			-DINSTALL_DOCDIR=share/doc/qt6 \
			-DINSTALL_EXAMPLESDIR=share/doc/qt6/examples \
			-DINSTALL_INCLUDEDIR=include/X11/qt6 \
			-DINSTALL_MKSPECSDIR=lib/qt6/mkspecs \
			-DINSTALL_PLUGINSDIR=lib/qt6/plugins

# TODO
#CONFIGURE_ARGS +=	-DQT_BUILD_TESTS=ON

MODCMAKE_LDFLAGS +=	-lexecinfo

MODQT6_DEPS =		No

MODPY_ADJ_FILES =	util/testrunner/qt-testrunner.py \
			util/testrunner/sanitizer-testrunner.py \
			mkspecs/features/uikit/devices.py

PROGRAMS6 =		qmake cmake_automoc_parser moc qlalr \
			qt-cmake-standalone-test qvkgen rcc syncqt tracegen \
			tracepointgen uic

MODCMAKE_LDFLAGS +=	-L${X11BASE}/lib -L${LOCALBASE}/lib
CXXFLAGS +=		-I${X11BASE}/include -I${LOCALBASE}/include

post-extract:
	mkdir -p ${WRKDIST}/mkspecs/openbsd-clang
	cp ${FILESDIR}/clang-qmake.conf \
		${WRKDIST}/mkspecs/openbsd-clang/qmake.conf
	cp ${WRKDIST}/mkspecs/openbsd-g++/qplatformdefs.h \
		${WRKDIST}/mkspecs/openbsd-clang/

post-install:
.for p in ${PROGRAMS6}
	! test -e ${PREFIX}/lib/qt6/bin/$p || \
	    ln -sf ../lib/qt6/bin/$p ${PREFIX}/bin/$p-qt6
	! test -e ${PREFIX}/lib/qt6/libexec/$p || \
	    ln -sf ../lib/qt6/libexec/$p ${PREFIX}/bin/$p-qt6
.endfor
	${MODPY_COMPILEALL} \
		${PREFIX}/lib/qt6/libexec/ \
		${PREFIX}/lib/qt6/mkspecs/features/uikit/

.include <bsd.port.mk>
