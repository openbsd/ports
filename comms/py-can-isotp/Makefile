COMMENT =		ISO-TP (ISO 15765-2) transport protocol for Python

MODPY_DISTV =		2.0.7
DIST_TUPLE =		github pylessard python-can-isotp v${MODPY_DISTV} .
PKGNAME =		py-can-isotp-${MODPY_DISTV}

CATEGORIES =		comms

HOMEPAGE =		https://github.com/pylessard/python-can-isotp

MAINTAINER =		Martin Reindl <martin@catai.org>

# MIT
PERMIT_PACKAGE =	Yes

MODULES =		lang/python
MODPY_PYBUILD =		setuptools

RUN_DEPENDS =		comms/py-can

MODPY_PYTEST_ARGS =	test

.include <bsd.port.mk>
