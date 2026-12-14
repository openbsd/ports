COMMENT =		C implementations of functions for use within SABnzbd

MODPY_DISTV =		10.5.0
EPOCH =			0
DISTNAME =		sabctools-${MODPY_DISTV}
PKGNAME =		py-sabctools-${MODPY_DISTV}

CATEGORIES =		news

MAINTAINER =		Bjorn Ketelaars <bket@openbsd.org>

HOMEPAGE =		https://github.com/sabnzbd/sabctools

# GPLv2
PERMIT_PACKAGE =	Yes

WANTLIB =		${COMPILER_LIBCXX} m

# C++17
COMPILER =		base-clang ports-gcc

MODULES =		lang/python
MODPY_PI =		Yes
MODPY_PYBUILD =		scikit-build-core

TEST_DEPENDS =		net/py-portend \
			textproc/py-chardet

.include <bsd.port.mk>
