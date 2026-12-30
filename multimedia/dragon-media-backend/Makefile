COMMENT =	Qt c++ library intended for desktop music players

DISTNAME =	dragon-media-backend-0.90.1

CATEGORIES =	multimedia

SHARED_LIBS +=  DragonMediaBackend        0.0 # 0.0

HOMEPAGE =	https://invent.kde.org/libraries/dragon-media-backend

# BSD3
PERMIT_PACKAGE = Yes

WANTLIB += ${COMPILER_LIBCXX} GL KF6CoreAddons KF6I18n KF6KIOCore
WANTLIB += QCoro6Core QCoro6Network Qt6Core Qt6DBus Qt6Gui Qt6Network
WANTLIB += Qt6Qml SDL3 avcodec avformat avutil cdio iconv kissfft-float
WANTLIB += m pipewire-0.3 pulse swresample

SITES =		${SITE_KDE:=unstable/dragon-media-backend/}
EXTRACT_SUFX =		.tar.xz

MODULES =	devel/kf6 \
		lang/python

MODPY_RUNDEP =	No
BUILD_DEPENDS =	x11/qt6/qttools \
		x11/kde-applications/kf6-libkcddb

LIB_DEPENDS =	audio/libcdio \
		audio/pulseaudio \
		converters/libiconv \
		devel/kf6/kcoreaddons \
		devel/kf6/ki18n \
		devel/kf6/kio \
		devel/qcoro \
		devel/sdl3 \
		graphics/ffmpeg \
		math/kissfft \
		multimedia/pipewire/pipewire,-libs \
		x11/qt6/qtdeclarative

.include <bsd.port.mk>
