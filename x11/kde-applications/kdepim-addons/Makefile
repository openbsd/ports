COMMENT =	KDE PIM mail related libraries
DISTNAME =	kdepim-addons-${VERSION}
CATEGORIES =	devel

SHARED_LIBS +=  dkimverifyconfigure                      5.1 # 5.13.2
SHARED_LIBS +=  kaddressbookmergelibprivate              2.0 # 5.13.2
SHARED_LIBS +=  kmailmarkdown                            3.1 # 5.13.2
SHARED_LIBS +=  kmailquicktextpluginprivate              2.0 # 5.13.2
SHARED_LIBS +=  shorturlpluginprivate                    2.0 # 5.13.2
SHARED_LIBS +=  expireaccounttrashfolderconfig           2.1 # 5.16.1
SHARED_LIBS +=  folderconfiguresettings                  2.1 # 5.16.1
SHARED_LIBS +=  kmailconfirmbeforedeleting               3.2 # 5.18.3
SHARED_LIBS +=  openurlwithconfigure                     2.1 # 5.19.0
SHARED_LIBS +=  akonadidatasetools                       2.2 # 0.0
SHARED_LIBS +=  KPim6AutoGenerateText                    0.0 # 0.0
SHARED_LIBS +=  adblockplugin                            0.0 # 0.0

WANTLIB += ${MODCARGO_WANTLIB} GL KF6Archive KF6CalendarCore KF6CalendarEvents
WANTLIB += KF6Codecs KF6ColorScheme KF6Completion KF6ConfigCore
WANTLIB += KF6ConfigGui KF6ConfigWidgets KF6Contacts KF6CoreAddons
WANTLIB += KF6Crash KF6DBusAddons KF6GuiAddons KF6Holidays KF6I18n
WANTLIB += KF6IconThemes KF6ItemModels KF6ItemViews KF6JobWidgets
WANTLIB += KF6KCMUtils KF6KCMUtilsCore KF6KCMUtilsQuick KF6KIOCore
WANTLIB += KF6KIOGui KF6KIOWidgets KF6Mime KF6Notifications KF6Prison
WANTLIB += KF6Service KF6SonnetUi KF6SyntaxHighlighting KF6TextAddonsWidgets
WANTLIB += KF6TextAutoGenerateText KF6TextAutoGenerateTextMcpProtocolCore
WANTLIB += KF6TextAutoGenerateTextMcpProtocolWidgets KF6TextCustomEditor
WANTLIB += KF6TextGrammarCheck KF6TextTemplate KF6TextTranslator
WANTLIB += KF6TextUtils KF6WidgetsAddons KF6XmlGui KPim6AddressbookImportExport
WANTLIB += KPim6AkonadiCalendar KPim6AkonadiCalendarCore KPim6AkonadiContactCore
WANTLIB += KPim6AkonadiContactWidgets KPim6AkonadiCore KPim6AkonadiMime
WANTLIB += KPim6AkonadiPrivate KPim6AkonadiWidgets KPim6CalendarSupport
WANTLIB += KPim6EventViews KPim6GrantleeTheme KPim6Gravatar KPim6IMAP
WANTLIB += KPim6IdentityManagementCore KPim6IdentityManagementWidgets
WANTLIB += KPim6ImportWizard KPim6IncidenceEditor KPim6Itinerary
WANTLIB += KPim6KManageSieve KPim6KSieve KPim6KSieveCore KPim6KSieveUi
WANTLIB += KPim6LdapCore KPim6LdapWidgets KPim6Libkdepim KPim6Libkleo
WANTLIB += KPim6MailCommon KPim6MailImporter KPim6MailImporterAkonadi
WANTLIB += KPim6MailTransport KPim6MessageComposer KPim6MessageCore
WANTLIB += KPim6MessageViewer KPim6MimeTreeParser KPim6PimCommon
WANTLIB += KPim6PimCommonActivities KPim6PimCommonAkonadi KPim6PkPass
WANTLIB += KPim6TemplateParser KPim6TextEdit KPim6WebEngineViewer
WANTLIB += PlasmaActivities Qt6Core Qt6DBus Qt6Gui Qt6Network
WANTLIB += Qt6OpenGL Qt6Positioning Qt6PrintSupport Qt6Qml Qt6Quick
WANTLIB += Qt6Sql Qt6WebChannel Qt6WebEngineCore Qt6WebEngineWidgets
WANTLIB += Qt6Widgets Qt6Xml c++ execinfo gpg-error gpgme gpgmepp
WANTLIB += m markdown qgpgmeqt6 util

MODKDE_TRANSLATIONS = yes
MODKDE_DESKTOP_FILE = yes
MODKF5_L10N_CONFLICT = yes

BUILD_DEPENDS =	textproc/libxslt \
		devel/boost

RUN_DEPENDS =	x11/gtk+4,-guic

