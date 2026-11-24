
#include "KaroDocument.h"

#include "NAStruct/NABuffer.h"
#include "NAStruct/NAList.h"
#include "NAUtility/NANotifier.h"
#include "NAUtility/NAString.h"
#include "NAApp/NAPreferences.h"

#include "../Application/KaroApplication.h"
#include "../Application/KaroPreferences.h"
#include "../Data/Assets/KaroAsset.h"
#include "../Data/KaroDocumentError.h"
#include "../Presentation/OutputContexts/KaroOutputContext.h"
#include "../Presentation/KaroUIManager.h"
#include "Chunk/KaroCellData.h"
#include "KaroExporter.h"
#include "KaroCanvas.h"
#include "KaroSubLayer.h"
#include "KaroSymbolData.h"



static size_t karo_documentTopic = 0;
size_t karoGetDocumentTopic() {
  if(!karo_documentTopic) {karo_documentTopic = naRegisterTopic(DOCUMENT_SIGNALS_COUNT);}
  return karo_documentTopic;
}



struct KaroDocument{
  NAString* url;
  NAString* baseName;

  KaroSubLayer* content;
  KaroSymbolData* symbolDatas[KARO_DOCUMENT_SYMBOL_COUNT];
  KaroCanvas* canvas;
  KaroExporter* exporter;
};



KARO_DEF KaroDocument* karoAllocDocument(const NAUTF8Char* baseName) {
  KaroDocument* doc = naAlloc(KaroDocument);
  doc->url = NA_NULL;
  doc->baseName = naNewStringWithFormat("%s", baseName);
  
  // Setting the content
  doc->content = karoCreateSubLayer(NA_TRUE);

  // Setting the symbolDatas
  doc->symbolDatas[ 0] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_DOT_BIG);
  doc->symbolDatas[ 1] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_DOT_SMALL);
  doc->symbolDatas[ 2] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_DOT_TINY);
  doc->symbolDatas[ 3] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_RECTANGLE_SMALL_SQUARE);
  doc->symbolDatas[ 4] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_RECTANGLE_BIG_SQUARE);
  doc->symbolDatas[ 5] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_CIRCLE_BIG);
  doc->symbolDatas[ 6] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_CIRCLE_SMALL);
  doc->symbolDatas[ 7] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_CIRCLE_TINY);
  doc->symbolDatas[ 8] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_BOX_SMALL);
  doc->symbolDatas[ 9] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_BOX_BIG);
  doc->symbolDatas[10] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_CIRCLE_SMALL_WITH_DOT_INVERTED);
  doc->symbolDatas[11] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_CIRCLE_SMALL_WITH_DOT);
  doc->symbolDatas[12] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_BOX_SMALL_WITH_DOT);
  doc->symbolDatas[13] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_BOX_SMALL_WITH_CROSS);
  doc->symbolDatas[14] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_BOX_SMALL_WITH_CHECK);
  doc->symbolDatas[15] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_MARK_MENU);
  doc->symbolDatas[16] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_MARK_CHEVRON);
  doc->symbolDatas[17] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_MARK_RESET);
  doc->symbolDatas[18] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_MARK_CROSS);
  doc->symbolDatas[19] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_MARK_CHECK);
  doc->symbolDatas[20] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_MESSAGE_INFO);
  doc->symbolDatas[21] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_MESSAGE_ACCEPT);
  doc->symbolDatas[22] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_MESSAGE_WARNING);
  doc->symbolDatas[23] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_MESSAGE_ERROR);
  doc->symbolDatas[24] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_MESSAGE_CRITICAL);
  doc->symbolDatas[25] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_FACE_1_SMILING);
  doc->symbolDatas[26] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_FACE_2_HAPPY);
  doc->symbolDatas[27] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_FACE_3_NEUTRAL);
  doc->symbolDatas[28] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_FACE_4_UNHAPPY);
  doc->symbolDatas[29] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_FACE_5_FROWNING);
  doc->symbolDatas[30] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_SHAPE_ARROW);
  doc->symbolDatas[31] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_SHAPE_DIAMOND);
  doc->symbolDatas[32] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_SHAPE_HEXAGON);
  doc->symbolDatas[33] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_SHAPE_STAR);
  doc->symbolDatas[34] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_SHAPE_HEART);
  doc->symbolDatas[35] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_RECTANGLE_BIG_PORTRAIT);
  doc->symbolDatas[36] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_RECTANGLE_SMALL_PORTRAIT);
  doc->symbolDatas[37] = karoNewSymbolData();
  doc->symbolDatas[38] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_RECTANGLE_SMALL_LANDSCAPE);
  doc->symbolDatas[39] = karoNewSymbolDataWithDocAsset(KARO_DOC_ASSET_RECTANGLE_BIG_LANDSCAPE);
  
  for(size_t i = 40; i < KARO_DOCUMENT_SYMBOL_COUNT; ++i) {
    doc->symbolDatas[i] = karoNewSymbolData();
  }

  // Create the code for all symbols.
  for(size_t i = 0; i < KARO_DOCUMENT_SYMBOL_COUNT; ++i) {
    karoMakeSymbolDataCode(karoGetDocumentSymbolDataMutable(doc, (KaroSymbolId)i));
  }

  // Setting the canvas
  doc->canvas = karoNewCanvas(KARO_RASTER_ASPECT_SQUARE, KARO_GRID_TYPE_RECTANGLES);

  // Setting the exporter
  doc->exporter = karoNewExporter();
  
  return doc;
}



