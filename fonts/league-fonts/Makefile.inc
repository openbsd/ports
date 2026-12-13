PKGNAME ?=	${LEAGUE_FONT}-$V

CATEGORIES ?=	fonts

HOMEPAGE ?=	https://www.theleagueofmoveabletype.com/${LEAGUE_FONT}

MAINTAINER ?=	Anthony J. Bentley <bentley@openbsd.org>

# SIL OFL 1.1
PERMIT_PACKAGE ?=	Yes

SITES ?= https://github.com/theleagueof/${LEAGUE_FONT}/releases/download/$V/

EXTRACT_SUFX ?=	.tar.xz

NO_BUILD ?=	Yes
NO_TEST ?=	Yes

PKG_ARCH ?=	*

FONTDIR ?=	${PREFIX}/share/fonts/league-fonts
