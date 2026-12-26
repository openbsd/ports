COMMENT=	persistent key-value database

DISTNAME=	redis-8.12.2

FIX_EXTRACT_PERMISSIONS= Yes

WANTLIB +=	c crypto ssl m pthread

# C11
COMPILER=	base-clang ports-gcc
COMPILER_LANGS=	c

MAKE_FLAGS=	BUILD_TLS=yes \
		CC="${CC}" \
		DEBUG="${DEBUG}" \
		DEBUG_FLAGS="${DEBUG}" \
		USE_JEMALLOC=no \
		OPT="" \
		OPTIMIZATION="" \
		V=1

MAKE_FLAGS +=	CCCOLOR= LINKCOLOR= SRCCOLOR= \
		BINCOLOR= MAKECOLOR= ENDCOLOR=

FAKE_FLAGS=	PREFIX=${TRUEPREFIX}

# otherwise it tries to build/install modules with extra deps, and fails
ALL_TARGET=	build redis
FAKE_TARGET=	deploy redis

post-install:
	${INSTALL_DATA_DIR} ${PREFIX}/share/examples/redis
	awk '/>>> BEGIN section: Modules/{exit} 1' ${WRKSRC}/redis.conf \
		> ${WRKSRC}/redis.conf.strip
	${SUBST_DATA} ${WRKSRC}/redis.conf.strip \
			${PREFIX}/share/examples/redis/redis.conf
	${SUBST_DATA} ${WRKSRC}/sentinel.conf \
			${PREFIX}/share/examples/redis/sentinel.conf

.include <bsd.port.mk>
