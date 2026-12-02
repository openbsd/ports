GH_ACCOUNT=		google
GH_PROJECT=		leveldb
GH_TAGNAME=		1.23
REVISION=		1

COMMENT=		fast key-value storage library
CATEGORIES=		databases devel

SHARED_LIBS=		leveldb	3.0 # 0.0

# BSD3
PERMIT_PACKAGE=		Yes

WANTLIB=		${COMPILER_LIBCXX} crc32c m pthread snappy

# C++17
COMPILER=		base-clang ports-gcc

MODULES=		devel/cmake

CONFIGURE_ARGS=		-DBUILD_SHARED_LIBS=on \
			-DLEVELDB_INSTALL=on \
			-DLEVELDB_BUILD_TESTS=off \
			-DLEVELDB_BUILD_BENCHMARKS=off
CXXFLAGS +=		-I${LOCALBASE}/include
MODCMAKE_LDFLAGS=	-L${LOCALBASE}/lib

LIB_DEPENDS=		archivers/snappy \
			devel/crc32c

# Tests are broken right now due to googletest weirdness.
NO_TEST=		Yes

post-install:
	${INSTALL_DATA_DIR} ${PREFIX}/share/doc/leveldb/
	${INSTALL_DATA} ${WRKSRC}/{LICENSE,doc/*.md} \
		${PREFIX}/share/doc/leveldb/

.include <bsd.port.mk>
