COMMENT =		automatically mock HTTP interactions to speed testing

MODPY_DISTV =		9.4.2
DISTNAME =		vcrpy-${MODPY_DISTV}
PKGNAME =		py-vcrpy-${MODPY_DISTV}

CATEGORIES =		www

HOMEPAGE =		https://github.com/kevin1024/vcrpy

MAINTAINER =		Pamela Mosiejczuk <pamela@openbsd.org>

# MIT
PERMIT_PACKAGE =	Yes

MODULES =		lang/python
MODPY_PYBUILD =		setuptools
MODPY_PI =		Yes

RUN_DEPENDS =		devel/py-wrapt \
			textproc/py-yaml

# online tests need network access; test_post_file needs .editorconfig,
# which is not in the sdist
MODPY_PYTEST_ARGS =	-m 'not online' -k 'not test_post_file'
# trust the self-signed cert of the pytest-httpbin test server
TEST_ENV =		REQUESTS_CA_BUNDLE=${MODPY_SITEPKG}/pytest_httpbin/certs/client.pem

TEST_DEPENDS =		devel/py-mock \
			devel/py-test-aiohttp \
			devel/py-test-asyncio \
			devel/py-test-cov \
			devel/py-test-httpbin \
			net/py-boto3 \
			www/py-aiohttp \
			www/py-httplib2 \
			www/py-httpx \
			www/py-requests \
			www/py-tornado

.include <bsd.port.mk>
