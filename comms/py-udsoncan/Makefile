COMMENT =		Unified Diagnostic Services (ISO 14229) client for Python

MODPY_DISTV =		1.26.1
DIST_TUPLE =		github pylessard python-udsoncan v${MODPY_DISTV} .
PKGNAME =		py-udsoncan-${MODPY_DISTV}

CATEGORIES =		comms

HOMEPAGE =		https://github.com/pylessard/python-udsoncan

MAINTAINER =		Martin Reindl <martin@catai.org>

# MIT
PERMIT_PACKAGE =	Yes

MODULES =		lang/python
MODPY_PYBUILD =		setuptools

RUN_DEPENDS =		comms/py-can \
			comms/py-can-isotp

MODPY_PYTEST_ARGS =	test

.include <bsd.port.mk>