KARO_DEF void karoDeallocDocument(KaroDocument* doc) {
  naDelete(doc->exporter);
  naDelete(doc->canvas);
  for(size_t i = 0; i < KARO_DOCUMENT_SYMBOL_COUNT; ++i) {
    naDelete(doc->symbolDatas[i]);
  }
  naRelease(doc->content);
  naDelete(doc->baseName);
  if(doc->url) {naDelete(doc->url);}
  
  naFree(doc);
}



KARO_DEF const KaroSubLayer* karoGetDocumentContentConst(const KaroDocument* doc) {
  return doc->content;
}
KARO_DEF KaroSubLayer* karoGetDocumentContentMutable(KaroDocument* doc) {
  return doc->content;
}



KARO_DEF KaroCellData karoGetDocumentCellData(const KaroDocument* doc, NAPosi64 pos) {
  return karoGetSubLayerCellData(doc->content, pos);
}



KARO_DEF const KaroCanvas* karoGetDocumentCanvas(const KaroDocument* doc) {
  return doc->canvas;
}

KARO_HDEF void karo_SetDocumentCanvas(KaroDocument* doc, KaroCanvas* canvas) {
  #ifndef NDEBUG
    if(!canvas)
      karoError("canvas is nullpointer");
  #endif
  
  doc->canvas = canvas;
  
  karoSetPrefsDocumentGridSubdivisionsVisible(karoGetCanvasGridSubdivisionsVisible(canvas));
  karoSetPrefsDocumentGridSubdivisionsCount(karoGetCanvasGridSubDivisionsCount(canvas));
  karoSetPrefsDocumentGridSpacing(karoGetCanvasGridSpacing(canvas));
  karoSetPrefsDocumentGridSpacingUnit(karoGetCanvasGridSpacingUnit(canvas));
  karoSetPrefsDocumentGridLinesWidth(karoGetCanvasGridLinesWidth(canvas));
  karoSetPrefsDocumentGridLinesWidthUnit(karoGetCanvasGridLinesWidthUnit(canvas));
  karoSetPrefsDocumentPageBoundariesVisible(karoGetCanvasPageBoundariesVisible(canvas));

  naPublish(doc, karoGetDocumentTopic(), canvasChanged, NA_NULL);
}



