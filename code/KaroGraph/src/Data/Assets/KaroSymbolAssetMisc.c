
#include "NAVisual/NAImage.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroPreferences.h"
#include "../../Business/KaroSymbolData.h"
#include "../../Presentation/KaroUIMetrics.h"
#include "KaroAsset.h"
#include "KaroAssetIds.h"



KARO_HDEF KaroSymbolData* karo_NewSymbolDataWithAssetMisc(KaroMiscAssetId id, KaroToolsSize toolsSize) {
  KaroSymbolData* symbolData = karoNewSymbolData();

  NASizes size1x = karoGetUIMetricButtonSize(toolsSize);
  double x = size1x.width / 2.;
  
  switch(id) {
  case KARO_MISC_ASSET_MASK:
    KARO_ADD_SYMB_PRIM_RECT(naMakeBorder2D(-x+3.5, x-3.5, -x+3.5, x-3.5), 4, KARO_COLOR_BLACK, KARO_COLOR_BLACK));
    break;
  case KARO_MISC_ASSET_THIN_BORDER:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-x+3, -x+1), naMakePos( x-3, -x+1), 1, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( x-3, -x+3), 2, -90,   0, 1, KARO_COLOR_BLACK, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( x-1, -x+3), naMakePos( x-1,  x-3), 1, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( x-3,  x-3), 2,   0,  90, 1, KARO_COLOR_BLACK, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( x-3,  x-1), naMakePos(-x+3,  x-1), 1, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-x+3,  x-3), 2,  90, 180, 1, KARO_COLOR_BLACK, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-x+1,  x-3), naMakePos(-x+1, -x+3), 1, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-x+3, -x+3), 2, 180, 270, 1, KARO_COLOR_BLACK, KARO_COLOR_TRANSPARENT));
    break;
  case KARO_MISC_ASSET_INNER_BORDER:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-x+3.5, -x+2.5), naMakePos( x-3.5, -x+2.5), 2, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( x-3.5, -x+3.5), 1, -90,   0, 2, KARO_COLOR_BLACK, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( x-2.5, -x+3.5), naMakePos( x-2.5,  x-3.5), 2, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( x-3.5,  x-3.5), 1,   0,  90, 2, KARO_COLOR_BLACK, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( x-3.5,  x-2.5), naMakePos(-x+3.5,  x-2.5), 2, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-x+3.5,  x-3.5), 1,  90, 180, 2, KARO_COLOR_BLACK, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-x+2.5,  x-3.5), naMakePos(-x+2.5, -x+3.5), 2, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-x+3.5, -x+3.5), 1, 180, 270, 2, KARO_COLOR_BLACK, KARO_COLOR_TRANSPARENT));
    break;
  case KARO_MISC_ASSET_OUTER_BORDER:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-x+3.5, -x+1.5), naMakePos( x-3.5, -x+1.5), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( x-3.5, -x+3.5), 2, -90,   0, 2, KARO_COLOR_WHITE, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( x-1.5, -x+3.5), naMakePos( x-1.5,  x-3.5), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( x-3.5,  x-3.5), 2,   0,  90, 2, KARO_COLOR_WHITE, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( x-3.5,  x-1.5), naMakePos(-x+3.5,  x-1.5), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-x+3.5,  x-3.5), 2,  90, 180, 2, KARO_COLOR_WHITE, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-x+1.5,  x-3.5), naMakePos(-x+1.5, -x+3.5), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-x+3.5, -x+3.5), 2, 180, 270, 2, KARO_COLOR_WHITE, KARO_COLOR_TRANSPARENT));
    break;
  case KARO_MISC_ASSET_NO_CONTENT:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(0, 0), 7, 0, 0, 1, KARO_COLOR_NO_CONTENT, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-7, -7), naMakePos(7, 7), 1, KARO_COLOR_NO_CONTENT));
    break;
  default:
    #ifndef NDEBUG
      karoError("enumeration not handeled here.");
    #endif
    break;
  }
  
  return symbolData;
}



KARO_DEF void karoStartupMiscImages(NAImage** images, double factor, KaroToolsSize toolsSize) {
  NASizes canvasSize1x = karoGetUIMetricButtonSize(toolsSize);

  NARect projectionRectPP = naMakeRect(
    naMakePos(
      -(double)(canvasSize1x.width / 2) + .5,
      -(double)(canvasSize1x.height / 2) + .5),
    naMakeSize(
      (double)canvasSize1x.width,
      (double)canvasSize1x.height));

  // The projection shifts the drawing towards the bottom left. This is
  // because the buttons are 1 pt smaller in width such that they have an odd
  // number of points.
  NARect projectionRectSymbol = naMakeRect(
    naMakePos(
      -(double)(KARO_TOOLS_BUTTON_BASE / 2) + .5,
      -(double)(KARO_TOOLS_BUTTON_BASE / 2) + .5),
    naMakeSize(
      (double)KARO_TOOLS_BUTTON_BASE,
      (double)KARO_TOOLS_BUTTON_BASE));

  for(size_t i = 0; i < KARO_MISC_ASSET_COUNT; ++i) {
    KaroSymbolData* symbolData = karo_NewSymbolDataWithAssetMisc((KaroMiscAssetId)i, toolsSize);
    images[i] = karoCreateSymbolDataImage(
      symbolData,
      factor,
      toolsSize,
      (i == KARO_MISC_ASSET_NO_CONTENT) ? projectionRectSymbol : projectionRectPP);
    naDelete(symbolData);
  }
}



KARO_DEF void karoShutdownMiscImages(NAImage** images) {
  for(size_t i = 0; i < KARO_MISC_ASSET_COUNT; ++i) {
    if(images[i]) {naRelease(images[i]);}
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
