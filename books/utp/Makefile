COMMENT =		comprehensive book on unix text processing

V =			1.0
DISTNAME =		utp-$V
REVISION =		0

CATEGORIES =		books

HOMEPAGE =		http://home.windstream.net/kollar/utp/

MAINTAINER =		Anthony J. Bentley <bentley@openbsd.org>

# CC-BY-1.0
PERMIT_PACKAGE =	Yes

SITES =		https://groff.ffii.org/groff/contrib/documentation/utp/ \
		http://home.windstream.net/kollar/utp/

EXTRACT_ONLY =

DISTFILES =		utp-$V.pdf

NO_BUILD =		Yes
NO_TEST =		Yes

SUBST_VARS =		V

do-install:
	${INSTALL_DATA_DIR} ${PREFIX}/share/doc/utp
	${INSTALL_DATA} ${FULLDISTDIR}/${DISTFILES} ${PREFIX}/share/doc/utp

.include <bsd.port.mk>
