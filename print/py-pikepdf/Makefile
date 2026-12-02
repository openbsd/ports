COMMENT =		Python library for reading and writing PDF files

MODPY_DISTV =		10.18.3
DISTNAME =		pikepdf-${MODPY_DISTV}
PKGNAME =		py-${DISTNAME:S/.post/pl/}

CATEGORIES =		print

HOMEPAGE =		https://pikepdf.readthedocs.io/

# MPL-2.0
PERMIT_PACKAGE =	Yes

WANTLIB += ${COMPILER_LIBCXX} m qpdf

# C++20
COMPILER =		base-clang ports-gcc

MODULES =		lang/python
MODPY_PI =		Yes
MODPY_PYBUILD =		scikit-build-core
MODPY_PYTEST_ARGS =	-rs
MAKE_ENV =		CPPFLAGS="-I${LOCALBASE}/include" \
			LDFLAGS="-L${LOCALBASE}/lib"

BUILD_DEPENDS =		devel/py-nanobind
RUN_DEPENDS =		graphics/py-Pillow \
			sysutils/py-packaging \
			textproc/py-lxml
LIB_DEPENDS =		print/qpdf
TEST_DEPENDS =		devel/py-hypothesis \
			devel/py-test-xdist \
			math/py-numpy \
			sysutils/py-psutil

# pdfa; update ocrmypdf if it changes (or just add to RDEP...?)
TEST_DEPENDS +=		devel/py-jsonschema \
			textproc/py-referencing \
			print/py-fonttools

.include <bsd.port.mk>
