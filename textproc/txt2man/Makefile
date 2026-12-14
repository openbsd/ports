COMMENT =		convert ASCII text to man page

GH_ACCOUNT =		mvertes
GH_PROJECT =		txt2man
GH_TAGNAME =		txt2man-1.7.1
PKGNAME =		${GH_TAGNAME}

CATEGORIES =		textproc

HOMEPAGE =		https://github.com/mvertes/txt2man

# GPLv2+
PERMIT_PACKAGE =	Yes

BUILD_DEPENDS =		${RUN_DEPENDS}
RUN_DEPENDS =		archivers/bzip2 \
			lang/gawk \
			textproc/groff

USE_GMAKE =		Yes
FAKE_FLAGS =		prefix=${WRKINST}${PREFIX}

NO_TEST =		Yes

.include <bsd.port.mk>
