COMMENT =		serial and network communications package

V =			11.1.524
GH_ACCOUNT =		OpenKermit
GH_PROJECT =		ckermit
GH_TAGNAME =		v$V
PKGNAME =		kermit-$V
CATEGORIES =		comms

# https://github.com/OpenKermit/ckermit/blob/main/doc/changelog.md
HOMEPAGE =		https://www.openkermit.org/

# THE C-KERMIT 9.0 LICENSE (Revised 3-Clause BSD License)
PERMIT_PACKAGE =	Yes

WANTLIB =		c curses m util

MAKE_FILE =		makefile
ALL_TARGET =		openbsd
MAKE_FLAGS =		COPTFLAGS="${CFLAGS}"

DOCDIR =		${PREFIX}/share/doc/kermit
EXAMPLEDIR =		${PREFIX}/share/examples/kermit

TEST_DEPENDS =		devel/py-test \
			devel/py-test-timeout \
			net/py-ftpdlib

do-install:
	${INSTALL_PROGRAM} ${WRKBUILD}/wermit ${PREFIX}/bin/kermit
	${INSTALL_MAN} ${WRKSRC}/ckuker.nr ${PREFIX}/man/man1/kermit.1
	${INSTALL_DATA_DIR} ${DOCDIR}
	${INSTALL_DATA} ${WRKSRC}/COPYING.TXT ${WRKSRC}/doc/*.* ${DOCDIR}/
	${INSTALL_DATA_DIR} ${EXAMPLEDIR}
	${INSTALL_DATA} ${WRKSRC}/ckermit.ini ${EXAMPLEDIR}/dot.kermrc

do-test:
	cd ${WRKSRC}; pytest

.include <bsd.port.mk>
