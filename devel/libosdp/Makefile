COMMENT =	Open Supervised Device Protocol library

V =		4.0.0
PKGNAME =	libosdp-${V}

DIST_TUPLE +=	github osdp-dev libosdp v${V} .
DIST_TUPLE +=	github osdp-dev c-utils de5fd0b21af0fb1c8327b99cda7f2aec754be761 ./utils

SHARED_LIBS =	osdp	1.0

CATEGORIES =	devel

HOMEPAGE =	https://osdp.dev/

MAINTAINER =	Kevin Lo <kevlo@openbsd.org>

# Apache-2.0
PERMIT_PACKAGE=	Yes

WANTLIB =	crypto

MODULES =	devel/cmake

CONFIGURE_ARGS =	-DOPT_BUILD_STATIC=OFF

.include <bsd.port.mk>
