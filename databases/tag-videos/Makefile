COMMENT = 	tagging videos with mpv

CATEGORIES = 	databases multimedia

MAINTAINER = 	Marc Espie <espie@openbsd.org>

# ISC
PERMIT_PACKAGE = Yes

DIST_TUPLE =	github marcespie tag-videos v7.1 .

RUN_DEPENDS = 	databases/p5-DBD-SQLite \
		devel/p5-Term-ReadLine-Gnu

NO_BUILD = 	Yes
NO_TEST = 	Yes

# all of this is pure perl
PKG_ARCH =	*

EXAMPLEDIR = ${PREFIX}/share/examples/tag-videos
SUBST_VARS +=	EXAMPLEDIR

post-install:
	${INSTALL_DATA_DIR} ${EXAMPLEDIR}
	${INSTALL_DATA} ${WRKDIST}/lua-scripts/* ${EXAMPLEDIR}

.include <bsd.port.mk>
