ONLY_FOR_ARCHS =	${LP64_ARCHS}

COMMENT =		open source MPI-3.1 implementation

V =			5.0.11
DISTNAME =		openmpi-$V
REVISION =		1

SHARED_LIBS +=  hwloc			0.0 # 20.3
SHARED_LIBS +=  mpi			10.0 # 70.6
SHARED_LIBS +=  mpi_mpifh		4.0 # 70.0
SHARED_LIBS +=  mpi_usempi_ignore_tkr	4.0 # 70.0
SHARED_LIBS +=  mpi_usempif08		6.0 # 70.0
SHARED_LIBS +=  open-pal		10.0 # 70.3
SHARED_LIBS +=	pmix			0.0 # 15.11
SHARED_LIBS +=	prrte			0.0 # 3.14

CATEGORIES =		devel

HOMEPAGE =		https://www.open-mpi.org/

MAINTAINER = 		Martin Reindl <martin@catai.org>

# BSD
PERMIT_PACKAGE =	Yes

WANTLIB += ${MODFORTRAN_WANTLIB}
WANTLIB += c curses event_core event_pthreads execinfo m pciaccess pthread util z

SITES =	${HOMEPAGE}/software/ompi/v${V:C/^([0-9]+\.[0-9]+).*/\1/}/downloads/

COMPILER =		ports-gcc

# MODULES=fortran always uses ports-gcc (and overrides COMPILER)
# the openmpi applications and libraries will be built with ports-gcc, but
# are compatible with base-clang on archs where it is available
MODULES =		fortran
MODFORTRAN_COMPILER =	gfortran

LIB_DEPENDS +=		devel/libevent2

CONFIGURE_ARGS +=	--enable-mca-no-build=op-avx \
			--enable-mpi-fortran=usempif08 \
			--with-hwloc=internal \
			--with-libevent \
			--with-pmix=internal \
			--with-prrte=internal

# dlopen() is in libc; avoid OAC_CHECK_PACKAGE falling back to -ldl
CONFIGURE_ENV +=	CPPFLAGS="-I${WRKDIR}/evcompat -I${LOCALBASE}/include" \
			LDFLAGS="-L${LOCALBASE}/lib" \
			enable_cairo=no \
			enable_cpuid=no \
			enable_gl=no \
			enable_libudev=no \
			enable_libxml2=no \
			oac_cv_check_package_dlopen_pkg_config_cppflags= \
			oac_cv_check_package_dlopen_pkg_config_exists=yes \
			oac_cv_check_package_dlopen_pkg_config_ldflags= \
			oac_cv_check_package_dlopen_pkg_config_libs= \
			oac_cv_check_package_dlopen_pkg_config_static_ldflags= \
			oac_cv_check_package_dlopen_pkg_config_static_libs=

MAKE_FLAGS =		V=1
FAKE_FLAGS =		sysconfdir=${PREFIX}/share/examples/openmpi/
CONFIGURE_STYLE =	gnu
SEPARATE_BUILD = 	Yes

pre-configure:
	${INSTALL_DATA_DIR} ${WRKDIR}/evcompat
	${INSTALL_DATA} ${FILESDIR}/event.h ${WRKDIR}/evcompat/

.include <bsd.port.mk>
