COMMENT=	translate PostScript/PDF graphics to other vector formats

GH_ACCOUNT=	woglu
GH_PROJECT=	pstoedit
GH_TAGNAME=	v4.3
SHARED_LIBS=	pstoedit 4.1
CATEGORIES=	graphics

HOMEPAGE=	https://www.pstoedit.com/

MAINTAINER=	Steven Mestdagh <steven@openbsd.org>

# GPLv2+
PERMIT_PACKAGE=	Yes

WANTLIB += Lerc expat fontconfig freetype iconv jpeg lzma png
WANTLIB += sharpyuv tiff webp z zstd

RUN_DEPENDS=	print/ghostscript/gnu
BUILD_DEPENDS=	${RUN_DEPENDS} \
		devel/autoconf-archive \
		print/texlive/base,-main

USE_GMAKE=	Yes
CONFIGURE_STYLE=autoreconf
AUTOCONF_VERSION=2.73
AUTOMAKE_VERSION=1.18
CONFIGURE_ARGS=	--without-libplot	\
		--without-emf		\
		--without-swf		\
		--without-magick	\
		--without-pptx		\
		--without-gui

WANTLIB=	c ${COMPILER_LIBCXX} m

# c++14
COMPILER =	base-clang ports-gcc

CONFIGURE_ENV=	CXXFLAGS="-I/usr/local/include" \
		LDFLAGS="-L/usr/local/lib"

post-install:
	${INSTALL_MAN} ${WRKSRC}/doc/pstoedit.1 ${PREFIX}/man/man1

.include <bsd.port.mk>
