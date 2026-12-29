COMMENT=	computer algebra system (CAS) in Python

MODPY_DISTV=	1.14.0
REVISION=	0
DISTNAME=	sympy-${MODPY_DISTV}
PKGNAME=	py-${DISTNAME}

CATEGORIES=	math

HOMEPAGE=	https://www.sympy.org

# New BSD
PERMIT_PACKAGE=	Yes

MODULES=	lang/python
MODPY_PYBUILD=	setuptools
MODPY_PI=	Yes

RUN_DEPENDS=	devel/ipython \
		math/py-mpmath<1.4 # spec in setup.py

TEST_DEPENDS=	graphics/py-matplotlib \
		math/py-numpy

TEST_IS_INTERACTIVE=X11

PORTHOME=	${WRKSRC}

.include <bsd.port.mk>
