COMMENT=	GUI for Borg Backup

MODPY_DISTV=	0.12.2
DISTNAME=	vorta-${MODPY_DISTV}

CATEGORIES=	sysutils

# https://github.com/borgbase/vorta
HOMEPAGE=	https://vorta.borgbase.com/

# GPLv3
PERMIT_PACKAGE=	Yes

MODULES=	lang/python
MODPY_PYBUILD=	setuptools
MODPY_PI=	Yes

# git repo has tests, but no translations. tests need X11, !privsep, PORTHOME
NO_TEST=	Yes

RUN_DEPENDS=	sysutils/py-packaging \
		databases/py-peewee \
		sysutils/py-platformdirs \
		sysutils/py-psutil \
		x11/py-qt6 \
		security/py-secretstorage \
		borgbackup-*:sysutils/borgbackup/1.4

.include <bsd.port.mk>
