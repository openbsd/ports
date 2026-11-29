# ring-v0.17 does not support this arch
NOT_FOR_ARCHS =		sparc64

COMMENT =		Sequoia-PGP command line tool

VERSION =		1.5.1
SITES =			https://gitlab.com/sequoia-pgp/sequoia-sq/-/archive/sequoia-sq/v${VERSION}/
DISTNAME =		sequoia-sq-sequoia-sq-v${VERSION}
PKGNAME =		sequoia-sq-${VERSION}

HOMEPAGE =		https://sequoia-pgp.org/

MAINTAINER =		Volker Schlecht <volker@openbsd.org>

CATEGORIES =		security

# LGPL 2.0 or later
PERMIT_PACKAGE =	Yes

WANTLIB += ${MODCARGO_WANTLIB} gmp m sqlite3
WANTLIB += lib/nettle3/hogweed lib/nettle3/nettle

MODULES =		devel/cargo \
			lang/clang

CONFIGURE_STYLE =	cargo

BUILD_DEPENDS =		devel/capnproto

LIB_DEPENDS =		\
			databases/sqlite3 \
			devel/gmp \
			security/libnettle

MAKE_ENV =		LIBCLANG_PATH=${LOCALBASE}/llvm${MODCLANG_VERSION}/lib \
			ASSET_OUT_DIR=${WRKSRC}/assets

MODCARGO_INSTALL_TARGET_PATHS +=	./tool
MODCARGO_RUSTFLAGS +=	-C link-arg="-Wl,-rpath,${LOCALBASE}/lib/nettle3"
MODCARGO_RUSTFLAGS +=	-L native=${LOCALBASE}/lib/nettle3
MAKE_ENV +=		PKG_CONFIG_PATH=${LOCALBASE}/lib/nettle3/pkgconfig

.include "crates.inc"

post-install:
	cd ${PREFIX}/share; ${INSTALL_DATA_DIR} \
		bash-completion/completions \
		elvish/lib \
		fish/vendor_completions.d
	${INSTALL_DATA} ${WRKSRC}/assets/shell-completions/sq.fish \
		${PREFIX}/share/fish/vendor_completions.d/
	${INSTALL_DATA} ${WRKSRC}/assets/shell-completions/sq.bash \
		${PREFIX}/share/bash-completion/completions/
	${INSTALL_DATA} ${WRKSRC}/assets/shell-completions/sq.elv \
		${PREFIX}/share/elvish/lib/
	${INSTALL_MAN} ${WRKSRC}/assets/man-pages/sq-* ${PREFIX}/man/man1/

.include <bsd.port.mk>
