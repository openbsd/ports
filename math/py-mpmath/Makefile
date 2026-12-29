COMMENT=	library for arbitrary-precision floating-point arithmetic

MODPY_DISTV=	1.3.0
DISTNAME=	mpmath-${MODPY_DISTV}
PKGNAME=	py-${DISTNAME}
CATEGORIES=	math

HOMEPAGE=	http://mpmath.org/

# New BSD
PERMIT_PACKAGE=	Yes

MODULES=	lang/python
MODPY_PYBUILD=	setuptools_scm
MODPY_PI=	Yes

# can probably go away with 1.4
MODPY_PYTEST_ARGS= mpmath

post-install:
	rm -rf ${WRKINST}${MODPY_SITEPKG}/mpmath/tests

.include <bsd.port.mk>
