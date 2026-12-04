# github.com/creack/pty only supports these archs
ONLY_FOR_ARCHS = aarch64 arm amd64 i386

COMMENT =	terminal email client

MODGO_MODNAME =	git.sr.ht/~rjarry/aerc
MODGO_VERSION =	v0.0.0-20261202104420-4d019fac5ade

V =		0.22.1
DISTNAME =	aerc-$V

CATEGORIES =	mail

HOMEPAGE =	https://aerc-mail.org

MAINTAINER =	Andrew Kloet <andrew@kloet.net>

# MIT
PERMIT_PACKAGE = Yes

WANTLIB += c pthread

MODULES =	lang/go

USE_GMAKE =	yes

BUILD_DEPENDS =	converters/base64 \
		textproc/scdoc

RUN_DEPENDS =	devel/desktop-file-utils \
		x11/gtk+4,-guic

TEST_DEPENDS =	security/gnupg

FLAVORS =	notmuch
FLAVOR ?=

.if ${FLAVOR:Mnotmuch}
MODGO_FLAGS +=	-tags=notmuch
LIB_DEPENDS =	mail/notmuch,-main
WANTLIB += notmuch
.endif

CFLAGS +=	-I${LOCALBASE}/include
LDFLAGS +=	-L ${LOCALBASE}/lib

MAKE_FLAGS =	CC="${CC}" \
		CFLAGS="${CFLAGS}" \
		CGO_CFLAGS="${CFLAGS}" \
		CGO_LDFLAGS="${LDFLAGS}" \
		GO_EXTRA_LDFLAGS="${LDFLAGS}" \
		GOFLAGS="${MODGO_FLAGS}" \
		PREFIX=${PREFIX} \
		VERSION=$V

FAKE_FLAGS =	DESTDIR=${WRKINST} \
		PREFIX=${LOCALBASE} \
		MANDIR=${TRUEPREFIX}/man

WRKDIST =	${WRKSRC}

# pkg.go.dev zip archive does not include symlinks
post-extract:
	cd ${WRKSRC}/filters && ln -sf html html-unsafe
	cd ${WRKSRC}/filters/vectors && \
		ln -sf wrap-asciiart.in wrap-asciiart.expected

# GNUMakefile expects the contrib module to be in the root
post-configure:
	unzip -q ${WRKDIR}/go_modules/git.sr.ht/~rjarry/aerc/contrib/@v/${MODGO_VERSION}.zip \
		-d ${WRKDIR}/_c
	mv ${WRKDIR}/_c/*/*/*/contrib@${MODGO_VERSION} ${WRKSRC}/contrib
	rm -rf ${WRKDIR}/_c

do-build:
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} ${MAKE_PROGRAM} ${MAKE_FLAGS}

do-install:
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} ${MAKE_PROGRAM} \
		${ALL_FAKE_FLAGS} ${INSTALL_TARGET}

post-install:
	chmod +x ${PREFIX}/libexec/aerc/filters/*

# needs network
do-test:
	chmod +x ${WRKSRC}/filters/{test.sh,calendar}
	cd ${WRKSRC} && ${SETENV} ${MAKE_ENV} ${MAKE_PROGRAM} \
		${MAKE_FLAGS} tests LANG=C.UTF-8

.include "modules.inc"

MODGO_MODULES +=	git.sr.ht/~rjarry/aerc/contrib ${MODGO_VERSION}

.include <bsd.port.mk>
