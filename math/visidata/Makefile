COMMENT=	console-based multitool to explore and arrange tabular data

MODPY_DISTV=	3.5.1
DISTNAME=	visidata-${MODPY_DISTV}

CATEGORIES=	math textproc

HOMEPAGE=	https://visidata.org/

MAINTAINER=	Stuart Henderson <stu.ports@spacehopper.org>

# GPLv3
PERMIT_PACKAGE=	Yes

MODULES=	lang/python
MODPY_PYBUILD=	setuptools
MODPY_PI=	Yes

RUN_DEPENDS=	devel/desktop-file-utils \
		devel/py-dateutil \
		x11/gtk+4,-guic

# pypi sdist lacks tests, github tar lacks manuals
NO_TEST=	Yes

.include <bsd.port.mk>
