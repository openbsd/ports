COMMENT=	small tools to operate on patch files

V=		0.4.5
REVISION=	0
DISTNAME=	patchutils-$V
EXTRACT_SUFX=	.tar.xz

CATEGORIES=	textproc devel

# was https://cyberelk.net/tim/software/patchutils/, site gone?
HOMEPAGE=	https://github.com/twaugh/patchutils/

MAINTAINER=	Stuart Henderson <stu.ports@spacehopper.org>

# GPLv2+
PERMIT_PACKAGE=	Yes

WANTLIB += c

SITES=		https://github.com/twaugh/patchutils/releases/download/$V/

MODULES=	lang/python
MODPY_BUILDDEP=	No
MODPY_ADJ_FILES= patchview/patchview-wrapper

BUILD_DEPENDS=	${RUN_DEPENDS} \
		textproc/xmlto
RUN_DEPENDS=	devel/gpatch
TEST_DEPENDS=	shells/bash
TEST_FLAGS=	PATCH=${LOCALBASE}/bin/gpatch

# only needed for tests
USE_GMAKE=	Yes

CONFIGURE_STYLE= gnu
CONFIGURE_ARGS+= --with-patch=${LOCALBASE}/bin/gpatch

pre-test:
	chmod +x ${WRKSRC}/scripts/*diff
	@sed -i "s|/bin/echo -ne '\\\t'|printf '\\\t'|" \
	    ${WRKSRC}/tests/flip*/run-test
	@sed -Ei 's,!/bin/(ba)?sh,!${LOCALBASE}/bin/bash,g' \
	    ${WRKSRC}/tests/*/run-test

.include <bsd.port.mk>
