COMMENT =	decoder for JBIG2 monochrome hi-res image compression format

V =		0.20
DISTNAME =	jbig2dec-$V
CATEGORIES =	graphics
SITES =		https://github.com/ArtifexSoftware/jbig2dec/releases/download/$V/
SITES.t =	https://jbig2dec.com/tests/

DISTFILES.t =	jb2streams.zip

SHARED_LIBS +=	jbig2dec	1.0	# 0.0

HOMEPAGE =	https://jbig2dec.com/

# AGPL
PERMIT_PACKAGE =	Yes

WANTLIB +=		c m png z

LIB_DEPENDS =		graphics/png

SEPARATE_BUILD =	Yes
CONFIGURE_STYLE =	gnu
CONFIGURE_ENV =		CPPFLAGS="-I${LOCALBASE}/include" \
			LDFLAGS="-L${LOCALBASE}/lib"

TEST_DEPENDS =		${BUILD_DEPENDS} \
			lang/python/3

pre-test:
	${INSTALL_DATA_DIR} ${WRKBUILD}/ubc/
	mv ${WRKDIR}/*bmp ${WRKDIR}/*jb2 ${WRKBUILD}/ubc/

.include <bsd.port.mk>
