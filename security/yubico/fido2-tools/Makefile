COMMENT=	tools for use with FIDO2 authenticators

YK_PROJECT=	libfido2
V=		1.17.0
DISTNAME=	libfido2-$V
PKGNAME=	fido2-tools-$V

MAINTAINER=	Stuart Henderson <stu.ports@spacehopper.org>

CATEGORIES=	sysutils

WANTLIB=	c cbor crypto fido2 z

MODULES=	devel/cmake

CONFIGURE_ARGS=	-DBUILD_SHARED_LIBS=OFF \
		-DBUILD_STATIC_LIBS=OFF \
		-DBUILD_MANPAGES=OFF \
		-DUSE_SYSTEM_FIDO2=ON

post-install:
	${INSTALL_MAN} ${WRKSRC}/man/*.1 ${PREFIX}/man/man1

.include <bsd.port.mk>
