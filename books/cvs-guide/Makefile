COMMENT=	the definitive guide to CVS

V=		1.21
DISTFILES=	cvsbook-${V}{cvsbook-${V}-1}-all.tar.gz
PKGNAME=	cvs-guide-${V}pl1
CATEGORIES=	books
SITES=		http://cvsbook.red-bean.com/

HOMEPAGE=	http://cvsbook.red-bean.com/

# GPLv2
PERMIT_PACKAGE=	Yes

WRKDIST=	${WRKDIR}/cvsbook-${V}

NO_BUILD=	Yes
NO_TEST=	Yes
PKG_ARCH=	*

INSTALL_LOC=	${PREFIX}/share/doc/cvs-guide
HTML_DOCS=	amazon-boycott.html cvsbook.html anoncvs.html \
		index.html errata.html
PRINT_DOCS=	cvsbook.ps cvsbook.pdf OSDevWithCVS_3E.pdf

do-install:
	${INSTALL_DATA_DIR} ${INSTALL_LOC}
	${INSTALL_DATA_DIR} ${INSTALL_LOC}/html
	${INSTALL_DATA_DIR} ${INSTALL_LOC}/print
.for i in ${HTML_DOCS}
	${INSTALL_DATA} ${WRKSRC}/${i} ${INSTALL_LOC}/html
.endfor
.for i in ${PRINT_DOCS}
	${INSTALL_DATA} ${WRKSRC}/${i} ${INSTALL_LOC}/print
.endfor

.include <bsd.port.mk>
