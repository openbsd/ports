COMMENT =			retrieve and process nzb-files via web interface

VERSION =			5.2.0
DISTNAME =			SABnzbd-${VERSION}
PKGNAME =			sabnzbd-${VERSION}

CATEGORIES =			news

HOMEPAGE =			https://sabnzbd.org/

MAINTAINER =			Bjorn Ketelaars <bket@openbsd.org>

# GPLv2
PERMIT_PACKAGE =		Yes

SITES =		https://github.com/sabnzbd/sabnzbd/releases/download/${VERSION}/
EXTRACT_SUFX =			-src.tar.gz

MODULES =			lang/python

RUN_DEPENDS =			archivers/par2cmdline \
				archivers/py-rarfile \
				archivers/unrar \
				archivers/unzip \
				devel/py-cffi \
				devel/py-cheetah \
				devel/py-click \
				devel/py-configobj \
				devel/py-cparser \
				devel/py-dateutil \
				devel/py-hachoir \
				devel/py-more-itertools \
				devel/py-puremagic \
				devel/py-six \
				devel/py-sniffio \
				devel/py-typing-extensions \
				misc/py-babelfish \
				multimedia/py-guessit \
				net/py-anyio \
				net/py-apprise \
				net/py-socks \
				news/py-sabctools>=10.5.0v0 \
				security/py-cryptography \
				textproc/py-chardet \
				textproc/py-feedparser \
				textproc/py-feedparser-sgmllib \
				textproc/py-rebulk \
				www/py-h11 \
				www/py-httptools \
				www/py-itsdangerous \
				www/py-python-multipart \
				www/py-starlette \
				www/py-uvicorn

# XXX broken, needs pyfakefs, pytest-httpserver, tavern and tavalidate (not in
# ports)
NO_TEST =			Yes

do-build:

do-install:
	${INSTALL_DATA_DIR} \
	    ${PREFIX}/lib/python${MODPY_VERSION}/site-packages/sabnzbd
	cp -Rp ${WRKSRC}/* \
	    ${PREFIX}/lib/python${MODPY_VERSION}/site-packages/sabnzbd
	rm -rf ${PREFIX}/lib/python${MODPY_VERSION}/site-packages/sabnzbd/tests
	${SUBST_CMD} -m 555 -c ${FILESDIR}/sabnzbd ${WRKSRC}/sabnzbd/sabnzbd
	${INSTALL_SCRIPT} ${WRKSRC}/sabnzbd/sabnzbd ${PREFIX}/bin/sabnzbd
	chown -R ${BINOWN}:${BINGRP} \
	    ${PREFIX}/lib/python${MODPY_VERSION}/site-packages/sabnzbd

post-install:
	${MODPY_COMPILEALL} \
	    ${PREFIX}/lib/python${MODPY_VERSION}/site-packages/sabnzbd

.include <bsd.port.mk>