KARO_DEF void karoSetDocumentCanvas(KaroDocument* doc, KaroCanvas* canvas) {
  if(doc->canvas) {naDelete(doc->canvas);}
  karo_SetDocumentCanvas(doc, canvas);
}

KARO_DEF KaroCanvas* karoReplaceDocumentCanvas(KaroDocument* doc, KaroCanvas* canvas) {
  KaroCanvas* oldCanvas = doc->canvas;
  karo_SetDocumentCanvas(doc, canvas);
  return oldCanvas;
}



KARO_DEF const KaroExporter* karoGetDocumentExporter(const KaroDocument* doc) {
  return doc->exporter;
}



KARO_DEF void karo_SetDocumentExporter(KaroDocument* doc, KaroExporter* exporter) {
  #ifndef NDEBUG
    if(!exporter)
      karoError("exporter is nullpointer");
  #endif
  
  NABool didChange = !karoEqualExporter(doc->exporter, exporter);
  doc->exporter = exporter;
  
  karoSetPrefsExportMargin(karoGetExporterMargin(exporter));
  karoSetPrefsExportPaddingX(karoGetExporterPaddingX(exporter));
  karoSetPrefsExportPaddingY(karoGetExporterPaddingY(exporter));
  karoSetPrefsExportPaddingSymmetry(karoGetExporterUseSymmetry(exporter));
  karoSetPrefsExportFont(karoGetExporterFont(exporter));
  karoSetPrefsExportCompressHeight(karoGetExporterCompressHeight(exporter));
  karoSetPrefsExportAddCommentSymbols(karoGetExporterAddComments(exporter));
  karoSetPrefsExportCommentSymbolType(karoGetExporterCommentType(exporter));
  karoSetPrefsExportBorderVisible(karoGetExporterBorderVisible(exporter));
  karoSetPrefsExportGridVisible(karoGetExporterGridVisible(exporter));
  karoSetPrefsExportUseCMYK(karoGetExporterUseCMYK(exporter));
  karoSetPrefsExportPagination(karoGetExporterPagination(exporter));

  if(didChange) {
    naPublish(doc, karoGetDocumentTopic(), exporterChanged, NA_NULL);
  }
}

KARO_DEF void karoSetDocumentExporter(KaroDocument* doc, KaroExporter* exporter) {
  if(doc->exporter) {naDelete(doc->exporter);}
  karo_SetDocumentExporter(doc, exporter);
}

KARO_DEF KaroExporter* karoReplaceDocumentExporter(KaroDocument* doc, KaroExporter* exporter) {
  KaroExporter* oldExporter = doc->exporter;
  karo_SetDocumentExporter(doc, exporter);
  return oldExporter;
}



KARO_DEF KaroSymbolData* karoGetDocumentSymbolDataMutable(KaroDocument* doc, KaroSymbolId symbolId) {
  return doc->symbolDatas[symbolId];
}
KARO_DEF const KaroSymbolData* karoGetDocumentSymbolDataConst(const KaroDocument* doc, KaroSymbolId symbolId) {
  return doc->symbolDatas[symbolId];
}
KARO_DEF KaroSymbolData* karoReplaceDocumentSymbolData(KaroDocument* doc, KaroSymbolId symbolId, KaroSymbolData* symbolData) {
  KaroSymbolData* oldSymbolData = doc->symbolDatas[symbolId];
  doc->symbolDatas[symbolId] = symbolData;
  return oldSymbolData;
}
KARO_DEF void karoEmptyAllDocumentSymbolDatas(KaroDocument* doc) {
  for(size_t i = 0; i < KARO_DOCUMENT_SYMBOL_COUNT; ++i) {
    naDelete(doc->symbolDatas[i]);
    doc->symbolDatas[i] = karoNewSymbolData();
  }
}



