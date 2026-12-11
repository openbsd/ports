COMMENT=	library for dynamic creation of images

#V=		2.3.3
#DISTNAME=	libgd-$V
#PKGNAME=	gd-$V
GH_ACCOUNT=	libgd
GH_PROJECT=	libgd
GH_COMMIT=	3e04b12b67e91bd60528421bbff490eb4b181247
REVISION=	0
DISTNAME=	libgd-2.4.0pre20261007
PKGNAME=	${DISTNAME:S-lib--}

MAINTAINER=	Stuart Henderson <stu.ports@spacehopper.org>

SHARED_LIBS +=	gd                   23.1     # 3.0

CATEGORIES=	graphics

HOMEPAGE=	https://libgd.github.io/
#SITES=		https://github.com/libgd/libgd/releases/download/${PKGNAME}/

PERMIT_PACKAGE=	Yes

WANTLIB += ${COMPILER_LIBCXX} c fontconfig freetype iconv jpeg
WANTLIB += m png tiff webp webpdemux webpmux z

COMPILER=	base-clang ports-gcc
DEBUG_PACKAGES=	${BUILD_PACKAGES}

MODULES=	devel/cmake

LIB_DEPENDS=	converters/libiconv \
		graphics/jpeg \
		graphics/libwebp \
		graphics/png \
		graphics/tiff

CONFIGURE_ARGS=	-DBUILD_STATIC_LIBS=ON \
		-DBUILD_EXAMPLES=0 \
		-DENABLE_FONTCONFIG=1 \
		-DENABLE_FREETYPE=1 \
		-DENABLE_GD_FORMATS=1 \
		-DENABLE_ICONV=1 \
		-DENABLE_JPEG=1 \
		-DENABLE_PNG=1 \
		-DENABLE_TIFF=1 \
		-DENABLE_WEBP=1

# Could be enabled if needed:
# graphics/libavif, multimedia/libheif, graphics/libimagequant
CONFIGURE_ARGS += \
		-DENABLE_AVIF=0 \
		-DENABLE_HEIF=0 \
		-DENABLE_LIQ=0

# to build tests, don't be confused by the BUILD_TESTS=1 in CMakeLists.txt,
# you need this:
#CONFIGURE_ARGS += -DBUILD_TEST=ON
# but tests build seems to pick up various optional things and some of the
# branches of that are broken (typos etc)

post-install:
	mv ${PREFIX}/share/doc/gd-* ${PREFIX}/share/doc/gd

.include <bsd.port.mk>
