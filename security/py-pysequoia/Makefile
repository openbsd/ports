COMMENT=	OpenPGP facilities using Sequoia-PGP library

MODPY_DISTV=	0.1.36
DISTNAME=	pysequoia-${MODPY_DISTV}
PKGNAME=	py-${DISTNAME}

CATEGORIES=	security devel

HOMEPAGE=	https://github.com/wiktor-k/pysequoia

MAINTAINER =	Florian Viehweger <openbsd@out-of-creativity.de>

# Apache 2
PERMIT_PACKAGE=	Yes

WANTLIB +=	${MODCARGO_WANTLIB} m

MODULES=	lang/python
MODPY_PI=	Yes
MODPY_PYBUILD=	maturin

RUN_DEPENDS=	security/py-cryptography

.include "crates.inc"

.include <bsd.port.mk>
