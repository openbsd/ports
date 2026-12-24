COMMENT =		library for password generation and quality checking

MODPY_DISTV =		1.5.0
DISTNAME =		libpwquality-${MODPY_DISTV}
EXTRACT_SUFX =		.tar.bz2

SHARED_LIBS +=  pwquality            1.0      # 1.2

CATEGORIES =		security

MAINTAINER =		Antoine Jacoutot <ajacoutot@openbsd.org>

# GPLv2+
PERMIT_PACKAGE =	Yes

WANTLIB =  c crack iconv intl z

SITES =			https://github.com/libpwquality/libpwquality/releases/download/libpwquality-${MODPY_DISTV}/


MODULES =		lang/python

USE_GMAKE =		Yes

# upstream Makefile runs py-build/py-installer directly so not MODPY_PYBUILD
BUILD_DEPENDS =		devel/gettext,-tools \
			devel/py-build \
			devel/py-installer \
			devel/py-setuptools \
			shells/bash

LIB_DEPENDS =		security/cracklib

CONFIGURE_STYLE =	gnu

CONFIGURE_ENV =		LDFLAGS="-L${LOCALBASE}/lib" \

# override /usr/lib in src/pwqprivate.h
CONFIGURE_ENV +=	CPPFLAGS=-DPWQUALITY_BASE_PATH=\\\"${TRUEPREFIX}/lib\\\"

CONFIGURE_ARGS =	--with-python-binary=python${MODPY_VERSION} \
			--with-python-rev=${MODPY_VERSION} \
			--with-sconfigdir=${SYSCONFDIR} \
			--disable-pam

DEBUG_PACKAGES =	${BUILD_PACKAGES}

FAKE_FLAGS =		secureconfdir=${PREFIX}/share/examples/libpwquality/

.include <bsd.port.mk>
