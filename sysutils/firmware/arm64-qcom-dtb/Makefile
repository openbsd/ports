# if you update firmware ports, ask sthen to rebuild

FW_DRIVER=	arm64-qcom-dtb
FW_VER=		2.9

DISTNAME=	devicetree-rebasing-7.4-rc6-dts

# can be redistributed, but shouldn't be in normal packages directory as
# this is only meant for use with fw_update.
PERMIT_PACKAGE=	  firmware
PERMIT_DISTFILES= Yes

SITES=		https://git.kernel.org/pub/scm/linux/kernel/git/devicetree/devicetree-rebasing.git/snapshot/

BUILD_DEPENDS=	devel/dtc
NO_BUILD=	No
NO_TEST=	Yes

USE_GMAKE=	Yes
MAKE_ENV +=	CPP=clang-cpp

DTBS=	glymur-hp-elitebook-x-g2q.dtb \
	glymur-lenovo-yoga-slim7x.dtb \
	mahua-lenovo-thinkpad-t14s-gen7-lcd.dtb \
	sc8280xp-lenovo-thinkpad-x13s.dtb \
	sc8280xp-microsoft-blackrock.dtb \
	x1p42100-asus-zenbook-a14.dtb \
	x1e78100-lenovo-thinkpad-t14s.dtb \
	x1e78100-lenovo-thinkpad-t14s-oled.dtb \
	x1e80100-asus-vivobook-s15.dtb \
	x1e80100-asus-zenbook-a14.dtb \
	x1e80100-crd.dtb \
	x1e80100-dell-xps13-9345.dtb \
	x1e80100-honor-magicbook-art-14.dtb \
	x1e80100-hp-elitebook-ultra-g1q.dtb \
	x1e80100-hp-omnibook-x14.dtb \
	x1e80100-lenovo-yoga-slim7x.dtb \
	x1e80100-microsoft-romulus13.dtb \
	x1e80100-microsoft-romulus15.dtb \
	x1e80100-qcp.dtb \
	x1e80100-samsung-galaxy-book4-edge.dtb

ALL_TARGET=
.for DTB in ${DTBS}
ALL_TARGET+=	src/arm64/qcom/${DTB}
.endfor

do-install:
	mkdir -p ${PREFIX}/firmware/dtb/qcom
.for dtb in ${DTBS}
	cp ${WRKSRC}/src/arm64/qcom/${dtb} ${PREFIX}/firmware/dtb/qcom
.endfor

.include <bsd.port.mk>
