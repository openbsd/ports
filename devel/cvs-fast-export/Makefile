COMMENT=	export an RCS or CVS history as a fast-import stream

DISTNAME=	cvs-fast-export-2.6
DIST_TUPLE=	github arran4 golang-rcs v0.0.16 vendor/github.com/arran4/golang-rcs
WRKDIST=	${WRKDIR}/${DISTNAME}

CATEGORIES=	devel

HOMEPAGE=	http://www.catb.org/esr/cvs-fast-export/

# GPLv2+
PERMIT_PACKAGE=	Yes

WANTLIB += c pthread

SITES=		http://www.catb.org/esr/cvs-fast-export/

BUILD_DEPENDS=	lang/go \
		textproc/asciidoctor
USE_GMAKE=	Yes
PORTHOME=	${WRKDIR}

ALL_TARGET=	cvs-fast-export man
FAKE_FLAGS=	DESTDIR= MANDIR=${WRKINST}${PREFIX}/man
TEST_DEPENDS=	devel/reposurgeon \
		sysutils/coreutils \
		lang/python/3
TEST_TARGET=	check
TEST_FLAGS=	HOME=${WRKDIR} MAKE=${MAKE_PROGRAM}
TEST_ENV=	USER=${BUILD_USER}

# DIST_TUPLE hijacks post-extract
pre-patch:
	printf '# github.com/arran4/golang-rcs v0.0.16\n## explicit; go 1.22\ngithub.com/arran4/golang-rcs\n' > ${WRKSRC}/vendor/modules.txt

post-install:
	sed -i "s,&#8217;,',g" ${PREFIX}/man/man1/*.1
	${INSTALL_SCRIPT} ${WRKSRC}/cvs{sync,convert} ${PREFIX}/bin/
	${INSTALL_MAN} ${WRKSRC}/cvs{sync,convert}.1 ${PREFIX}/man/man1/

pre-test:
.for i in date make
	@ln -fs ${LOCALBASE}/bin/g$i ${WRKDIR}/bin/$i
.endfor
	# Upstream suggests some spurious failures if CVS doesn't have the miros
	# patch set (also in Debian - see https://packages.debian.org/stable/cvs
	# for latest .diff.gz).
	# e.g. http://deb.debian.org/debian/pool/main/c/cvs/cvs_1.12.13+real-30.diff.gz

.include <bsd.port.mk>
