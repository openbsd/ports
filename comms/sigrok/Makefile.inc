CATEGORIES +=		comms/sigrok

MAINTAINER ?=		Anthony J. Bentley <bentley@openbsd.org>
HOMEPAGE ?=		https://sigrok.org/
SITES ?=		https://sigrok.org/download/source/${SIGROK_PROJECT}/
DISTNAME ?=		${SIGROK_PROJECT}-${SIGROK_VERSION}

# GPLv3+
PERMIT_PACKAGE =	Yes

CONFIGURE_STYLE ?=	gnu
