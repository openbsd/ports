COMMENT =	encode bi-level images with JBIG2

GH_ACCOUNT =	agl
GH_PROJECT =	jbig2enc
GH_TAGNAME =	0.33

SHARED_LIBS =	jbig2enc		0.1	# 0.0.33

CATEGORIES =	graphics

# Apache v2
PERMIT_PACKAGE = Yes

WANTLIB =	${COMPILER_LIBCXX} c leptonica

# requires C++17 support
COMPILER =	base-clang ports-gcc

MODULES =	devel/meson

LIB_DEPENDS =	graphics/leptonica

CONFIGURE_STYLE = meson

.include <bsd.port.mk>
