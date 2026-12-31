COMMENT=	mixed-radix Fast Fourier Transform

CATEGORIES=	math

GH_ACCOUNT=	mborgerding
GH_PROJECT=	kissfft
GH_TAGNAME=	131.2.0

SHARED_LIBS +=	kissfft-float             0.0 # 0.0

# BSD3
PERMIT_PACKAGE=	Yes

WANTLIB += c m png

COMPILER =		base-clang ports-gcc

MODULES =		devel/cmake

# needed for tests/
BUILD_DEPENDS +=	math/fftw3

LIB_DEPENDS =		graphics/png

CONFIGURE_ARGS +=	-DBUILD_SHARED_LIBS=ON \
			-DKISSFFT_TOOLS=ON

.include <bsd.port.mk>
