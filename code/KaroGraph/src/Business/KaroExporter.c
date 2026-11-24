
#include "KaroExporter.h"

#include "NAApp/NAPreferences.h"
#include "NAUtility/NAMemory.h"

#include "../Application/KaroPreferences.h"



struct KaroExporter{
  NABool showBorder;
  NABool showGrid;
  NABool useSymmetry;
  double margin;
  double paddingX;
  double paddingY;
  KaroMonospaceFont font;
  NABool useCMYK;
  NABool compressHeight;
  NABool addComments;
  KaroCommentType commentType;
  KaroPagination pagination;
};



NA_RUNTIME_TYPE(KaroExporter, NA_NULL, NA_FALSE);



KARO_DEF KaroExporter* karoNewExporter() {
  KaroExporter* newExporter = naNew(KaroExporter);

  newExporter->useSymmetry = karoGetPrefsExportPaddingSymmetry();
  newExporter->margin = karoGetPrefsExportMargin();
  newExporter->paddingX = karoGetPrefsExportPaddingX();
  newExporter->paddingY = karoGetPrefsExportPaddingY();
  newExporter->font = karoGetPrefsExportFont();
  newExporter->compressHeight = karoGetPrefsExportCompressHeight();
  newExporter->addComments = karoGetPrefsExportAddCommentSymbols();
  newExporter->commentType = karoGetPrefsExportCommentSymbolType();
  newExporter->showBorder = karoGetPrefsExportBorderVisible();
  newExporter->showGrid = karoGetPrefsExportGridVisible();
  newExporter->useCMYK = karoGetPrefsExportUseCMYK();
  newExporter->pagination = karoGetPrefsExportPagination();

  return newExporter;
}



KARO_DEF KaroExporter* karoNewExporterWithExporter(const KaroExporter* exporter) {
  KaroExporter* newExporter = naNew(KaroExporter);

  newExporter->showBorder = exporter->showBorder;
  newExporter->showGrid = exporter->showGrid;
  newExporter->useSymmetry = exporter->useSymmetry;
  newExporter->margin = exporter->margin;
  newExporter->paddingX = exporter->paddingX;
  newExporter->paddingY = exporter->paddingY;
  newExporter->font = exporter->font;
  newExporter->useCMYK = exporter->useCMYK;
  newExporter->compressHeight = exporter->compressHeight;
  newExporter->addComments = exporter->addComments;
  newExporter->commentType = exporter->commentType;
  newExporter->pagination = exporter->pagination;

  return newExporter;
}



KARO_DEF NABool karoEqualExporter(const KaroExporter* exporter1, const KaroExporter* exporter2) {
  return exporter1->showBorder == exporter2->showBorder
    && exporter1->showGrid == exporter2->showGrid
    && exporter1->useSymmetry == exporter2->useSymmetry
    && exporter1->margin == exporter2->margin
    && exporter1->paddingX == exporter2->paddingX
    && exporter1->paddingY == exporter2->paddingY
    && exporter1->font == exporter2->font
    && exporter1->useCMYK == exporter2->useCMYK
    && exporter1->compressHeight == exporter2->compressHeight
    && exporter1->addComments == exporter2->addComments
    && exporter1->commentType == exporter2->commentType
    && exporter1->pagination == exporter2->pagination;
}


KARO_DEF NABool karoGetExporterBorderVisible(const KaroExporter* exporter) {
  return exporter->showBorder;
}
KARO_DEF void karoSetExporterBorderVisible(KaroExporter* exporter, NABool showBorder) {
  exporter->showBorder = showBorder;
}
KARO_DEF NABool karoGetExporterGridVisible(const KaroExporter* exporter) {
  return exporter->showGrid;
}
KARO_DEF void karoSetExporterGridVisible(KaroExporter* exporter, NABool showGrid) {
  exporter->showGrid = showGrid;
}
KARO_DEF NABool karoGetExporterUseSymmetry(const KaroExporter* exporter) {
  return exporter->useSymmetry;
}
KARO_DEF void karoSetExporterUseSymmetry(KaroExporter* exporter, NABool useSymmetry) {
  exporter->useSymmetry = useSymmetry;
}



KARO_DEF double karoGetExporterMargin(const KaroExporter* exporter) {
  return exporter->margin;
}
KARO_DEF void karoSetExporterMargin(KaroExporter* exporter, double margin) {
  exporter->margin = margin;
}
KARO_DEF double karoGetExporterPaddingX(const KaroExporter* exporter) {
  return exporter->paddingX;
}
KARO_DEF void karoSetExporterPaddingX(KaroExporter* exporter, double paddingX) {
  exporter->paddingX = paddingX;
}
KARO_DEF double karoGetExporterPaddingY(const KaroExporter* exporter) {
  return exporter->paddingY;
}
KARO_DEF void karoSetExporterPaddingY(KaroExporter* exporter, double paddingY) {
  exporter->paddingY = paddingY;
}



KARO_DEF KaroMonospaceFont karoGetExporterFont(const KaroExporter* exporter) {
  return exporter->font;
}
KARO_DEF void karoSetExporterFont(KaroExporter* exporter, KaroMonospaceFont font) {
  exporter->font = font;
}



KARO_DEF NABool karoGetExporterUseCMYK(const KaroExporter* exporter) {
  return exporter->useCMYK;
}
KARO_DEF void karoSetExporterUseCMYK(KaroExporter* exporter, NABool useCMYK) {
  exporter->useCMYK = useCMYK;
}



KARO_DEF NABool karoGetExporterCompressHeight(const KaroExporter* exporter) {
  return exporter->compressHeight;
}
KARO_DEF void karoSetExporterCompressHeight(KaroExporter* exporter, NABool compressHeight) {
  exporter->compressHeight = compressHeight;
}
KARO_DEF NABool karoGetExporterAddComments(const KaroExporter* exporter) {
  return exporter->addComments;
}
KARO_DEF void karoSetExporterAddComments(KaroExporter* exporter, NABool addComments) {
  exporter->addComments = addComments;
}
KARO_DEF KaroCommentType karoGetExporterCommentType(const KaroExporter* exporter) {
  return exporter->commentType;
}
KARO_DEF void karoSetExporterCommentType(KaroExporter* exporter, KaroCommentType commentType) {
  exporter->commentType = commentType;
}



KARO_DEF KaroPagination karoGetExporterPagination(const KaroExporter* exporter) {
  return exporter->pagination;
}
KARO_DEF void karoSetExporterPagination(KaroExporter* exporter, KaroPagination pagination) {
  exporter->pagination = pagination;
}



// Copyright Tobias Stamm
//
// Permission is hereby granted, free of charge, to any person obtaining a
// copy of this software and associated documentation files (the “Software”),
// to deal in the Software without restriction, including without limitation
// the rights to use, copy, modify, merge, publish, distribute, sublicense,
// and/or sell copies of the Software, and to permit persons to whom the
// Software is furnished to do so, subject to the following conditions:
// 
// The above copyright notice and this permission notice shall be included
// in all copies or substantial portions of the Software.
// 
// THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS
// OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
// THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
// FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
// DEALINGS IN THE SOFTWARE.
