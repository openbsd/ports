# ring-v0.17 does not support this arch
NOT_FOR_ARCHS =		sparc64

BROKEN-i386 =		raw-cpuid-10.2.0/src/lib.rs:80:37 "could not find `arch` in `self`"

# The mysqlclient-sys crate bundles bindings for arm64 and x86 only
# See below the restriction for the mysql FLAVOR

COMMENT =		unofficial bitwarden compatible server

DIST_TUPLE =		github dani-garcia vaultwarden 1.38.0 . \
			github microsoft mimalloc 1c842769cd1ef35f044f659804806505b58f0b48 mimalloc \
			github ramosbugs openidconnect-rs 9edc936b331641cf3e4841bd192c9268ad70e004 openidconnect-rs

CATEGORIES =		security

MAINTAINER =		Aisha Tammy <aisha@openbsd.org>, \
			Bjorn Ketelaars <bket@openbsd.org>

# AGPLv3 only
PERMIT_PACKAGE =	Yes

WANTLIB =		${MODCARGO_WANTLIB} m sqlite3 zstd

MODULES =		devel/cargo
MODCARGO_FEATURES =	s3 sqlite_system

LIB_DEPENDS =		archivers/zstd \
			databases/sqlite3
RUN_DEPENDS =		www/vaultwarden-web

SEPARATE_BUILD =	Yes

CONFIGURE_STYLE =	cargo

FLAVORS =		mysql postgresql
FLAVOR ?=

.if ${FLAVOR:Mmysql}
MODCARGO_FEATURES +=	mysql
WANTLIB +=		mariadb
LIB_DEPENDS +=		databases/mariadb
ONLY_FOR_ARCHS =	amd64 aarch64 i386
.endif
.if ${FLAVOR:Mpostgresql}
MODCARGO_FEATURES +=	postgresql
WANTLIB +=		pq
LIB_DEPENDS +=		databases/postgresql
.endif

do-install:
	${INSTALL_DATA_DIR} ${PREFIX}/share/doc/vaultwarden
	${INSTALL_DATA} ${WRKSRC}/.env.template ${PREFIX}/share/doc/vaultwarden
	${INSTALL_PROGRAM} ${MODCARGO_TARGET_DIR}/release/vaultwarden ${PREFIX}/bin/

.include "crates.inc"

.include <bsd.port.mk>
