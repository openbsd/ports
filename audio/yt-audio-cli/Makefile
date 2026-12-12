COMMENT=	download youtube audio

MODPY_DISTV=	1.0.1
REVISION=	0
DISTNAME=	yt_audio_cli-${MODPY_DISTV}
PKGNAME=	yt-audio-cli-${MODPY_DISTV}
CATEGORIES=	audio

HOMEPAGE=	https://github.com/pyyupsk/yt-audio-cli

# own code MIT, LGPL component
PERMIT_PACKAGE=	Yes

WANTLIB += ${MODCARGO_WANTLIB} m

# not really Python any more, but uses maturin and build/dist infra
MODULES=	lang/python
MODPY_PYBUILD=	maturin
MODPY_PI=	Yes

# not in sdist
NO_TEST=	Yes

post-install:
	${INSTALL_DATA_DIR} ${PREFIX}/share/doc/yt-audio-cli
	${INSTALL_DATA} ${WRKSRC}/README.md ${PREFIX}/share/doc/yt-audio-cli/

.include "crates.inc"
.include <bsd.port.mk>
