COMMENT=	free H.264/MPEG-4 AVC encoder

DISTNAME=	x264-20250909
GH_ACCOUNT=	brad0
GH_PROJECT=	x264
GH_COMMIT=	0480cb05fa188d37ae87e8f4fd8f1aea3711f7ee
REVISION=	0
CATEGORIES=	multimedia

SHARED_LIBS=	x264	26.0

HOMEPAGE=	https://www.videolan.org/developers/x264.html

MAINTAINER=	Brad Smith <brad@comstyle.com>

# GPLv2+
PERMIT_PACKAGE=	Yes

WANTLIB=	c m pthread

# XXX requires __sync builtin
COMPILER=	base-clang ports-gcc
COMPILER_LANGS=	c

.if ${MACHINE_ARCH} == "amd64"
BUILD_DEPENDS+=	devel/nasm
CONFIGURE_ENV+=	AS="nasm ${DEBUG}"
.endif

DEBUG_PACKAGES= ${BUILD_PACKAGES}

SEPARATE_BUILD=	Yes
USE_GMAKE=	Yes
CONFIGURE_STYLE= simple
CONFIGURE_ENV+=	API=${LIBx264_VERSION}
CONFIGURE_ARGS+=--prefix=${PREFIX} \
		--bashcompletionsdir=${LOCALBASE}/share/bash-completion/completions \
		--enable-bashcompletion \
		--enable-shared \
		--enable-static \
		--system-libx264 \
		--disable-ffms \
		--disable-gpac \
		--disable-lavf \
		--disable-swscale

.if ${MACHINE_ARCH} == "arm" || ${MACHINE_ARCH} == "i386" || \
    ${MACHINE_ARCH} == "mips64" || ${MACHINE_ARCH} == "mips64el" || \
    ${MACHINE_ARCH} == "powerpc"
CONFIGURE_ARGS+=--disable-asm
.endif

do-test:
	cd ${WRKBUILD} && ${SETENV} ${MAKE_ENV} ${MAKE_PROGRAM} ${MAKE_FLAGS} \
	    checkasm8 checkasm10
	cd ${WRKBUILD} && ./checkasm8 && ./checkasm10

.include <bsd.port.mk>
