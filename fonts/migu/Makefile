COMMENT =	mixture of M+ and IPA Gothic fonts, focused on kanji

V =		20200307
PKGNAME =	migu-$V
REVISION =	0
MODFONT_FAMILY =	migu

CATEGORIES =	fonts

HOMEPAGE =	https://mix-mplus-ipa.osdn.jp/

MAINTAINER =	Anthony J. Bentley <bentley@openbsd.org>

# IPA Font License Agreement v1.0
PERMIT_PACKAGE =	Yes

SITES =		${SITE_OSDN_JP:=mix-mplus-ipa/72511/}

DISTFILES =	migu-1c-$V.zip \
		migu-1m-$V.zip \
		migu-1p-$V.zip \
		migu-2m-$V.zip

MODULES =	font

NO_BUILD =	Yes
NO_TEST =	Yes

MODFONT_FONTFILES =	*/*.ttf

.include <bsd.port.mk>
