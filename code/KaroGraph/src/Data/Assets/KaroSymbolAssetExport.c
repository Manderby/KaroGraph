
#include "NAUtility/NAMemory.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroPreferences.h"
#include "../../Business/KaroSymbolData.h"
#include "../../Presentation/OutputContexts/KaroOutputContext.h"
#include "../../Presentation/KaroImageSet.h"
#include "../../Presentation/KaroUIMetrics.h"
#include "KaroAsset.h"
#include "KaroAssetIds.h"



KARO_HDEF KaroSymbolData* karo_NewSymbolDataWithAssetExport(KaroExportAssetId id) {
  KaroSymbolData* symbolData = karoNewSymbolData();

  switch(id) {
  case KARO_EXPORT_ASSET_TXT:
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-7.5, -4.5), naMakePos(-7.5, 4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -10,  4.5), naMakePos(  -5, 4.5), 2, KARO_COLOR_FOREGROUND));

    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-2.5, -4.5), naMakePos( 2.5, 4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( 2.5, -4.5), naMakePos(-2.5, 4.5), 2, KARO_COLOR_FOREGROUND));

    KARO_ADD_SYMB_PRIM_LINE(naMakePos( 7.5, -4.5), naMakePos( 7.5, 4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(   5,  4.5), naMakePos(  10, 4.5), 2, KARO_COLOR_FOREGROUND));
    break;
  case KARO_EXPORT_ASSET_EPS:
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -9.5, -4.5), naMakePos(-9.5,  4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -9.5,  4.5), naMakePos(-5.5,  4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -9.5,   .5), naMakePos(-6.5,   .5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -9.5, -4.5), naMakePos(-5.5, -4.5), 2, KARO_COLOR_FOREGROUND));

    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -2.5,   .5), naMakePos(  .5, .5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( .5,  2.5), 2, -90, 90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -2.5,  4.5), naMakePos(  .5, 4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -2.5, -4.5), naMakePos(-2.5, 4.5), 2, KARO_COLOR_FOREGROUND));

    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  7,  1.5),   3,  50,  90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  7,  2.5),   2,  90, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  7,   -2), 2.5, -90,  90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  7, -1.5),   3, 210, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    break;
  case KARO_EXPORT_ASSET_SVG:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -7,  1.5),   3,  50,  90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -7,  2.5),   2,  90, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -7,   -2), 2.5, -90,  90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -7, -1.5),   3, 210, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));

    KARO_ADD_SYMB_PRIM_LINE(naMakePos( 2.5,  4.5), naMakePos(   0, -4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-2.5,  4.5), naMakePos(   0, -4.5), 2, KARO_COLOR_FOREGROUND));

    KARO_ADD_SYMB_PRIM_LINE(naMakePos(   9,  4.5), naMakePos( 7.5,  4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(7.5, 1.5), 3,  90, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( 4.5, -1.5), naMakePos( 4.5,  1.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(7.5, -1.5), 3, 180, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( 7.5, -4.5), naMakePos( 9.5, -4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( 9.5, -4.5), naMakePos( 9.5,   .5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( 8.5,   .5), naMakePos( 9.5,   .5), 2, KARO_COLOR_FOREGROUND));
    break;
  case KARO_EXPORT_ASSET_PDF:
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-10.5,  0.5), naMakePos( -7.5,  0.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-7.5, 2.5), 2, -90, 90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-10.5,  4.5), naMakePos( -7.5,  4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-10.5, -4.5), naMakePos(-10.5,  4.5), 2, KARO_COLOR_FOREGROUND));

    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-.5, -1.5), 3, -90,  0, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-.5,  1.5), 3,   0, 90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -2.5, -4.5), naMakePos( -2.5,  4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(  2.5, -1.5), naMakePos(  2.5,  1.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -2.5,  4.5), naMakePos(  -.5,  4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -2.5, -4.5), naMakePos(  -.5, -4.5), 2, KARO_COLOR_FOREGROUND));

    KARO_ADD_SYMB_PRIM_LINE(naMakePos(  5.5, -4.5), naMakePos(  5.5,  4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(  5.5,  4.5), naMakePos(  9.5,  4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(  5.5,   .5), naMakePos(  7.5,   .5), 2, KARO_COLOR_FOREGROUND));
    break;
  case KARO_EXPORT_ASSET_PRINT:
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-12,  5), naMakePos( 12,  5), 1, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-12,  5), naMakePos(-12, -5), 1, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-12, -5), naMakePos( -9, -5), 1, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( 12,  5), naMakePos( 12, -5), 1, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( 12, -5), naMakePos(  9, -5), 1, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_RECT(naMakeBorder2D(-9, 9, 5, 11), 1, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_RECT(naMakeBorder2D(7.5, 9.5, 0.5, 1.5), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-10, -3), naMakePos( 10, -3), 1, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -9, -3), naMakePos( -9,-11), 1, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(  9, -3), naMakePos(  9,-11), 1, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -9,-11), naMakePos(  9,-11), 1, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -7, -8), naMakePos(  7, -8), 1, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -7, -5), naMakePos(  7, -5), 1, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -7, -3), naMakePos(  7, -3), 1, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -6, -9), naMakePos( -6, -3), 1, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -3, -9), naMakePos( -3, -3), 1, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(  0, -9), naMakePos(  0, -3), 1, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(  3, -9), naMakePos(  3, -3), 1, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(  6, -9), naMakePos(  6, -3), 1, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-10, -3), naMakePos( 10, -3), 1, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( -9, -3), naMakePos( -9,-11), 1, KARO_COLOR_FOREGROUND));
    break;
  default:
    #ifndef NDEBUG
      karoError("enumeration not handeled here.");
    #endif
    break;
  }
  
  return symbolData;
}



