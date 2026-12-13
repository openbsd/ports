COMMENT =	gnu collaborative international dictionary of english

DISTNAME =	gcide-0.54
REVISION =	0

CATEGORIES =	books

HOMEPAGE =	http://gcide.gnu.org.ua/

MAINTAINER =	Anthony J. Bentley <bentley@openbsd.org>

# GPLv3+
PERMIT_PACKAGE =	Yes

SITES =			${SITE_GNU:=gcide/}

NO_BUILD =		Yes
NO_TEST =		Yes

do-install:
	${INSTALL_DATA_DIR} ${PREFIX}/share/doc/gcide
	${INSTALL_DATA} ${WRKDIST}/* ${PREFIX}/share/doc/gcide

.include <bsd.port.mk>
