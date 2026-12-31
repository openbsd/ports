COMMENT=	modern module builder

DISTNAME=	Dist-Build-0.028
CPAN_AUTHOR=	LEONT

CATEGORIES=	devel

# Perl
PERMIT_PACKAGE=	Yes

MODULES=	cpan
PKG_ARCH=	*

# good enough for now, handle distbuild in perl.port.mk after import
CONFIGURE_STYLE= modbuild none

RUN_DEPENDS=	devel/p5-ExtUtils-Builder-Compiler \
		devel/p5-ExtUtils-InstallPaths
BUILD_DEPENDS=	${RUN_DEPENDS}

.include <bsd.port.mk>
