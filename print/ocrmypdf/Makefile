COMMENT=	add an OCR text layer to scanned PDF files

MODPY_DISTV=	17.14.2
DISTNAME=	ocrmypdf-${MODPY_DISTV}

CATEGORIES=	print

# https://github.com/ocrmypdf/OCRmyPDF
HOMEPAGE=	https://ocrmypdf.readthedocs.io/

# MPL-2.0
PERMIT_PACKAGE=Yes

MODULES=	lang/python
MODPY_PYBUILD=	hatchling
MODPY_PI=	Yes

# python deps:
RUN_DEPENDS=	textproc/py-fpdf2>=2.9.0 \
		graphics/img2pdf \
		sysutils/py-packaging \
		textproc/py-pdfminer \
		print/py-pikepdf>=10.18 \
		graphics/py-Pillow \
		devel/py-pluggy \
		devel/py-pydantic>=2.14 \
		devel/py-rich \
		devel/py-uharfbuzz

# it would like to also have pypdfium2, but build is very awkward.
# ghostscript is used instead if not present (main disadvantage of
# this, afaict, is that it's slower).

# pikepdf[pdfa]
RUN_DEPENDS +=	devel/py-jsonschema \
		textproc/py-referencing \
		print/py-fonttools

# other deps
RUN_DEPENDS +=	graphics/jbig2enc \
		graphics/tesseract/tesseract \
		graphics/tesseract/tessdata,-osd \
		graphics/pngquant \
		print/ghostscript/gnu \
		print/unpaper

TEST_DEPENDS=	devel/py-test-cov \
		devel/py-test-xdist \
		devel/py-hypothesis \
		math/py-numpy \
		print/py-reportlab

post-install:
	${INSTALL_DATA_DIR} \
	    ${PREFIX}/share/bash-completion/completions \
	    ${PREFIX}/share/fish/vendor_completions.d
	${INSTALL_DATA} ${WRKSRC}/misc/completion/ocrmypdf.bash \
	    ${PREFIX}/share/bash-completion/completions
	${INSTALL_DATA} ${WRKSRC}/misc/completion/ocrmypdf.fish \
	    ${PREFIX}/share/fish/vendor_completions.d

.include <bsd.port.mk>
