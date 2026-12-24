COMMENT =	scan logs and take action, alternative to fail2ban

V =		v2.7.1
REVISION =	0
DISTNAME =	reaction-${V}
PKGNAME =	${DISTNAME:S/-v/-/}

DIST_TUPLE =	github deltarocks jrsonnet b9d891c46e9e7d87e9aeb0765b44c416bae7645b jrsonnet \
		github ppom0 ipset 02e0bc80dfbef274c23d4b614bd2ba17e62e9454 ipset

CATEGORIES =	sysutils security
HOMEPAGE =	https://reaction.ppom.me/

MAINTAINER =	Lydia Sobot <chilledfrogs@disroot.org>

# AGPL-3.0
PERMIT_PACKAGE =	yes

WANTLIB += ${MODCARGO_WANTLIB} m zstd

SITES =	https://framagit.org/ppom/reaction/-/archive/${V}/

MODULES =		devel/cargo
MODCARGO_BUILD_ARGS +=	--package reaction \
			--package reaction-plugin-httpban \
			--package reaction-plugin-virtual
MODCARGO_TEST_ARGS +=	--package reaction \
			--package reaction-plugin-httpban \
			--package reaction-plugin-virtual
MODCARGO_RUSTFLAGS +=	-L${PREFIX}/lib

LIB_DEPENDS =		archivers/zstd
BUILD_DEPENDS =		devel/cmake/core

CONFIGURE_STYLE =	cargo

WRKDIST =	${WRKDIR}/${DISTNAME}

do-install:
	${INSTALL_PROGRAM} ${MODCARGO_TARGET_DIR}/release/reaction ${PREFIX}/bin/
	${INSTALL_PROGRAM} ${MODCARGO_TARGET_DIR}/release/reaction-plugin-httpban \
		${PREFIX}/bin/
	${INSTALL_PROGRAM} ${MODCARGO_TARGET_DIR}/release/reaction-plugin-virtual \
		${PREFIX}/bin/
	${INSTALL_DATA_DIR} ${PREFIX}/share/examples/reaction
	${INSTALL_DATA} ${WRKSRC}/config/example.* ${PREFIX}/share/examples/reaction/
	${INSTALL_DATA} ${WRKSRC}/config/README.md ${PREFIX}/share/examples/reaction/
	${INSTALL_DATA} ${FILESDIR}/authlog.jsonnet ${PREFIX}/share/examples/reaction/
	${INSTALL_MAN} ${MODCARGO_TARGET_DIR}/release/build/reaction*.1 ${PREFIX}/man/man1/
	${INSTALL_DATA_DIR} \
		${PREFIX}/share/bash-completion/completions \
		${PREFIX}/share/fish/vendor_completions.d \
		${PREFIX}/share/zsh/site-functions
	${INSTALL_DATA} ${MODCARGO_TARGET_DIR}/release/build/reaction.bash \
		${PREFIX}/share/bash-completion/completions/reaction
	${INSTALL_DATA} ${MODCARGO_TARGET_DIR}/release/build/reaction.fish \
		${PREFIX}/share/fish/vendor_completions.d/reaction.fish
	${INSTALL_DATA} ${MODCARGO_TARGET_DIR}/release/build/_reaction \
		${PREFIX}/share/zsh/site-functions/_reaction

.include "crates.inc"

.include <bsd.port.mk>
