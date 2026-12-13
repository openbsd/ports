COMMENT =		interface with Tuya WiFi smart devices

GH_ACCOUNT =		jasonacox
GH_PROJECT =		tinytuya
GH_TAGNAME =		v1.21.2
PKGNAME =		py-${DISTNAME}

CATEGORIES =		net

HOMEPAGE =		https://github.com/jasonacox/tinytuya

MAINTAINER =		Martin Reindl <martin@catai.org>

# MIT
PERMIT_PACKAGE =	Yes

MODULES =		lang/python
MODPY_PYBUILD =		setuptools

RUN_DEPENDS =		devel/py-colorama \
			security/py-cryptography \
			www/py-requests
BUILD_DEPENDS =		${RUN_DEPENDS}

# tests.py and testcontrib.py use mocks; test.py needs a real device
do-test:
	cd ${WRKSRC} && ${MODPY_BIN} -m tests && ${MODPY_BIN} testcontrib.py

.include <bsd.port.mk>
