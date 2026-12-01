COMMENT =	web frontend for git repositories

DISTNAME =	cgit-1.3.1
EXTRACT_SUFX =	.tar.xz
CATEGORIES =	www devel

# see GIT_VER in upstream Makefile
GIT_VER =	2.54.0
DISTFILES.git =	git-${GIT_VER}.tar.gz

SITES =		https://git.zx2c4.com/cgit/snapshot/
SITES.git =	https://www.kernel.org/pub/software/scm/git/
HOMEPAGE =	https://git.zx2c4.com/cgit/about/

# GPLv2
PERMIT_PACKAGE =Yes

USE_GMAKE =	yes

BUILD_DEPENDS =	textproc/asciidoc
LIB_DEPENDS =	converters/libiconv

MODULES =	lang/tcl
TEST_DEPENDS =	${MODTCL_RUN_DEPENDS}
MODTCL_VERSION = 9

PREFIX =	${VARBASE}/www
MAKE_FLAGS +=	V=1 NO_GETTEXT=1 NO_LUA=1 LDFLAGS+='${STATIC} -L${LOCALBASE}/lib'

ALL_TARGET =	all doc-man

post-extract:
	@if ! grep -q "^GIT_VER *= *${GIT_VER}" ${WRKSRC}/Makefile; then grep -H ^GIT_VER ${WRKSRC}/Makefile; echo "GIT_VER (${GIT_VER}) in port does not match upstream"; exit 1; fi
	rmdir ${WRKSRC}/git
	mv ${WRKDIR}/git-* ${WRKSRC}/git

post-install:
	mv ${PREFIX}/htdocs ${PREFIX}/cgit
	${INSTALL_MAN} ${WRKBUILD}/cgitrc.5 ${WRKINST}${LOCALBASE}/man/man5

pre-test:
	ln -s ${MODTCL_BIN} ${WRKDIR}/bin/tclsh

.include <bsd.port.mk>
