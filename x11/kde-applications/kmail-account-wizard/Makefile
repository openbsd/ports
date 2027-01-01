COMMENT =	KMail account wizard
DISTNAME =	kmail-account-wizard-${VERSION}
CATEGORIES =	net www
REVISION =	0

WANTLIB += ${COMPILER_LIBCXX} GL KF6Codecs KF6ColorScheme KF6ConfigCore
WANTLIB += KF6ConfigGui KF6ConfigWidgets KF6CoreAddons KF6Crash
WANTLIB += KF6DBusAddons KF6I18n KF6I18nQml KF6IconThemes KF6ItemModels
WANTLIB += KF6KIOCore KF6Mime KF6WidgetsAddons KPim6AkonadiCore
WANTLIB += KPim6AkonadiPrivate KPim6AkonadiWidgets KPim6IdentityManagementCore
WANTLIB += KPim6MailTransport Qt6Core Qt6DBus Qt6Gui Qt6Network
WANTLIB += Qt6OpenGL Qt6Qml Qt6Quick Qt6QuickControls2 Qt6Widgets
WANTLIB += Qt6Xml c m

MODKDE_TRANSLATIONS = yes
MODKF5_L10N_CONFLICT = yes
MODKDE_DESKTOP_FILE = yes
MODKDE_ICON_CACHE = yes

BUILD_DEPENDS =	devel/boost \
		devel/kf6/knotifyconfig \
		devel/kf6/ktexteditor \
		graphics/kirigami-addons \
		x11/kde-applications/akonadi-mime>=${VERSION}

RUN_DEPENDS =	devel/kf6/knotifyconfig \
		misc/shared-mime-info \
		graphics/kirigami-addons \
		x11/kde-applications/akonadi-mime>=${VERSION}

LIB_DEPENDS =	devel/kf6/kcolorscheme \
		devel/kf6/kconfig \
		devel/kf6/kconfigwidgets \
		devel/kf6/kcoreaddons \
		devel/kf6/kcrash \
		devel/kf6/kmime \
		devel/kf6/kdbusaddons \
		devel/kf6/ki18n \
		devel/kf6/kio \
		devel/kf6/kitemmodels \
		devel/kf6/kwidgetsaddons \
		devel/kf6/kiconthemes \
		x11/kde-applications/akonadi>=${VERSION} \
		x11/kde-applications/kidentitymanagement>=${VERSION} \
		x11/kde-applications/kmailtransport>=${VERSION} \
		x11/qt6/qtdeclarative

TEST_IS_INTERACTIVE =	X11

LIB_DEPENDS += devel/kf6/kcodecs
.include <bsd.port.mk>