KARO_DEF NABuffer* karoCreateSerializedDocument(const KaroDocument* doc) {
  // Start building up the file buffer
  NABuffer* buf = naCreateBuffer(NA_FALSE);
  naSetBufferNewlineEncoding(buf, NA_NEWLINE_UNIX);
  
  // Create the iterator and write the file and format identifier.
  NABufferIterator iter = naMakeBufferModifier(buf);
    naWriteBufferBytes(&iter, "HUESLIPAPIER", 12);  // Magic number
    naWriteBufferBytes(&iter, "ASC", 3);            // ASCII encoding
    naWriteBufferBytes(&iter, "U", 1);              // Unix line ending \n
    naWriteBufferNewLine(&iter);
    naWriteBufferLineWithFormat(&iter, "Version %d", KARO_DOCUMENT_FORMAT_VERSION);
    
    // Write the document.
    karoCreateSerializedDocument_v4(doc, &iter);
    
  naClearBufferIterator(&iter);
  
  return buf;
}



KARO_DEF void karoDeserializeDocument(KaroDocument* doc, NABuffer* buf, NAList* errorList) {
  NABufferIterator iter = naMakeBufferMutator(buf);

  // Test if the given document is a Karo Graph document at all. Note that
  // the magic number is "HUESLIPAPIER" which was the original name of this
  // application.
  NAByte karoGraphIdentifier[12];
  naReadBufferBytes(&iter, karoGraphIdentifier, 12);
  if(memcmp(karoGraphIdentifier, "HUESLIPAPIER", 12)) {
    naAddListLastMutable(errorList, karoAllocDocumentError(
      naGetBufferLineNumber(&iter),
      KARO_DOCERROR_INVALID_KARO_DOC,
      NA_NULL,
      NA_TRUE));
  }
  
  // Parse the encoding identifier: Binary, Ascii, Little endian, Big endian.
  NAByte endianIdentifier[4];
  NABool binaryFormat;
  naReadBufferBytes(&iter, endianIdentifier, 4);
  if(!memcmp(endianIdentifier, "SUWY", 4)) {
    naSetBufferEndianness(buf, NA_ENDIANNESS_BIG);
    binaryFormat = NA_TRUE;
  }else if(!memcmp(endianIdentifier, "YWUS", 4)) {
    naSetBufferEndianness(buf, NA_ENDIANNESS_LITTLE);
    binaryFormat = NA_TRUE;
  }else if(!memcmp(endianIdentifier, "ASCU", 4)) {
    naSetBufferNewlineEncoding(buf, NA_NEWLINE_UNIX);
    binaryFormat = NA_FALSE;
  }else{
    binaryFormat = NA_FALSE;
    naAddListLastMutable(errorList, karoAllocDocumentError(
      naGetBufferLineNumber(&iter),
      KARO_DOCERROR_INVALID_ENCODING,
      naNewStringWithFormat("%.*s", 4, endianIdentifier),
      NA_TRUE));
  }

  // Read the format version of this document.
  int64 docFormatVersion = KARO_DOCUMENT_FORMAT_VERSION;
  if(binaryFormat) {
    docFormatVersion = (int64)naReadBufferu16(&iter);
  }else{
    NAString* line = naParseBufferLine(&iter, NA_TRUE);
    NABufferIterator lineIter = naMakeBufferAccessor(naGetStringBufferMutable(line));
    naLocateBufferAtStart(&lineIter, 0);

    NAString* token = naParseBufferToken(&lineIter);
    if(!naEqualStringToUTF8CString(token, "Version", NA_FALSE)) {
      naAddListLastMutable(errorList, karoAllocDocumentError(
        naGetBufferLineNumber(&iter),
        KARO_DOCERROR_EXPECTED_TOKEN,
        naNewStringWithFormat("Version"),
        NA_TRUE));
    }else{
      naDelete(token);
      token = naParseBufferToken(&lineIter);
      docFormatVersion = (int64)naParseStringi64(token);
    }
    naClearBufferIterator(&lineIter);
    naDelete(token);
    naDelete(line);
  }

  // Print a warning, if the given version number is higher than this app.
  if(docFormatVersion > KARO_DOCUMENT_FORMAT_VERSION) {
    naAddListLastMutable(errorList, karoAllocDocumentError(
      naGetBufferLineNumber(&iter),
      KARO_DOCERROR_NEWER_VERSION,
      NA_NULL,
      NA_FALSE));
  }

  // Start reading the document based on its version.
  switch(docFormatVersion) {
  case 1:   karoReadDocV1FromBuffer(doc, &iter, errorList); break;
  case 2:   karoReadDocV2FromBuffer(doc, &iter, errorList); break;
  case 3:   karoReadDocV3FromBuffer(doc, &iter, errorList); break;
  default:  karoReadDocV4FromBuffer(doc, &iter, docFormatVersion, errorList); break;
  }

  naClearBufferIterator(&iter);
}



