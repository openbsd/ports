USE_NOBTCFI =	Yes
USE_WXNEEDED =	Yes

COMMENT =	calendar email todo and task application

DISTNAME =	merkuro-${VERSION}

CATEGORIES =	productivity x11

HOMEPAGE =	https://apps.kde.org/merkuro.calendar/

MAINTAINER =	Rafael Sadowski <rsadowski@openbsd.org>

SHARED_LIBS +=	MerkuroComponents         1.0 # 0.0
SHARED_LIBS +=	merkuro_contact           1.0 # 0.0

# GPLv3+, LGPL-2.1+
PERMIT_PACKAGE =	Yes

WANTLIB += ${COMPILER_LIBCXX} GL KF6CalendarCore KF6Codecs KF6ColorScheme
WANTLIB += KF6Completion KF6ConfigCore KF6ConfigGui KF6ConfigWidgets
WANTLIB += KF6Contacts KF6CoreAddons KF6Crash KF6DBusAddons KF6GuiAddons
WANTLIB += KF6Holidays KF6I18n KF6I18nQml KF6IconThemes KF6ItemModels
WANTLIB += KF6KIOCore KF6KIOGui KF6Mime KF6Notifications KF6Service
WANTLIB += KF6SonnetUi KF6SyntaxHighlighting KF6TextAddonsWidgets
WANTLIB += KF6TextCustomEditor KF6TextTemplate KF6WidgetsAddons
WANTLIB += KF6WindowSystem KF6XmlGui KPim6AkonadiCalendar KPim6AkonadiCalendarCore
WANTLIB += KPim6AkonadiContactCore KPim6AkonadiContactWidgets
WANTLIB += KPim6AkonadiCore KPim6AkonadiMime KPim6AkonadiPrivate
WANTLIB += KPim6AkonadiSearchPIM KPim6AkonadiWidgets KPim6GrantleeTheme
WANTLIB += KPim6IMAP KPim6IdentityManagementCore KPim6IdentityManagementQuick
WANTLIB += KPim6IdentityManagementWidgets KPim6Libkdepim KPim6Libkleo
WANTLIB += KPim6MailCommon KPim6MailTransport KPim6Mbox KPim6MessageComposer
WANTLIB += KPim6MessageCore KPim6MessageList KPim6MessageViewer
WANTLIB += KPim6MimeTreeParser KPim6MimeTreeParserCore KPim6PimCommon
WANTLIB += KPim6PimCommonAkonadi KPim6TextEdit KirigamiAddonsStatefulApp
WANTLIB += KirigamiApp KirigamiPlatform Plasma Qt6Core Qt6DBus
WANTLIB += Qt6Gui Qt6Network Qt6OpenGL Qt6Qml Qt6Quick Qt6QuickControls2
WANTLIB += Qt6Widgets Qt6Xml X11 c gpg-error gpgme gpgmepp m qgpgmeqt6

BUILD_DEPENDS =	devel/boost \
		devel/gettext,-tools \
		devel/kf6/kirigami \
		devel/kf6/kitemviews \
		devel/kf6/kservice \
		devel/kf6/ktextwidgets \
		devel/kf6/qqc2-desktop-style \
		devel/kf6/solid \
		devel/kf6/sonnet \
		misc/shared-mime-info \
		x11/kde-plasma/libplasma \
		x11/qt6/qtlocation

RUN_DEPENDS =	devel/desktop-file-utils \
		devel/kf6/kirigami \
		devel/kf6/qqc2-desktop-style \
		x11/gtk+4,-guic \
		x11/kde-plasma/libplasma \
		x11/qt6/qtlocation

LIB_DEPENDS =	devel/kf6/kcalendarcore \
		devel/kf6/kcodecs \
		devel/kf6/kcolorscheme \
		devel/kf6/kcompletion \
		devel/kf6/kconfig \
		devel/kf6/kconfigwidgets \
		devel/kf6/kcontacts \
		devel/kf6/kcoreaddons \
		devel/kf6/kdbusaddons \
		devel/kf6/ki18n\
		devel/kf6/kio \
		devel/kf6/kitemmodels \
		devel/kf6/ktexttemplate \
		devel/kf6/kguiaddons \
		devel/kf6/kiconthemes \
		devel/kf6/kholidays \
		devel/kf6/kwidgetsaddons \
		devel/kf6/knotifications \
		devel/kf6/kirigami \
		devel/kf6/kservice \
		devel/kf6/sonnet \
		devel/kf6/syntax-highlighting \
		x11/kde-plasma/libplasma \
		graphics/kirigami-addons \
		devel/kf6/kmime \
		devel/kf6/kwindowsystem \
		devel/kf6/kxmlgui \
		security/gpgme \
		textproc/ktextaddons \
		devel/kf6/kcrash \
		security/qgpgme \
		x11/kde-applications/akonadi-search>=${VERSION} \
		x11/kde-applications/akonadi-calendar>=${VERSION} \
		x11/kde-applications/akonadi-contacts>=${VERSION} \
		x11/kde-applications/akonadi-mime>=${VERSION} \
		x11/kde-applications/akonadi>=${VERSION} \
		x11/kde-applications/grantleetheme>=${VERSION} \
		x11/kde-applications/kimap>=${VERSION} \
		x11/kde-applications/libkleo>=${VERSION} \
		x11/kde-applications/kidentitymanagement>=${VERSION} \
		x11/kde-applications/kmailtransport>=${VERSION} \
		x11/kde-applications/kmbox>=${VERSION} \
		x11/kde-applications/kpimtextedit>=${VERSION} \
		x11/kde-applications/libkdepim>=${VERSION} \
		x11/kde-applications/mailcommon>=${VERSION} \
		x11/kde-applications/messagelib>=${VERSION} \
		x11/kde-applications/mimetreeparser>=${VERSION} \
		x11/kde-applications/pimcommon>=${VERSION} \
		x11/qt6/qtdeclarative

.include <bsd.port.mk>
