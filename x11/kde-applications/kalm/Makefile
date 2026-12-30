COMMENT =	breathing techniques application
DISTNAME =	kalm-${VERSION}
CATEGORIES =	productivity

HOMEPAGE =	https://invent.kde.org/utilities/kalm

MODKDE_DESKTOP_FILE = yes
MODKDE_TRANSLATIONS = yes
MODKDE_ICON_CACHE = yes

WANTLIB += ${COMPILER_LIBCXX} GL KF6ConfigCore KF6ConfigGui KF6CoreAddons
WANTLIB += KF6Crash KF6I18n KF6I18nQml KirigamiApp Qt6Core Qt6Gui
WANTLIB += Qt6Network Qt6OpenGL Qt6Qml Qt6Quick Qt6QuickControls2
WANTLIB += Qt6Widgets c m

BUILD_DEPENDS =	devel/kf6/kirigami
RUN_DEPENDS =	devel/kf6/kirigami

LIB_DEPENDS =	devel/kf6/kconfig \
		devel/kf6/kcoreaddons \
		devel/kf6/kcrash \
		devel/kf6/ki18n \
		graphics/kirigami-addons \
		x11/qt6/qtdeclarative

.include <bsd.port.mk>
