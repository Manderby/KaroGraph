
#ifndef KARO_SYMBOL_DATA_INCLUDED
#define KARO_SYMBOL_DATA_INCLUDED

#include "../Application/KaroCommon.h"

KARO_PROTOTYPE(NAImage);
KARO_PROTOTYPE(NAString);
KARO_PROTOTYPE(KaroOutputContext);
KARO_PROTOTYPE(KaroPrimitive);



typedef struct KaroSymbolData KaroSymbolData;



// Create a new exporter struct.
KARO_API KaroSymbolData* karoNewSymbolData(void);
KARO_API KaroSymbolData* karoNewSymbolDataWithData(const KaroSymbolData* symbolData);

// Getting and setting symbol strings
KARO_API const NAUTF8Char* karoGetSymbolDataName(const KaroSymbolData* symbolData);
KARO_API void karoSetSymbolDataName(KaroSymbolData* symbolData, const NAUTF8Char* name);
KARO_API const NAString* karoGetSymbolDataCode(const KaroSymbolData* symbolData);
KARO_API void karoSetSymbolDataCode(KaroSymbolData* symbolData, const NAUTF8Char* code);

// Getting and setting other symbol fields
KARO_API NAUTF8Char karoGetSymbolDataAscii(const KaroSymbolData* symbolData);
KARO_API void karoSetSymbolDataAscii(KaroSymbolData* symbolData, NAUTF8Char ascii);
KARO_API NABool karoGetSymbolDataLarge(const KaroSymbolData* symbolData);
KARO_API void karoSetSymbolDataLarge(KaroSymbolData* symbolData, NABool large);
KARO_API NABool karoGetSymbolDataInvertBlack(const KaroSymbolData* symbolData);
KARO_API void karoSetSymbolDataInvertBlack(KaroSymbolData* symbolData, NABool invertBlack);

// Primitives. Check if any available, add some and make code out of it.
KARO_API NABool karoIsSymbolDataEmpty(const KaroSymbolData* symbolData);
KARO_API void karoAddSymbolDataPrimitive(KaroSymbolData* symbolData, KaroPrimitive* prim);
KARO_API void karoMakeSymbolDataCode(KaroSymbolData* symbolData);

// Getting drawings of the symbol.
KARO_API void karoDrawSymbolDataNonAscii(const KaroSymbolData* symbolData, KaroOutputContext* context);
KARO_API void karoDrawSymbolData(const KaroSymbolData* symbolData, KaroOutputContext* context, NABool isASCII);

// Allocates an image with the given symbol or symbol asset
KARO_API NAImage* karoCreateSymbolDataImage(
  const KaroSymbolData* symbolData,
  double factor,
  KaroToolsSize toolsSize,
  NARect projectionRect);

#endif // KARO_SYMBOL_DATA_INCLUDED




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
