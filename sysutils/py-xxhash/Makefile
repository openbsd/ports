COMMENT=	Python binding for xxHash

MODPY_DISTV=	4.1.0
DISTNAME=	xxhash-${MODPY_DISTV}
PKGNAME=	py-${DISTNAME}

CATEGORIES=	sysutils devel

HOMEPAGE=	https://github.com/ifduyue/python-xxhash

# BSD
PERMIT_PACKAGE=	Yes

MODULES=	lang/python
MODPY_PYBUILD=	setuptools
MODPY_PI=	Yes

MODPY_TEST_LINK_SO= Yes
MODPY_TEST_IGNORE= tests/test_stubs_pyright.py

RUN_DEPENDS=	sysutils/xxhash
TEST_DEPENDS=	devel/py-test-benchmark

.include <bsd.port.mk>
