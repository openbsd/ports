COMMENT =		utility to flash EMS 64 Mbit USB Game Boy cartridge

DISTNAME =		ems-flasher-0.03
REVISION =		0

CATEGORIES =		comms

HOMEPAGE =		https://lacklustre.net/projects/ems-flasher/

MAINTAINER =		Anthony J. Bentley <bentley@openbsd.org>

# MIT
PERMIT_PACKAGE =	Yes

WANTLIB += c pthread usb-1.0

SITES =			https://lacklustre.net/projects/ems-flasher/
EXTRACT_SUFX =		.tgz

LIB_DEPENDS =		devel/libusb1

MAKE_FLAGS =		CC="${CC}" \
			CFLAGS="${CFLAGS}"

NO_TEST =		Yes

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/ems-flasher ${PREFIX}/bin
	${INSTALL_MAN} ${FILESDIR}/ems-flasher.1 ${PREFIX}/man/man1

.include <bsd.port.mk>
