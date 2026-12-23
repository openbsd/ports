COMMENT =	unicode validator and transcoder with SIMD

VERSION =	9.6.0
DIST_TUPLE +=	github simdutf simdutf v${VERSION} .
REVISION =	0

SHARED_LIBS =	simdutf 2.1 # 40.0.0

CATEGORIES =	textproc devel

HOMEPAGE =	https://simdutf.github.io/simdutf/

MAINTAINER =	Volker Schlecht <volker@openbsd.org>

# Apache 2.0, MIT
PERMIT_PACKAGE =	Yes

WANTLIB += ${COMPILER_LIBCXX} c iconv m

LIB_DEPENDS =		converters/libiconv

# C++17
COMPILER =		base-clang ports-gcc
MODULES =		lang/python \
			devel/cmake
MODPY_RUNDEP =		No
CONFIGURE_STYLE =	cmake
CONFIGURE_ARGS +=	-DBUILD_SHARED_LIBS=ON \
			-DSIMDUTF_CXX_STANDARD=20

# bundled tools don't build on gcc archs
.include <bsd.port.arch.mk>
.if ${PROPERTIES:Mclang}
PKG_ARGS +=		-Dtools=1
CONFIGURE_ARGS +=	-DSIMDUTF_TOOLS=ON
.else
PKG_ARGS +=		-Dtools=0
CONFIGURE_ARGS +=	-DSIMDUTF_TOOLS=OFF
.endif

.include <bsd.port.mk>
