COMMENT =		Diagnostic over IP (ISO 13400) client for Python

MODPY_DISTV =		1.3.0
DISTNAME =		doipclient-${MODPY_DISTV}
PKGNAME =		py-${DISTNAME}

CATEGORIES =		net

HOMEPAGE =		https://github.com/jacobschaer/python-doipclient

MAINTAINER =		Martin Reindl <martin@catai.org>

# MIT
PERMIT_PACKAGE =	Yes

MODULES =		lang/python
MODPY_PI =		Yes
MODPY_PYBUILD =		setuptools

RUN_DEPENDS =		comms/py-udsoncan

MODPY_PYTEST_ARGS =	tests

.include <bsd.port.mk>
