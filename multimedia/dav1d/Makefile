COMMENT=	small and fast AV1 decoder

#################################################################################
#  /!\ DO NOT UPDATE WITHOUT RUNNING TESTS ON ARM64 (XONLY) and AMD64 (IBT) /!\ #
#################################################################################

VER=		1.5.5
DISTNAME=	dav1d-${VER}
CATEGORIES=	multimedia
SITES=		https://downloads.videolan.org/pub/videolan/dav1d/${VER}/
EXTRACT_SUFX=	.tar.xz

SHARED_LIBS=	dav1d	3.0

HOMEPAGE=	https://code.videolan.org/videolan/dav1d/

MAINTAINER=	Brad Smith <brad@comstyle.com>

# BSD
PERMIT_PACKAGE=	Yes

WANTLIB=	c m pthread

MODULES=	devel/meson

# atomic ops, stdatomic.h
COMPILER=	base-clang ports-gcc
COMPILER_LANGS=	c

.if ${MACHINE_ARCH} == "amd64" || ${MACHINE_ARCH} == "i386"
BUILD_DEPENDS+=	devel/nasm
.endif

CONFIGURE_ARGS+=-Ddefault_library=both \
		-Dxxhash_muxer=disabled

.if ${MACHINE_ARCH} == "arm"
CONFIGURE_ARGS+=-Denable_asm=false
# XXX SIGBUS otherwise
CFLAGS+=	-O1
.endif

TESTDATA=	dav1d-test-data-${VER}
SUPDISTFILES.td= ${TESTDATA}.tar.gz
SITES.td=	https://code.videolan.org/videolan/dav1d-test-data/-/archive/${VER}/

pre-test:
	@if ! [ -e ${FULLDISTDIR}/${TESTDATA}.tar.gz ]; then \
		echo "\n>>> Test data not fetched, running checkasm and header tests only."; \
		echo ">>> For the full test suite run: make fetch-all\n"; \
	elif ! [ -d ${WRKSRC}/tests/dav1d-test-data ]; then \
		tar -C ${WRKSRC}/tests -xzf ${FULLDISTDIR}/${TESTDATA}.tar.gz && \
		mv ${WRKSRC}/tests/${TESTDATA}* ${WRKSRC}/tests/dav1d-test-data && \
		${MODMESON_configure} --reconfigure -Dtestdata_tests=true; \
	fi

.include <bsd.port.mk>
