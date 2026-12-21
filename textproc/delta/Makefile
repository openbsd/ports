COMMENT =	interface for git, diff, blame, grep, and local code review

GH_ACCOUNT =		dandavison
GH_PROJECT =		delta
GH_TAGNAME =		0.25.0

CATEGORIES =		textproc

MAINTAINER =		Laurent Cheylus <foxy@free.fr>

HOMEPAGE =		https://dandavison.github.io/delta/

# MIT
PERMIT_PACKAGE =	Yes

COMPILER =		base-clang ports-gcc
WANTLIB +=		${MODCARGO_WANTLIB} m git2 onig sqlite3

MODULES =		devel/cargo

LIB_DEPENDS +=		devel/libgit2/libgit2 \
			textproc/oniguruma \
			databases/sqlite3

CONFIGURE_STYLE =	cargo
SEPARATE_BUILD =	Yes

post-install:
	${INSTALL_DATA_DIR} ${PREFIX}/share/fish/vendor_completions.d/
	${INSTALL_DATA} ${WRKSRC}/etc/completion/completion.fish \
		${PREFIX}/share/fish/vendor_completions.d/delta.fish
	${INSTALL_DATA_DIR} ${PREFIX}/share/zsh/site-functions/
	${INSTALL_DATA} ${WRKSRC}/etc/completion/completion.zsh \
		${PREFIX}/share/zsh/site-functions/_delta
	${INSTALL_DATA_DIR} ${PREFIX}/share/bash-completion/completions/
	${INSTALL_DATA} ${WRKSRC}/etc/completion/completion.bash \
		${PREFIX}/share/bash-completion/completions/delta

.include "crates.inc"

.include <bsd.port.mk>
