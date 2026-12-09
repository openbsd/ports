COMMENT =	command line queue utility

GH_ACCOUNT =	leahneukirchen
GH_PROJECT =	nq
GH_TAGNAME =	v0.5
REVISION =	0

CATEGORIES =	sysutils

MAINTAINER =	Omar Polo <op@openbsd.org>

# Public domain
PERMIT_PACKAGE = Yes

WANTLIB = c

MAKE_FLAGS =	CC=${CC} \
		CFLAGS="${CFLAGS}"
FAKE_FLAGS =	MANDIR=${PREFIX}/man

TEST_TARGET =	check

.include <bsd.port.mk>
