COMMENT=	share your terminal over the web

#GH_ACCOUNT=	tsl0922
# fork:
GH_ACCOUNT=	0wwafa
GH_PROJECT=	ttyd
GH_TAGNAME=	1.7.9

CATEGORIES=	www

# MIT
PERMIT_PACKAGE=	Yes

COMPILER=	base-clang ports-gcc
COMPILER_LANGS=	c

WANTLIB += c crypto execinfo json-c m ssl util uv websockets z

MODULES=	devel/cmake
MODCMAKE_POLICY_VERSION_OVERRIDE= Yes

# for xxd
BUILD_DEPENDS =	vim-*|vim-classic-*:editors/vim
LIB_DEPENDS=	www/libwebsockets \
		devel/json-c

.include <bsd.port.mk>
