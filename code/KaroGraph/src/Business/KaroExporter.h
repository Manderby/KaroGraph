
#ifndef KARO_EXPORTER_INCLUDED
#define KARO_EXPORTER_INCLUDED

#include "../Application/KaroCommon.h"



typedef struct KaroExporter KaroExporter;



// Create a new exporter struct.
KARO_API KaroExporter* karoNewExporter(
  void);
KARO_API KaroExporter* karoNewExporterWithExporter(
  const KaroExporter* exporter);

KARO_API NABool karoEqualExporter(
  const KaroExporter* exporter1,
  const KaroExporter* exporter2);

// Getting and setting border and grid properties
KARO_API NABool karoGetExporterBorderVisible(
  const KaroExporter* exporter);
KARO_API void karoSetExporterBorderVisible(
  KaroExporter* exporter, NABool showBorder);
KARO_API NABool karoGetExporterGridVisible(
  const KaroExporter* exporter);
KARO_API void karoSetExporterGridVisible(
  KaroExporter* exporter, NABool showGrid);
KARO_API NABool karoGetExporterUseSymmetry(
  const KaroExporter* exporter);
KARO_API void karoSetExporterUseSymmetry(
  KaroExporter* exporter, NABool useSymmetry);

// Getting and setting margins and paddings
KARO_API double karoGetExporterMargin(
  const KaroExporter* exporter);
KARO_API void karoSetExporterMargin(
  KaroExporter* exporter, double margin);
KARO_API double karoGetExporterPaddingX(
  const KaroExporter* exporter);
KARO_API void karoSetExporterPaddingX(
  KaroExporter* exporter, double paddingX);
KARO_API double karoGetExporterPaddingY(
  const KaroExporter* exporter);
KARO_API void karoSetExporterPaddingY(
  KaroExporter* exporter, double paddingY);

// Getting and setting the font
KARO_API KaroMonospaceFont karoGetExporterFont(
  const KaroExporter* exporter);
KARO_API void karoSetExporterFont(
  KaroExporter* exporter,
  KaroMonospaceFont font);

// Getting and setting the colorspace
KARO_API NABool karoGetExporterUseCMYK(
  const KaroExporter* exporter);
KARO_API void karoSetExporterUseCMYK(
  KaroExporter* exporter,
  NABool useCMYK);

// Getting and setting text properties
KARO_API NABool karoGetExporterCompressHeight(
  const KaroExporter* exporter);
KARO_API void karoSetExporterCompressHeight(
  KaroExporter* exporter,
  NABool compressHeight);
KARO_API NABool karoGetExporterAddComments(
  const KaroExporter* exporter);
KARO_API void karoSetExporterAddComments(
  KaroExporter* exporter,
  NABool addComments);
KARO_API KaroCommentType karoGetExporterCommentType(
  const KaroExporter* exporter);
KARO_API void karoSetExporterCommentType(
  KaroExporter* exporter,
  KaroCommentType commentType);

// Getting and setting the pagination
KARO_API KaroPagination karoGetExporterPagination(
  const KaroExporter* exporter);
KARO_API void karoSetExporterPagination(
  KaroExporter* exporter,
  KaroPagination pagination);




#endif // KARO_EXPORTER_INCLUDED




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