LIB_DEPENDS =	devel/kf6/karchive \
		devel/kf6/kcalendarcore \
		devel/kf6/kcodecs \
		devel/kf6/kcolorscheme \
		devel/kf6/kcompletion \
		devel/kf6/kconfig \
		devel/kf6/kconfigwidgets \
		devel/kf6/kcontacts \
		devel/kf6/kcoreaddons \
		devel/kf6/kdeclarative \
		devel/kf6/kguiaddons \
		devel/kf6/ki18n \
		devel/kf6/kiconthemes \
		devel/kf6/kio \
		devel/kf6/kitemmodels \
		devel/kf6/kitemviews \
		devel/kf6/kjobwidgets \
		devel/kf6/kservice \
		devel/kf6/kmime \
		devel/kf6/ktexttemplate \
		devel/kf6/kwidgetsaddons \
		devel/kf6/kcrash \
		devel/kf6/kdbusaddons \
		devel/kf6/knotifications \
		devel/kf6/kxmlgui \
		devel/kf6/prison \
		devel/kf6/kholidays \
		devel/kf6/sonnet \
		devel/kf6/syntax-highlighting \
		security/qgpgme \
		textproc/discount \
		textproc/ktextaddons \
		devel/kf6/kcmutils \
		x11/kde-plasma/plasma-activities \
		x11/kde-applications/kldap>=${VERSION} \
		x11/kde-applications/akonadi-calendar>=${VERSION} \
		x11/kde-applications/akonadi-contacts>=${VERSION} \
		x11/kde-applications/akonadi-import-wizard>=${VERSION} \
		x11/kde-applications/akonadi-mime>=${VERSION} \
		x11/kde-applications/akonadi>=${VERSION} \
		x11/kde-applications/calendarsupport>=${VERSION} \
		x11/kde-applications/eventviews>=${VERSION} \
		x11/kde-applications/grantleetheme>=${VERSION} \
		x11/kde-applications/incidenceeditor>=${VERSION} \
		x11/kde-applications/kaddressbook>=${VERSION} \
		x11/kde-applications/kidentitymanagement>=${VERSION} \
		x11/kde-applications/kitinerary>=${VERSION} \
		x11/kde-applications/kmailtransport>=${VERSION} \
		x11/kde-applications/kpimtextedit>=${VERSION} \
		x11/kde-applications/kpkpass>=${VERSION} \
		x11/kde-applications/kimap>=${VERSION} \
		x11/kde-applications/libkleo>=${VERSION} \
		x11/kde-applications/libgravatar>=${VERSION} \
		x11/kde-applications/libkdepim>=${VERSION} \
		x11/kde-applications/libksieve>=${VERSION} \
		x11/kde-applications/mailcommon>=${VERSION} \
		x11/kde-applications/mailimporter>=${VERSION} \
		x11/kde-applications/messagelib>=${VERSION} \
		x11/kde-applications/pimcommon>=${VERSION} \
		x11/qt6/qtdeclarative \
		x11/qt6/qtpositioning \
		x11/qt6/qtwebchannel \
		x11/qt6/qtwebengine

TEST_IS_INTERACTIVE =	X11

BUILD_DEPENDS +=	devel/corrosion

MODULES =		devel/cmake \
			devel/cargo

MODCARGO_BUILD =	No
MODCARGO_INSTALL =	No

MODCARGO_DIST_SUBDIR = ../cargo
MODCARGO_CARGOTOML =	${WRKSRC}/plugins/webengineurlinterceptor/adblock/Cargo.toml

CONFIGURE_ENV +=	CARGO_HOME=${WRKDIR}/cargo-home
MAKE_ENV +=		CARGO_HOME=${WRKDIR}/cargo-home

CXXBRIDGE_V =		1.0.189
CXXBRIDGE_LOCKFILE =	cxxbridge-cargo.lock

pre-configure:
	# We ship our own Cargo.lock for cxxbridge-cmd so the build resolves
	# against the vendored crates instead of reaching out to crates.io
	cp ${FILESDIR}/${CXXBRIDGE_LOCKFILE} \
		${MODCARGO_VENDOR_DIR}/cxxbridge-cmd-${CXXBRIDGE_V}/Cargo.lock
	# We replaced Cargo.lock so we drop its entry from .cargo-checksum.json
	# because otherwise cargo's integrity check fails the --locked build.
	cd ${MODCARGO_VENDOR_DIR}/cxxbridge-cmd-${CXXBRIDGE_V} && \
		sed -i 's,"Cargo.lock":"[0-9a-f]*"\,,,' .cargo-checksum.json
	mkdir -p ${WRKDIR}/cargo-home
	printf '%s\n' \
		'[source.crates-io]' \
		'replace-with = "modcargo"' \
		'[source.modcargo]' \
		'directory = "${MODCARGO_VENDOR_DIR}"' \
		'[net]' \
		'offline = true' \
		> ${WRKDIR}/cargo-home/config.toml

# This file includes MODCARGO_CARGOTOML and CXXBRIDGE_LOCKFILE crates.
.include "crates.inc"

.include <bsd.port.mk>
