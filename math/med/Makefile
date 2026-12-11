COMMENT =		library for reading and writing MED files

V =			6.0.1
PKGNAME =		med-${V}

# Official sources site seems down:
# https://files.salome-platform.org/Salome/medfile/med-${V}.tar.bz2
# Use mirror in the meantime:
# https://github.com/chennes/med
DIST_TUPLE +=		github chennes med v${V} .

SHARED_LIBS +=		med		1.0 # 0.0
SHARED_LIBS +=		medC		1.0 # 0.0
SHARED_LIBS +=		medfwrap	1.0 # 0.0
SHARED_LIBS +=		medimport	1.0 # 0.0

CATEGORIES =		math
HOMEPAGE =		https://www.salome-platform.org/
MAINTAINER =		Johannes Thyssen Tishman <jtt@openbsd.org>

# LGPLv3
PERMIT_PACKAGE =	Yes

WANTLIB +=		${COMPILER_LIBCXX} c hdf5 m

COMPILER =		base-clang ports-gcc
MODULES =		devel/cmake \
			fortran

LIB_DEPENDS =		math/hdf5

CONFIGURE_ARGS =	-DMEDFILE_BUILD_DOC=OFF \
			-DMEDFILE_BUILD_FORTRAN=OFF \
			-DMEDFILE_BUILD_PYTHON=OFF \
			-DMEDFILE_BUILD_SHARED_LIBS=ON \
			-DMEDFILE_BUILD_STATIC_LIBS=OFF \
			-DMEDFILE_INSTALL_DOC=OFF \
			-DMEDFILE_USE_MPI=OFF \
			-DMEDFILE_USE_UNICODE=ON

# Running tests with MAKE_JOBS > 1 causes inconsistent results.
CONFIGURE_ARGS +=	-DMEDFILE_BUILD_TESTS=ON

# Avoid picking up headers from older versions that are already installed by
# making sure headers in ${WRKSRC}/include are included before
# ${LOCALBASE}/include.
CONFIGURE_ARGS +=	-DCMAKE_INCLUDE_DIRECTORIES_BEFORE=ON

SUBST_VARS +=		V

# don't install old header and test binaries
post-install:
	rm -r ${PREFIX}/include/2.3.6
	rm -r ${PREFIX}/bin/test*

.include <bsd.port.mk>
