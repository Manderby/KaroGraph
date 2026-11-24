
#ifndef KARO_DOCUMENT_INCLUDED
#define KARO_DOCUMENT_INCLUDED

#include "../Application/KaroCommon.h"
#include "../Data/KaroDocumentFormatV1.h"
#include "../Data/KaroDocumentFormatV2.h"
#include "../Data/KaroDocumentFormatV3.h"
#include "../Data/KaroDocumentFormatV4.h"

KARO_PROTOTYPE(NABuffer);
KARO_PROTOTYPE(NAList);
KARO_PROTOTYPE(KaroCanvas);
KARO_PROTOTYPE(KaroCellData);
KARO_PROTOTYPE(KaroExporter);
KARO_PROTOTYPE(KaroLayer);
KARO_PROTOTYPE(KaroSubLayer);
KARO_PROTOTYPE(KaroSymbol);
KARO_PROTOTYPE(KaroSymbolData);



typedef enum {
  canvasChanged,
  exporterChanged,
  symbolChanged,
  urlChanged,
  DOCUMENT_SIGNALS_COUNT
} KaroDocumentSignal;

size_t karoGetDocumentTopic(void);



#define KARO_DOCUMENT_FORMAT_VERSION 5

typedef struct KaroDocument KaroDocument;



// Allocating and deallocating documents
KARO_API KaroDocument* karoAllocDocument(const NAUTF8Char* baseName);
KARO_API void karoDeallocDocument(KaroDocument* doc);

// Accessing parts of the content
KARO_API const KaroSubLayer* karoGetDocumentContentConst(const KaroDocument* doc);
KARO_API KaroSubLayer* karoGetDocumentContentMutable(KaroDocument* doc);
KARO_API KaroCellData karoGetDocumentCellData(const KaroDocument* doc, NAPosi64 pos);
KARO_API NASize karoGetDocumentPrintableArea(const KaroDocument* doc, NASize pageBounds);

// Getting and setting the canvas. Replace will not delete the old canvas but
// return it.
KARO_API const KaroCanvas* karoGetDocumentCanvas(const KaroDocument* doc);
KARO_API void karoSetDocumentCanvas(KaroDocument* doc, KaroCanvas* canvas);
KARO_API KaroCanvas* karoReplaceDocumentCanvas(KaroDocument* doc, KaroCanvas* canvas);

// Getting and setting the exporter. Replace will not delete the old exporter
// but return it.
KARO_API const KaroExporter* karoGetDocumentExporter(const KaroDocument* doc);
KARO_API void karoSetDocumentExporter(KaroDocument* doc, KaroExporter* exporter);
KARO_API KaroExporter* karoReplaceDocumentExporter(KaroDocument* doc, KaroExporter* exporter);

// Accessing and replacing the symbolData
KARO_API KaroSymbolData* karoGetDocumentSymbolDataMutable(KaroDocument* doc, KaroSymbolId symbolId);
KARO_API const KaroSymbolData* karoGetDocumentSymbolDataConst(const KaroDocument* doc, KaroSymbolId symbolId);
KARO_API KaroSymbolData* karoReplaceDocumentSymbolData(KaroDocument* doc, KaroSymbolId symbolId, KaroSymbolData* symbolData);
KARO_API void karoEmptyAllDocumentSymbolDatas(KaroDocument* doc);

// Serialization and deserialization
KARO_API NABuffer* karoCreateSerializedDocument(const KaroDocument* doc);
KARO_API void karoDeserializeDocument(KaroDocument* doc, NABuffer* buf, NAList* errorList);
KARO_API const NAUTF8Char* karoGetDocumentUrl(const KaroDocument* doc);
KARO_API const NAUTF8Char* karoGetDocumentBaseName(const KaroDocument* doc);
KARO_API void karoSetDocumentUrl(KaroDocument* doc, const NAUTF8Char* url);

#endif // KARO_DOCUMENT_INCLUDED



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
