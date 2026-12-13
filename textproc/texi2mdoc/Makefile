COMMENT =		convert Texinfo data to mdoc input

DISTNAME =		texi2mdoc-0.1.2
REVISION =		3

CATEGORIES =		textproc

HOMEPAGE =		https://mandoc.bsd.lv/texi2mdoc/

MAINTAINER =		Anthony J. Bentley <bentley@openbsd.org>

DEBUG_PACKAGES =	${BUILD_PACKAGES}

# ISC
PERMIT_PACKAGE =	Yes

WANTLIB += c

SITES =			https://mandoc.bsd.lv/texi2mdoc/snapshots/
EXTRACT_SUFX =		.tgz

MAKE_FLAGS =		CC="${CC}"

NO_TEST =		Yes

.include <bsd.port.mk>
