COMMENT=	PHP interface to redis

DISTNAME=	redis-6.4.0

CATEGORIES=	databases

# PHP
PERMIT_PACKAGE=	Yes

# needs __BYTE_ORDER__
COMPILER=	base-clang ports-gcc
COMPILER_LANGS=	c

WANTLIB=	c

MODULES=	lang/php/pecl

CONFIGURE_STYLE= gnu
CONFIGURE_ARGS=	--enable-redis

TEST_DEPENDS=	lang/php/${MODPHP_VERSION},-cgi \
		lang/php/${MODPHP_VERSION},-dbg

.include <bsd.port.mk>
