COMMENT=	ncurses Telegram client

MODPY_DISTV=	0.29.0
DISTNAME=	tg-${MODPY_DISTV}

CATEGORIES=	net

HOMEPAGE=	https://github.com/paul-nameless/tg

# Public Domain; see "UNLICENSE" file in git repo
PERMIT_PACKAGE=	Yes

MODULES=	lang/python
MODPY_PYBUILD=	uv_build
MODPY_PI=	Yes

NO_TEST=	Yes

RUN_DEPENDS=	net/py-telegram=2.0.0 \
		mail/py-standard-mailcap \
		graphics/py-qrcode

.include <bsd.port.mk>
