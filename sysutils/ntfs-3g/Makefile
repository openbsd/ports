COMMENT =	FUSE NTFS driver with read/write support

V =		2026.11.23

DISTNAME =	ntfs-3g_ntfsprogs-${V}
WRKDIST =	${WRKDIR}/ntfs-3g-${V}
PKGNAME =	ntfs_3g-${V}
SHARED_LIBS +=	ntfs-3g		2.0	# 92.0
CATEGORIES =	sysutils

HOMEPAGE =	https://www.tuxera.com/company/open-source/

MAINTAINER =	Helg Bredow <helg@openbsd.org>

# GPLv2
PERMIT_PACKAGE =	Yes

WANTLIB += c execinfo uuid fuse>=4 kvm pthread

SITES =		https://tuxera.com/opensource/
EXTRACT_SUFX =	.tgz

LIB_DEPENDS =		sysutils/e2fsprogs

SEPARATE_BUILD =	Yes
CONFIGURE_STYLE =	gnu
CONFIGURE_ENV =		CPPFLAGS="-I${LOCALBASE}/include" \
			LDFLAGS="-L${LOCALBASE}/lib"
CONFIGURE_ARGS =	--disable-ldconfig \
			--disable-mtab \
			--enable-extras \
			--with-fuse=external

post-install:
	rmdir ${PREFIX}/lib/ntfs-3g

.include <bsd.port.mk>
