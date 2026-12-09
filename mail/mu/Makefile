COMMENT=	maildir indexer and searcher with emacs frontend

GUILE_V =	3.0

FLAVORS =	guile
FLAVOR ?=

SHARED_LIBS =	guile-mu	0.2

CATEGORIES =	mail
HOMEPAGE =	https://www.djcbsoftware.nl/code/mu/

MAINTAINER =	Stefan Hagen <sh+ports@codevoid.de>

# GPLv3+
PERMIT_PACKAGE =	Yes

WANTLIB += ${COMPILER_LIBCXX} c fmt gio-2.0 glib-2.0 gmime-3.0 gobject-2.0
WANTLIB += m xapian

DIST_TUPLE =	github djcb mu v1.12.15 .
REVISION =	0

EXTRACT_SUFX =	.tar.xz

MODULES =	devel/meson

BUILD_DEPENDS =	emacs->=26.3:editors/emacs \
		print/texinfo

LIB_DEPENDS =	databases/xapian-core \
		devel/fmt \
		devel/glib2 \
		mail/gmime30

# C++17
COMPILER=	base-clang ports-gcc

.if ${FLAVOR} == "guile"
WANTLIB +=	guile-${GUILE_V}
LIB_DEPENDS +=	lang/guile3
.else
CONFIGURE_ARGS +=	-Dguile=disabled
.endif

# needs readline >= 8.0
CONFIGURE_ARGS +=	-Dreadline=disabled -Dcld2=disabled

pre-configure:
	sed -e 's/exec guile/exec guile${GUILE_V}/' -i \
		${WRKDIST}/guile/*/*.scm
	ln -fs ${LOCALBASE}/bin/gmakeinfo ${WRKDIR}/bin/makeinfo

post-install:
	mv ${WRKINST}/${TRUEPREFIX}/share/info/*.info \
		${WRKINST}/${TRUEPREFIX}/info/
	rm -r ${WRKINST}/${TRUEPREFIX}/share/info

.include <bsd.port.mk>
