COMMENT=	scalable AV1 encoder

VER=		4.3.1
GH_ACCOUNT=	aomediacodec
GH_PROJECT=	SVT-AV1
GH_TAGNAME=	v${VER}
PKGNAME=	svt-av1-${VER}
CATEGORIES=	multimedia

SHARED_LIBS=	SvtAv1Enc	6.0

MAINTAINER=	Brad Smith <brad@comstyle.com>

# BSD
PERMIT_PACKAGE=	Yes

WANTLIB=	c m pthread

COMPILER=	base-clang ports-gcc
COMPILER_LANGS=	c

DEBUG_PACKAGES=	${BUILD_PACKAGES}

MODULES=	devel/cmake

.if ${MACHINE_ARCH} == "amd64"
BUILD_DEPENDS+=	devel/nasm
.endif

# BUILD_TESTING changes how the library is built, so the unit and API
# tests get their own build directory. The E2E tests are not built, as
# they need libaom from git and test vectors, but configuring them still
# needs git(1).
TEST_DEPENDS=	devel/git

SVT_TEST_BUILD=	${WRKDIR}/build-test

do-test:
	mkdir -p ${SVT_TEST_BUILD}
	${MODCMAKE_configure:S|${WRKBUILD}|${SVT_TEST_BUILD}|g} \
		-DBUILD_TESTING=On -DCMAKE_OUTPUT_DIRECTORY=${SVT_TEST_BUILD}/Bin
	${MODCMAKE_BUILD_TARGET:S|${WRKBUILD}|${SVT_TEST_BUILD}|g} \
		--target SvtAv1UnitTests SvtAv1ApiTests
	cd ${SVT_TEST_BUILD}/Bin && ${SETENV} ${ALL_TEST_ENV} ./SvtAv1UnitTests
	cd ${SVT_TEST_BUILD}/Bin && ${SETENV} ${ALL_TEST_ENV} ./SvtAv1ApiTests

.include <bsd.port.mk>