KARO_DEF const NAUTF8Char* karoGetDocumentUrl(const KaroDocument* doc) {
  return doc->url ? naGetStringUTF8Pointer(doc->url) : NA_NULL;
}



KARO_DEF const NAUTF8Char* karoGetDocumentBaseName(const KaroDocument* doc) {
  return naGetStringUTF8Pointer(doc->baseName);
}

KARO_DEF void karoSetDocumentUrl(KaroDocument* doc, const NAUTF8Char* url) {
  if(doc->url) {
    naDelete(doc->url);
    doc->url = NA_NULL;
  }

  if(url) {
    naDelete(doc->baseName);
    doc->url = naNewStringWithFormat("%s", url);
    doc->baseName = naNewStringWithBaseNameOfUrl(doc->url);
  }

  naPublish(doc, karoGetDocumentTopic(), urlChanged, NA_NULL);
}




KARO_DEF NASize karoGetDocumentPrintableArea(const KaroDocument* doc, NASize pageBounds) {
  const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
  KaroGridType gridType = karoGetCanvasGridType(canvas);
  KaroRasterAspect aspect = karoGetCanvasRasterAspect(canvas);
  double gridSpacing = karoGetCanvasGridSpacing(canvas);
  NASize hakaSize = karoGetRasterAspectHakaSize(aspect, gridSpacing);
  
  NASizei64 integerSize = naMakeSizei64(
    (int64)(naRound(pageBounds.width) / hakaSize.width),
    (int64)(naRound(pageBounds.height) / hakaSize.height));
    
  switch(gridType) {
  case KARO_GRID_TYPE_RECTANGLES:
    integerSize.width = integerSize.width - integerSize.width % 2;
    integerSize.height = integerSize.height - integerSize.height % 2;
    break;
  case KARO_GRID_TYPE_COMBS:
    if(aspect == KARO_RASTER_ASPECT_PORTRAIT) {
      integerSize.width = integerSize.width - integerSize.width % 6;
      integerSize.height = integerSize.height - integerSize.height % 2;
    }else{
      integerSize.width = integerSize.width - integerSize.width % 2;
      integerSize.height = integerSize.height - integerSize.height % 6;
    }
    break;
  case KARO_GRID_TYPE_DIAMONDS:
    integerSize.width = integerSize.width - integerSize.width % 2;
    integerSize.height = integerSize.height - integerSize.height % 2;
    break;
  case KARO_GRID_TYPE_TRIANGLES:
    integerSize.width = integerSize.width - integerSize.width % 2;
    integerSize.height = integerSize.height - integerSize.height % 2;
    break;
  case KARO_GRID_TYPE_DOTS:
    integerSize.width = integerSize.width - integerSize.width % 2;
    integerSize.height = integerSize.height - integerSize.height % 2;
    break;
  case KARO_GRID_TYPE_CHECKERS:
    integerSize.width = integerSize.width - integerSize.width % 1;
    integerSize.height = integerSize.height - integerSize.height % 1;
    break;
  default:
    break;
  }
  
  return naMakeSize(
    integerSize.width * hakaSize.width,
    integerSize.height * hakaSize.height);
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
