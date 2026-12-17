UNLINKED=      wip, openssl extension broken with libressl

PHP_VERSION=	8.6.1
AUTOCONF_VERSION= 2.72

# override PORTROACH from ../Makefile.inc; no marker wanted for the highest
# branch, to allow finding new branches
PORTROACH=
PHP_PKGSPEC=	>=8.6,<8.7

CONFIGURE_ARGS= --without-openssl \
		--enable-pic \
		--with-external-uriparser \
		--enable-zts
LIB_DEPENDS=	devel/capstone/main \
		www/uriparser>=1.0.3
WANTLIB=	capstone uriparser

WANTLIB-pdo_odbc= iodbcinst

.include <bsd.port.mk>
