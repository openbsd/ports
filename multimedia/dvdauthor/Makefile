COMMENT=	creates DVD file structures

DISTNAME=	dvdauthor-0.7.2
CATEGORIES=	multimedia
SITES=		${SITE_SOURCEFORGE:=dvdauthor/}
REVISION=	5

HOMEPAGE=	https://dvdauthor.sourceforge.net/

# GPLv2+
PERMIT_PACKAGE=	Yes

WANTLIB += ICE MagickCore-6.Q16 SM X11 Xext Xt bz2 c djvulibre
WANTLIB += dvdcss dvdread expat fontconfig freetype fribidi heif
WANTLIB += iconv jbig jpeg lcms2 lzma m openjp2 png pthread raw_r
WANTLIB += tiff webp webpdemux webpmux xcb xml2 z

LIB_DEPENDS=	devel/fribidi \
		devel/libdvdread \
		graphics/ImageMagick \
		textproc/libxml

MAKE_FLAGS+=	BISON="yacc"

USE_GMAKE=	Yes
CONFIGURE_STYLE= gnu
CONFIGURE_ENV=	CPPFLAGS="-I${LOCALBASE}/include" \
		LDFLAGS="-L${LOCALBASE}/lib"

WRKDIST=	${WRKDIR}/dvdauthor

post-install:
	${INSTALL_DATA_DIR} ${PREFIX}/share/doc/dvdauthor
	${INSTALL_DATA} ${WRKSRC}/README ${PREFIX}/share/doc/dvdauthor

.include <bsd.port.mk>

# XXX there is some limited functionality that requires nested routines
# the configure detection works with clang but not with our gcc
# -> activate the extra functionality on gcc (see HAVE_NESTED_ROUTINES)
.if !${PROPERTIES:Mclang}
# error: trampoline code generation is not allowed without -ftrampolines
CFLAGS += -ftrampolines
.endif
