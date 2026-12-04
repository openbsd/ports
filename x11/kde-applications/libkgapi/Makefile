COMMENT =	KDE-based library for accessing various Google services
DISTNAME =	libkgapi-${VERSION}
CATEGORIES =	www devel

REVISION =	0

SHARED_LIBS +=	KPim6GAPIBlogger          0.0 # 0.0
SHARED_LIBS +=	KPim6GAPICalendar         0.0 # 0.0
SHARED_LIBS +=	KPim6GAPICore             0.1 # 0.0
SHARED_LIBS +=	KPim6GAPIDrive            0.0 # 0.0
SHARED_LIBS +=	KPim6GAPILatitude         0.0 # 0.0
SHARED_LIBS +=	KPim6GAPIMaps             0.0 # 0.0
SHARED_LIBS +=	KPim6GAPIPeople           0.1 # 0.0
SHARED_LIBS +=	KPim6GAPITasks            0.0 # 0.0
SHARED_LIBS +=  kdexoauth2                3.0 # 0.0

WANTLIB += ${COMPILER_LIBCXX} GL KF6CalendarCore KF6Contacts KF6Wallet
WANTLIB += Qt6Core Qt6Gui Qt6Network m

MODKDE_TRANSLATIONS = yes

BUILD_DEPENDS =	devel/kf6/kcoreaddons \
		security/cyrus-sasl2

RUN_DEPENDS =	devel/kf6/kcoreaddons \
		security/cyrus-sasl2

LIB_DEPENDS =	devel/kf6/kcalendarcore \
		devel/kf6/kcontacts \
		devel/kf6/kwallet

# cyrus-sasl only loads plugins through their libtool .la file; without it
# the XOAUTH2 mechanism is never offered and KIMAP/KSMTP logins to Google fail.
post-install:
	printf "dlname='libkdexoauth2.so.%s'\nlibrary_names='libkdexoauth2.so.%s'\nold_library=''\ninstalled=yes\nlibdir='%s'\n" \
	    ${LIBkdexoauth2_VERSION} ${LIBkdexoauth2_VERSION} ${TRUEPREFIX}/lib/sasl2 \
	    > ${PREFIX}/lib/sasl2/libkdexoauth2.la

.include <bsd.port.mk>
