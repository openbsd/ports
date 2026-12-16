COMMENT=	Hatch plugin for versioning with your preferred VCS

MODPY_DISTV=	0.5.0
DISTNAME=	hatch_vcs-${MODPY_DISTV}
PKGNAME=	py-${DISTNAME}
REVISION=	0

CATEGORIES=	devel

# MIT
PERMIT_PACKAGE=	Yes

MODULES=	lang/python
MODPY_PI=	Yes
MODPY_PYTEST=	Yes

MODPY_PYBUILD=	hatchling

# if the setuptools_scm RDEP is dropped, adjust the setuptools_scm
# check in python.port.mk (and make sure BDEPs are added to other
# ports if needed)
RUN_DEPENDS=	devel/py-setuptools_scm \
		devel/py-hatchling

.include <bsd.port.mk>
