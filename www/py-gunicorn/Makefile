COMMENT=	Python WSGI HTTP server

MODPY_DISTV=	27.0.1
DISTNAME=	gunicorn-${MODPY_DISTV}
PKGNAME=	py-${DISTNAME}
CATEGORIES=	www

# https://github.com/benoitc/gunicorn
HOMEPAGE=	https://gunicorn.org/

# MIT
PERMIT_PACKAGE=	Yes

MODULES=	lang/python
MODPY_PYBUILD=	setuptools
MODPY_PI=	Yes

RUN_DEPENDS=	www/py-multidict \
		www/py-aiohttp

TEST_DEPENDS=	${FULLPKGNAME}:${BUILD_PKGPATH} \
		devel/py-coverage \
		devel/py-gevent \
		devel/py-test-cov
# some other tests may also hang; perhaps add timeout ???
MODPY_PYTEST_IGNORE= tests/test_control_socket_integration.py # hangs

.include <bsd.port.mk>
