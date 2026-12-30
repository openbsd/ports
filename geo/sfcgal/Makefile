COMMENT =		CGAL wrapper implementing 2D/3D operations on OGC features
DPB_PROPERTIES =	parallel

V =			v2.3.0
DISTNAME =		SFCGAL-${V}
PKGNAME =		${DISTNAME:L:S/v//}
SHARED_LIBS +=	SFCGAL	1.0 # 0.0
REVISION =		0

CATEGORIES =		geo math

HOMEPAGE =		https://sfcgal.gitlab.io/SFCGAL/

# LGPLv3+ and GPLv3+; see https://www.cgal.org/license.html
PERMIT_PACKAGE =	Yes

COMPILER =		base-clang ports-gcc
SITES =			https://gitlab.com/sfcgal/SFCGAL/-/archive/${V}/

MODULES =		devel/cmake

BUILD_DEPENDS +=	math/cgal \
			textproc/nlohmann-json

LIB_DEPENDS +=		devel/boost>=1.84.0p8 \
			devel/gmp,-cxx \
			devel/gmp,-main \
			devel/mpfr

TEST_DEPENDS =		${FULLPKGNAME}:${BUILD_PKGPATH}

WANTLIB += ${COMPILER_LIBCXX} boost_atomic-mt boost_chrono-mt
WANTLIB += boost_container-mt boost_date_time-mt
WANTLIB += boost_program_options-mt boost_serialization-mt boost_thread-mt
WANTLIB += boost_regex-mt boost_unit_test_framework-mt c gmp gmpxx
WANTLIB += m mpfr

CONFIGURE_ARGS +=	-DSFCGAL_BUILD_TESTS:BOOL=ON \
			-DSFCGAL_BUILD_CLI:BOOL=ON \
			-DUSE_CCACHE=OFF

.include <bsd.port.mk>
