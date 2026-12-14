COMMENT=        date and time handling functions from netcdf4-python

MODPY_DISTV=    1.6.6.1
DISTNAME=       cftime-${MODPY_DISTV}
PKGNAME=        py-${DISTNAME}

CATEGORIES=     math

HOMEPAGE=       https://unidata.github.io/cftime/

MAINTAINER=     Martin Reindl <martin@catai.org>

# MIT
PERMIT_PACKAGE= Yes

WANTLIB +=      ${MODPY_WANTLIB} pthread

MODULES=        lang/python
MODPY_PYBUILD=  setuptools
MODPY_PI=       Yes

BUILD_DEPENDS=  lang/cython \
                math/py-numpy

RUN_DEPENDS=    math/py-numpy

TEST_DEPENDS=   devel/py-test

.include <bsd.port.mk>
