COMMENT=		declaratively manage infrastructure

MODGO_MODNAME=		github.com/opentofu/opentofu
MODGO_VERSION=		v1.13.14
DISTNAME=		opentofu-${MODGO_VERSION}

CATEGORIES=		sysutils net

HOMEPAGE=		https://opentofu.org/

MAINTAINER=		Antoine Jacoutot <ajacoutot@openbsd.org>

# MPLv2
PERMIT_PACKAGE=		Yes

WANTLIB += c pthread

MODULES=		lang/go

# go-vendor/go-getter is a nested module, hence missing from the module zip;
# GETTER_V must match the version in vendor.sh
GETTER_V=		v1.8.10
DIST_TUPLE +=		github hashicorp go-getter ${GETTER_V} go-vendor/go-getter
EXTRACT_ONLY=		hashicorp-go-getter-${GETTER_V}.tar.gz
WRKDIST=		${WRKSRC}
post-patch:
	grep -q '"${GETTER_V}"' ${WRKSRC}/vendor.sh
	sed -i 's,^	,// &,' ${WRKSRC}/go-vendor/go-getter/go.mod
# modgo-gen-modules can't resolve the local go-getter replacement: hide it, it
# has no requirements of its own; make gen-modules >modules.inc
gen-modules:
	@d=$$(mktemp -d) && \
		ftp -Vo - ${SITES}${MODGO_VERSION}.mod | \
			sed '/hashicorp\/go-getter /d' >$$d/go.mod && \
		GOFLAGS=-modfile=$$d/go.mod ${MAKE} modgo-gen-modules && \
		rm -r $$d

.include "modules.inc"

.include <bsd.port.mk>
