COMMENT=	tiny and efficient C++/Python bindings

MODPY_DISTV=	3.1.0
DISTNAME=	nanobind-${MODPY_DISTV}
PKGNAME=	py-${DISTNAME}

CATEGORIES=	devel

# https://github.com/wjakob/nanobind
HOMEPAGE=	https://nanobind.readthedocs.io/

# BSD
PERMIT_PACKAGE=	Yes

MODULES=	lang/python
MODPY_PYBUILD=	scikit-build-core
MODPY_PI=	Yes

MODPY_TEST_DIR= ${WRKSRC}/build/tests
TEST_DEPENDS=	math/eigen3

pre-test:
	cd ${WRKSRC}; \
		mkdir -p build; \
		cd build; \
		cmake ..; \
		make -j${MAKE_JOBS}

.include <bsd.port.mk>
