ONLY_FOR_ARCHS =	amd64 aarch64

# aws-lc-sys has constants in .text
# https://github.com/awslabs/s2n-bignum/pull/242
.if ${MACHINE_ARCH} == "amd64"
USE_NOEXECONLY =	Yes
.endif

COMMENT =		OpenAI terminal-based coding agent

DPB_PROPERTIES =	parallel

USE_WXNEEDED =		Yes

V =			0.177.3
GH_ACCOUNT =		openai
GH_PROJECT =		codex
GH_TAGNAME =		rust-v${V}
PKGNAME =		codex-${V}

# only build the Rust workspace (the repo also contains JS tooling).
WRKSRC =		${WRKDIST}/codex-rs

DIST_TUPLE += github openai-oss-forks crossterm dba8a0c326f197ff20ad2653cbecd736eb8374d0 ./crossterm
DIST_TUPLE += github transact-rs sqlx 10462fa4414c6c7f1ed1d39bb31678e3b726878c ./sqlx
DIST_TUPLE += github openai-oss-forks tokio-tungstenite 7a920470d62138955446b64220c7609e46ad770e ./tokio-tungstenite
DIST_TUPLE += github openai-oss-forks tungstenite-rs e19950ef7828cb311e6d51a6bedcebf0192e055c ./tungstenite
DIST_TUPLE += github helix-editor nucleo 4253de9faabb4e5c6d81d946a5e35a90f87347ee ./nucleo
DIST_TUPLE += github modelcontextprotocol rust-sdk b11a40d889e022087d7f2b8cd23aa28e19ceaf5b ./rmcp
DIST_TUPLE += github dzbarsky rules_rust b56cbaa8465e74127f1ea216f813cd377295ad81 ./runfiles
DIST_TUPLE += github microsoft mxc c66201839d63cae2239db5e92f1f1d6076cf5181 ./mxc
DIST_TUPLE += github hyperium h3 e07e69412876f7e26f026bd75a48b2704d8c8283 ./h3

MAINTAINER =		Kirill A. Korinsky <kirill@korins.ky>

CATEGORIES =		devel

HOMEPAGE =		https://github.com/openai/codex

# Apache 2.0
PERMIT_PACKAGE =	Yes

WANTLIB += ${MODCARGO_WANTLIB} bz2 crypto dbus-1 execinfo m onig
WANTLIB += ssl util

BUILD_DEPENDS =		devel/cmake/core \
			devel/git \
			devel/gn \
			devel/ninja \
			devel/protobuf \
			databases/sqlite3

LIB_DEPENDS =		textproc/oniguruma \
			x11/dbus

RUN_DEPENDS =		lang/python/3 \
			shells/bash \
			textproc/ripgrep

MODULES =		devel/cargo

CONFIGURE_STYLE = 	cargo

COMPILER =		base-clang

# libclang.so
MODULES +=		lang/clang
MODCARGO_ENV +=		CLANG_BASE_PATH=/usr \
			LIBCLANG_PATH=${LOCALBASE}/llvm${MODCLANG_VERSION}/lib \
			LD_LIBRARY_PATH=${LOCALBASE}/llvm${MODCLANG_VERSION}/lib

MODCARGO_CRATES_KEEP +=	libsqlite3-sys
MODCARGO_CRATES_KEEP +=	zstd-sys

MODCARGO_ENV +=		V8_FROM_SOURCE=1 \
			GN=${LOCALBASE}/bin/gn \
			NINJA=${LOCALBASE}/bin/ninja \
			GN_ARGS="clang_use_chrome_plugins=false \
			extra_cppflags=\"-idirafter ${LOCALBASE}/include -idirafter ${X11BASE}/include\" \
			extra_ldflags=\"-L${LOCALBASE}/lib -L${X11BASE}/lib\" \
			fatal_linker_warnings=false \
			is_clang=true \
			use_custom_libcxx=true \
			use_custom_libunwind=true \
			use_libcxx_modules=false \
			use_sysroot=false \
			use_glib=false \
			v8_enable_cet_ibt=true"

# Makes the build look more alive while compiling v8
MODCARGO_BUILD_ARGS +=	-vv

MODCARGO_INSTALL_TARGET_PATHS = cli code-mode-host

MODCARGO_BUILD_ARGS +=	-p codex-cli \
			-p codex-code-mode-host \
			--bin codex \
			--bin codex-code-mode-host

MAKE_ENV =		${MODCARGO_ENV}

# test suite expects network access and a configured OpenAI account
NO_TEST =		Yes

DENO_CORE_ICUDATA_V =	0.78.0
V8_CARGO_V =		152.2.0

V8_DISTDIR =		${MODCARGO_VENDOR_DIR}/v8-${V8_CARGO_V}

post-patch:
	mkdir ${V8_DISTDIR}/third_party/icu/common
	cp ${MODCARGO_VENDOR_DIR}/deno_core_icudata-${DENO_CORE_ICUDATA_V}/src/icudtl.dat \
	    ${V8_DISTDIR}/third_party/icu/common/

post-build:
.for s in bash fish zsh
	cd ${WRKBUILD}/target/release && \
		./codex completion $s > codex.$s
.endfor

post-install:
	mv ${PREFIX}/bin/logs_client ${PREFIX}/bin/codex-logs-client
	${INSTALL_DATA_DIR} ${PREFIX}/share/bash-completion/completions \
		${PREFIX}/share/fish/vendor_completions.d \
		${PREFIX}/share/zsh/site-functions
	${INSTALL_DATA} ${WRKBUILD}/target/release/codex.bash \
		${PREFIX}/share/bash-completion/completions/codex
	${INSTALL_DATA} ${WRKBUILD}/target/release/codex.fish \
		${PREFIX}/share/fish/vendor_completions.d/
	${INSTALL_DATA} ${WRKBUILD}/target/release/codex.zsh \
		${PREFIX}/share/zsh/site-functions/_codex
	${INSTALL_DATA_DIR} ${PREFIX}/share/doc/codex
	cp -r ${WRKDIST}/docs/* ${PREFIX}/share/doc/codex/

.include "crates.inc"

.include <bsd.port.mk>
