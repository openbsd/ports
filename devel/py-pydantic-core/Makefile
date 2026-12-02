COMMENT =		data validation using Python type hints

MODPY_DISTV =		2.50.5
DISTNAME =		pydantic_core-${MODPY_DISTV}
PKGNAME =		py-pydantic-core-${MODPY_DISTV}

CATEGORIES =		devel

MAINTAINER =		Renaud Allard <renaud@allard.it>

# MIT License
PERMIT_PACKAGE =	Yes

MODULES =		lang/python

MODPY_PI =		Yes
MODPY_PYBUILD =		maturin

WANTLIB +=		${MODCARGO_WANTLIB}
MAKE_ENV +=		${MODCARGO_ENV}

BUILD_DEPENDS =		devel/py-typing-extensions
RUN_DEPENDS =		devel/py-typing-extensions
TEST_DEPENDS =		devel/py-coverage \
			devel/py-dateutil \
			devel/py-dirty-equals \
			devel/py-hypothesis \
			devel/py-inline-snapshot \
			devel/py-test-mock \
			devel/py-test-timeout \
			devel/py-test-run-parallel \
			devel/py-test-benchmark \
			devel/py-typing-inspection \
			math/py-pandas
# needs https://pypi.org/project/pytest-examples
MODPY_PYTEST_IGNORE =	tests/test_docstrings.py
PORTHOME =		${WRKDIR}

.include "crates.inc"
.include <bsd.port.mk>
