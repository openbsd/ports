COMMENT=	powerful curses interface python file manager

MODPY_DISTV=	3.1
DISTNAME=	lfm-${MODPY_DISTV}
REVISION=	8

CATEGORIES=	misc

HOMEPAGE=	https://inigo.katxi.org/devel/lfm/

# GPLv3+
PERMIT_PACKAGE=	Yes

MODULES=	lang/python
MODPY_PYBUILD=	setuptools
MODPY_PI=	Yes

NO_TEST=	Yes

# fix hardcoded paths
pre-build:
	sed -i 's,/usr,${LOCALBASE},g' ${WRKSRC}/lfm.1
	${SUBST_CMD} ${WRKSRC}/lfm/actions.py

post-install:
	cd ${WRKINST}${MODPY_SITEPKG}; \
		mv usr/local/share/man/man1/lfm.1 ${PREFIX}/man/man1; \
		rm -r usr; \
		mv lfm/doc ${PREFIX}/share/doc/lfm

.include <bsd.port.mk>
