COMMENT =	KDE PIM mail importer library
DISTNAME =	mailimporter-${VERSION}
CATEGORIES =	devel

SHARED_LIBS +=	KPim6MailImporter         1.0 # 0.0
SHARED_LIBS +=	KPim6MailImporterAkonadi  0.1 # 0.0

WANTLIB += ${COMPILER_LIBCXX} GL KF6Archive KF6ConfigCore KF6CoreAddons
WANTLIB += KF6I18n KF6ItemModels KF6KIOCore KF6Mime KF6Service
WANTLIB += KF6SonnetUi KF6SyntaxHighlighting KF6TextAddonsWidgets
WANTLIB += KF6TextCustomEditor KF6WidgetsAddons KPim6AkonadiCore
WANTLIB += KPim6AkonadiMime KPim6AkonadiPrivate KPim6PimCommon
WANTLIB += Qt6Core Qt6DBus Qt6Gui Qt6Network Qt6Widgets Qt6Xml
WANTLIB += m

MODKDE_TRANSLATIONS = yes

MODKF5_L10N_CONFLICT = yes

BUILD_DEPENDS =	devel/boost

LIB_DEPENDS =	devel/kf6/karchive \
		devel/kf6/kconfig \
		devel/kf6/kcoreaddons \
		devel/kf6/ki18n \
		devel/kf6/kmime \
		devel/kf6/kitemmodels \
		devel/kf6/kio \
		devel/kf6/kservice \
		devel/kf6/sonnet \
		devel/kf6/syntax-highlighting \
		devel/kf6/kwidgetsaddons \
		textproc/ktextaddons \
		x11/kde-applications/akonadi>=${VERSION} \
		x11/kde-applications/akonadi-mime>=${VERSION} \
		x11/kde-applications/pimcommon>=${VERSION}

TEST_IS_INTERACTIVE =	X11

.include <bsd.port.mk>
