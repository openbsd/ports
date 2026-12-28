COMMENT =		Controller Area Network (CAN) interface module for Python

MODPY_DISTV =		4.7.0
DISTNAME =		python_can-${MODPY_DISTV}
PKGNAME =		py-can-${MODPY_DISTV}

CATEGORIES =		comms

HOMEPAGE =		https://github.com/hardbyte/python-can

MAINTAINER =		Martin Reindl <martin@catai.org>

# LGPLv3 only
PERMIT_PACKAGE =	Yes

MODULES =		lang/python
MODPY_PI =		Yes
MODPY_PYBUILD =		setuptools_scm

RUN_DEPENDS =		devel/py-serial \
			devel/py-wrapt<3 \
			sysutils/py-packaging

TEST_DEPENDS =		devel/py-hypothesis \
			devel/py-parameterized \
			devel/py-test-cov \
			devel/py-test-timeout

# Skip the udp_multicast tests: they need network (multicast) access.
MODPY_PYTEST_ARGS =	test \
			--continue-on-collection-errors \
			-k "not udp_multicast and not UdpMulticast"

.include <bsd.port.mk>
