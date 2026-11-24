
#ifndef KARO_ASSET_INCLUDED
#define KARO_ASSET_INCLUDED

#include "NAApp/NAMouse.h"

#include "../../Application/KaroCommon.h"
#include "../../Business/Symbols/KaroPrimitiveCircle.h"
#include "../../Business/Symbols/KaroPrimitiveLine.h"
#include "../../Business/Symbols/KaroPrimitiveRect.h"
#include "../../Business/Symbols/KaroPrimitiveTriangle.h"
#include "../../Presentation/KaroColorIds.h"
#include "KaroAssetIds.h"

KARO_PROTOTYPE(NAImage);
KARO_PROTOTYPE(NAImageSet);
KARO_PROTOTYPE(KaroSymbol);
KARO_PROTOTYPE(KaroSymbolData);



KARO_API void karoStartupFontSymbols     (KaroSymbolData** symbolData);
KARO_API void karoShutdownFontSymbols    (KaroSymbolData** symbolData);
KARO_API void karoStartupCursorImages    (NAImageSet** imageSets, NACursorImage** cursorImages, double factor);
KARO_API void karoShutdownCursorImages   (NAImageSet** imageSets, NACursorImage** cursorImages);
KARO_API void karoStartupMiscImages      (NAImage** images, double factor, KaroToolsSize toolsSize);
KARO_API void karoShutdownMiscImages     (NAImage** images);
KARO_API void karoStartupColorImageSets  (NAImageSet** imageSets, NAImageSet** imageSetsSelected, double factor);
KARO_API void karoShutdownColorImageSets (NAImageSet** imageSets, NAImageSet** imageSetsSelected);
KARO_API void karoStartupGridImageSets   (NAImageSet** imageSets, NAImageSet** imageSetsSelected, double factor);
KARO_API void karoShutdownGridImageSets  (NAImageSet** imageSets, NAImageSet** imageSetsSelected);
KARO_API void karoStartupExportImageSets (NAImageSet** imageSets, NAImageSet** imageSetsSelected, double factor);
KARO_API void karoShutdownExportImageSets(NAImageSet** imageSets, NAImageSet** imageSetsSelected);
KARO_API void karoStartupToolImageSets   (NAImageSet** imageSets, NAImageSet** imageSetsSelected, double factor);
KARO_API void karoShutdownToolImageSets  (NAImageSet** imageSets, NAImageSet** imageSetsSelected);



KARO_API KaroSymbolData* karoNewSymbolDataWithDocAsset(
  KaroDocAssetld id);
KARO_API const NAImage* karoGetMiscImage(
  KaroMiscAssetId id,
  KaroToolsSize toolsSize);
KARO_API const NAImageSet* karoGetToolImageSet(
  KaroToolAssetId id,
  NABool selected);
KARO_API const NAImageSet* karoGetExportImageSet(
  KaroExportAssetId id,
  NABool selected);



KARO_PROTOTYPE(KaroSymbol);

#define KARO_ADD_SYMB_PRIM_LINE     karoAddSymbolDataPrimitive(symbolData, (KaroPrimitive*)karoNewLinePrimitive
#define KARO_ADD_SYMB_PRIM_CIRCLE   karoAddSymbolDataPrimitive(symbolData, (KaroPrimitive*)karoNewCirclePrimitive
#define KARO_ADD_SYMB_PRIM_RECT     karoAddSymbolDataPrimitive(symbolData, (KaroPrimitive*)karoNewRectPrimitive
#define KARO_ADD_SYMB_PRIM_TRIANGLE karoAddSymbolDataPrimitive(symbolData, (KaroPrimitive*)karoNewTrianglePrimitive




#endif // KARO_ASSET_INCLUDED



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
