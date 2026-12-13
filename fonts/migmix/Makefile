COMMENT =	mixture of M+ and IPA Gothic fonts, focused on kanji

V =		20200307
PKGNAME =	migmix-$V
REVISION =	0
MODFONT_FAMILY =	migmix

CATEGORIES =	fonts

HOMEPAGE =	https://mix-mplus-ipa.osdn.jp/

MAINTAINER =	Anthony J. Bentley <bentley@openbsd.org>

# IPA Font License Agreement v1.0
PERMIT_PACKAGE =	Yes

SITES =		${SITE_OSDN_JP:=mix-mplus-ipa/72510/}

DISTFILES =	migmix-1m-$V.zip \
		migmix-1p-$V.zip \
		migmix-2m-$V.zip \
		migmix-2p-$V.zip

MODULES =	font

MODFONT_FONTFILES =	*/*.ttf

NO_BUILD =	Yes
NO_TEST =	Yes

.include <bsd.port.mk>