KARO_HDEF NAImage* karo_CreateImageWithExportSymbolAsset(KaroExportAssetId id, double factor) {
  KaroSymbolData* symbolData = karo_NewSymbolDataWithAssetExport(id);

  // The projection shifts the drawing towards the bottom left. This is
  // because the buttons are 1 pt smaller in width such that they have an odd
  // number of points.
  NARect projectionRect = naMakeRect(
    naMakePos(
      -(double)(KARO_TOOLS_BUTTON_BASE / 2) + .5,
      -(double)(KARO_TOOLS_BUTTON_BASE / 2) + .5),
    naMakeSize(
      (double)KARO_TOOLS_BUTTON_BASE,
      (double)KARO_TOOLS_BUTTON_BASE));

  NAImage* symbolImage = karoCreateSymbolDataImage(
    symbolData,
    factor,
    KARO_TOOLS_SIZE_MEDIUM,
    projectionRect);
  naDelete(symbolData);
  return symbolImage;
}



KARO_DEF void karoStartupExportImageSets(NAImageSet** imageSets, NAImageSet** imageSetsSelected, double factor) {
  for(size_t i = 0; i < KARO_EXPORT_ASSET_COUNT; ++i) {
    NAImage* symbolImage = karo_CreateImageWithExportSymbolAsset(
      (KaroExportAssetId)i,
      factor);
    imageSets[i] = karoCreateImageSetWithButtonImage(
      symbolImage,
      KARO_TOOLS_SIZE_MEDIUM);
    imageSetsSelected[i] = karoCreateImageSetWithSelectedButtonImage(
      symbolImage,
      KARO_TOOLS_SIZE_MEDIUM);
    naRelease(symbolImage);
  }
}



KARO_DEF void karoShutdownExportImageSets(NAImageSet** imageSets, NAImageSet** imageSetsSelected) {
  for(size_t i = 0; i < KARO_EXPORT_ASSET_COUNT; ++i) {
    if(imageSets[i]) {naRelease(imageSets[i]);}
    if(imageSetsSelected[i]) {naRelease(imageSetsSelected[i]);}
  }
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
