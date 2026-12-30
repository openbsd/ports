COMMENT =	kirigami component gallery application
DISTNAME =	kirigami-gallery-${VERSION}

CATEGORIES =	devel

HOMEPAGE =	https://apps.kde.org/kirigami2.gallery/

WANTLIB += ${COMPILER_LIBCXX} GL KF6CoreAddons KF6I18n KF6ItemModels
WANTLIB += Kirigami KirigamiPlatform Qt6Core Qt6Gui Qt6Network
WANTLIB += Qt6OpenGL Qt6Qml Qt6Quick Qt6QuickControls2 Qt6Svg
WANTLIB += Qt6Widgets c m

MODKDE_DESKTOP_FILE = yes
MODKDE_TRANSLATIONS = yes

LIB_DEPENDS =	devel/kf6/kirigami \
		devel/kf6/kitemmodels \
		devel/kf6/kcoreaddons \
		devel/kf6/ki18n \
		x11/qt6/qtdeclarative \
		x11/qt6/qtsvg

.include <bsd.port.mk>
