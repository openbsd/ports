COMMENT =	audio player with QML and KDE Plasma integration
DISTNAME =	elisa-${VERSION}
CATEGORIES =	audio

HOMEPAGE =	https://elisa.kde.org/

SHARED_LIBS +=  elisaLib                  5.0 # 0.1

WANTLIB += ${COMPILER_LIBCXX} DragonMediaBackend GL KF6Bookmarks
WANTLIB += KF6Codecs KF6ColorScheme KF6Completion KF6ConfigCore
WANTLIB += KF6ConfigGui KF6ConfigWidgets KF6CoreAddons KF6Crash
WANTLIB += KF6DBusAddons KF6FileMetaData KF6GuiAddons KF6I18n
WANTLIB += KF6I18nQml KF6IconThemes KF6ItemViews KF6JobWidgets
WANTLIB += KF6KIOCore KF6KIOFileWidgets KF6KIOGui KF6KIOWidgets
WANTLIB += KF6Service KF6Solid KF6WidgetsAddons KF6XmlGui KirigamiApp
WANTLIB += Qt6Concurrent Qt6Core Qt6DBus Qt6Gui Qt6Multimedia
WANTLIB += Qt6Network Qt6OpenGL Qt6Qml Qt6Quick Qt6QuickControls2
WANTLIB += Qt6Sql Qt6Widgets Qt6Xml c m

MODKDE_DESKTOP_FILE = yes
MODKDE_ICON_CACHE = yes
MODKDE_TRANSLATIONS = yes
MODKDE_DOCS = yes

BUILD_DEPENDS =	devel/kf6/kirigami \
		graphics/kirigami-addons \
		devel/kf6/qqc2-desktop-style

RUN_DEPENDS =	devel/kf6/kirigami \
		graphics/kirigami-addons \
		devel/kf6/qqc2-desktop-style

LIB_DEPENDS =	devel/kf6/kbookmarks \
		devel/kf6/kcolorscheme \
		devel/kf6/kcompletion \
		devel/kf6/kconfig \
		devel/kf6/kconfigwidgets \
		devel/kf6/kcoreaddons \
		devel/kf6/kcrash \
		devel/kf6/kdbusaddons \
		devel/kf6/kfilemetadata \
		devel/kf6/ki18n \
		devel/kf6/kiconthemes \
		devel/kf6/kio \
		devel/kf6/kguiaddons \
		devel/kf6/kcodecs \
		devel/kf6/kitemviews \
		devel/kf6/kjobwidgets \
		devel/kf6/kservice \
		devel/kf6/kwidgetsaddons \
		devel/kf6/kxmlgui \
		devel/kf6/solid \
		multimedia/dragon-media-backend \
		graphics/kirigami-addons \
		x11/qt6/qtdeclarative \
		x11/qt6/qtmultimedia \

.include <bsd.port.mk>
