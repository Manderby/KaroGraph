
#include "NAUtility/NAMemory.h"

#include "../../Application/KaroApplication.h"
#include "../../Business/KaroSymbolData.h"
#include "../../Presentation/OutputContexts/KaroOutputContext.h"
#include "../../Presentation/KaroImageSet.h"
#include "KaroAsset.h"
#include "KaroAssetIds.h"



KARO_HDEF KaroSymbolData* karo_NewSymbolDataWithAssetCursor(KaroCursorId id) {
  KaroSymbolData* symbolData = karoNewSymbolData();

  switch(id) {
  case KARO_CURSOR_CROSSHAIR:
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( 0,  8), naMakePos( 0,  4), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( 0, -8), naMakePos( 0, -4), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( 8,  0), naMakePos( 4,  0), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-8,  0), naMakePos(-4,  0), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_RECT(naMakeBorder2D(-1, 1, -1, 1), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_WHITE));

    KARO_ADD_SYMB_PRIM_LINE(naMakePos( 0,  8), naMakePos( 0,  4), 1, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( 0, -8), naMakePos( 0, -4), 1, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( 8,  0), naMakePos( 4,  0), 1, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-8,  0), naMakePos(-4,  0), 1, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_RECT(naMakeBorder2D(-.5, .5, -.5, .5), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_BLACK));
    break;
  case KARO_CURSOR_DEFAULT:
    break;
  case KARO_CURSOR_HAND:
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos(0.48528137423857, -5), 6, -135, -90, 2, KARO_COLOR_WHITE, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE    (naMakePos( -10,  -3), naMakePos(-4, -9), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos(  -8,  -3),   2,  45, 180, 2, KARO_COLOR_WHITE, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE    (naMakePos(-6.414213562373095, -1.585786437626905), naMakePos(-4, -4), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_LINE    (naMakePos(  -4, 8.5), naMakePos(-4, -4), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos(-2.5, 8.5), 1.5,   0, 180, 2, KARO_COLOR_WHITE, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE    (naMakePos(  -1, 9.5), naMakePos(-1,  0), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos( 0.5, 9.5), 1.5,   0, 180, 2, KARO_COLOR_WHITE, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE    (naMakePos(   2, 9.5), naMakePos( 2,  0), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos( 3.5, 7.5), 1.5,   0, 180, 2, KARO_COLOR_WHITE, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE    (naMakePos(   5, 7.5), naMakePos( 5,  0), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos( 6.5, 4.5), 1.5,   0, 180, 2, KARO_COLOR_WHITE, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE    (naMakePos(   8, 4.5), naMakePos( 8, -5), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos(   2,  -5),   6, -90,   0, 2, KARO_COLOR_WHITE, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE    (naMakePos(0.48528137423857, -11), naMakePos(2, -11), 2, KARO_COLOR_WHITE));

    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos(0.48528137423857, -5), 6, -135, -90, 1, KARO_COLOR_BLACK, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE    (naMakePos( -10,  -3), naMakePos(-4, -9), 1, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos(  -8,  -3),   2,  45, 180, 1, KARO_COLOR_BLACK, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE    (naMakePos(-6.414213562373095, -1.585786437626905), naMakePos(-4, -4), 1, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_LINE    (naMakePos(  -4, 8.5), naMakePos(-4, -4), 1, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos(-2.5, 8.5), 1.5,   0, 180, 1, KARO_COLOR_BLACK, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE    (naMakePos(  -1, 9.5), naMakePos(-1,  0), 1, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos( 0.5, 9.5), 1.5,   0, 180, 1, KARO_COLOR_BLACK, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE    (naMakePos(   2, 9.5), naMakePos( 2,  0), 1, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos( 3.5, 7.5), 1.5,   0, 180, 1, KARO_COLOR_BLACK, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE    (naMakePos(   5, 7.5), naMakePos( 5,  0), 1, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos( 6.5, 4.5), 1.5,   0, 180, 1, KARO_COLOR_BLACK, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE    (naMakePos(   8, 4.5), naMakePos( 8, -5), 1, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos(   2,  -5),   6, -90,   0, 1, KARO_COLOR_BLACK, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE    (naMakePos(0.48528137423857, -11), naMakePos(2, -11), 1, KARO_COLOR_BLACK));
    break;

// Pipette
//Line -7 -5 0.5 2.5 1 fg
//Line -5 -7 2.5 0.5 1 fg
//Line 0 3.5 3 6.5 1 fg
//Line 3.5 0 6.5 3 1 fg
//Line 3.5 0 0 3.5 1 fg
//Circle 4.97487373 4.97487373 2.47487373 315 135 1 fg no
//Line -7.5 -7 -7 -5 1 fg
//Line -7 -7.5 -5 -7 1 fg
//Line -8 -8 -7 -7 1.5 fg
//Line -5 -3 -1 -3 1 fg

  case KARO_CURSOR_RECTANGLE:
    KARO_ADD_SYMB_PRIM_RECT(naMakeBorder2D(-8, 8, -8, 8), 2, KARO_COLOR_WHITE, KARO_COLOR_TRANSPARENT));
    
    KARO_ADD_SYMB_PRIM_RECT(naMakeBorder2D(-8, 8, -8, 8), 1, KARO_COLOR_BLACK, KARO_COLOR_TRANSPARENT));
    break;
  case KARO_CURSOR_TEXT:
    KARO_ADD_SYMB_PRIM_LINE(naMakePos( 0, -6), naMakePos(0,  6), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-3, -3), naMakePos(3, -3), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-2, -6), naMakePos(2, -6), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-2,  6), naMakePos(2,  6), 2, KARO_COLOR_WHITE));

    KARO_ADD_SYMB_PRIM_LINE(naMakePos( 0, -6), naMakePos(0,  6), 1, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-3, -3), naMakePos(3, -3), 1, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-2, -6), naMakePos(2, -6), 1, KARO_COLOR_BLACK));
    KARO_ADD_SYMB_PRIM_LINE(naMakePos(-2,  6), naMakePos(2,  6), 1, KARO_COLOR_BLACK));
    break;
//  case KARO_CURSOR_DRAG:
//    KARO_ADD_SYMB_PRIM_TRIANGLE(naMakePos(-.5, -.5), naMakePos(12.5,  -5.5), naMakePos(7, -7), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_WHITE, NA_FALSE, NA_FALSE, NA_FALSE));
//    KARO_ADD_SYMB_PRIM_TRIANGLE(naMakePos(-.5, -.5), naMakePos( 5.5, -12.5), naMakePos(7, -7), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_WHITE, NA_FALSE, NA_FALSE, NA_FALSE));
//
//    KARO_ADD_SYMB_PRIM_TRIANGLE(naMakePos(0, 0), naMakePos(12,  -5), naMakePos(7, -7), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_BLACK, NA_FALSE, NA_FALSE, NA_FALSE));
//    KARO_ADD_SYMB_PRIM_TRIANGLE(naMakePos(0, 0), naMakePos( 5, -12), naMakePos(7, -7), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_BLACK, NA_FALSE, NA_FALSE, NA_FALSE));
//    break;
  default:
    #ifndef NDEBUG
      karoError("enumeration not handeled here.");
    #endif
    break;
  }
  
  return symbolData;
}



KARO_HDEF NAImageSet* karo_CreateCursorImageSet(KaroCursorId id, double factor) {
  KaroSymbolData* symbolData = karo_NewSymbolDataWithAssetCursor(id);
  
  NASizes canvasSize1x = naMakeSizes(
    (size_t)((double)KARO_TOOLS_BUTTON_BASE),
    (size_t)((double)KARO_TOOLS_BUTTON_BASE));

  // The projection shifts the drawing towards the bottom left. This is
  // because the buttons are 1 pt smaller in width such that they have an odd
  // number of points.
  NARect projectionRect = naMakeRect(
    naMakePos(
      -((double)KARO_TOOLS_BUTTON_BASE * .5 + .5),
      -((double)KARO_TOOLS_BUTTON_BASE * .5 + .5)),
    naMakeSize(
      KARO_TOOLS_BUTTON_BASE,
      KARO_TOOLS_BUTTON_BASE));

  NAImage* symbolImage = karoCreateSymbolDataImage(
    symbolData,
    factor,
    KARO_TOOLS_SIZE_MEDIUM,
    projectionRect);
  naDelete(symbolData);
  
  NAImageSet* imageSet = naCreateImageSet(
    symbolImage,
    canvasSize1x,
    NA_BLEND_ZERO);
  
  naRelease(symbolImage);
  
  return imageSet;
}



KARO_DEF void karoStartupCursorImages(NAImageSet** imageSets, NACursorImage** cursorImages, double factor) {
  for(size_t i = 0; i < KARO_CURSOR_COUNT; ++i) {
    imageSets[i] = karo_CreateCursorImageSet((KaroCursorId)i, factor);
  }

  cursorImages[KARO_CURSOR_DEFAULT] = NA_NULL;
  cursorImages[KARO_CURSOR_HAND] = naAllocCursorImage(
    imageSets[KARO_CURSOR_HAND],
    naMakePos(
      (double)KARO_TOOLS_BUTTON_BASE * .5 - .5,
      (double)KARO_TOOLS_BUTTON_BASE * .5 - .5),
    1.);
  cursorImages[KARO_CURSOR_CROSSHAIR] = naAllocCursorImage(
    imageSets[KARO_CURSOR_CROSSHAIR],
    naMakePos(
      (double)KARO_TOOLS_BUTTON_BASE * .5 - .5,
      (double)KARO_TOOLS_BUTTON_BASE * .5 - .5),
    1.);
  cursorImages[KARO_CURSOR_RECTANGLE] = naAllocCursorImage(
    imageSets[KARO_CURSOR_RECTANGLE],
    naMakePos(
      (double)KARO_TOOLS_BUTTON_BASE * .5 - .5,
      (double)KARO_TOOLS_BUTTON_BASE * .5 - .5),
    1.);
  cursorImages[KARO_CURSOR_TEXT] = naAllocCursorImage(
    imageSets[KARO_CURSOR_TEXT],
    naMakePos(
      (double)KARO_TOOLS_BUTTON_BASE * .5 - .5,
      (double)KARO_TOOLS_BUTTON_BASE * .5 - .5 + 3.),
    1.);
//  cursorImages[KARO_CURSOR_DRAG] = naAllocCursorImage(
//    imageSets[KARO_CURSOR_DRAG],
//    naMakePos(15.5, 15.5),
//    1.);
}



KARO_DEF void karoShutdownCursorImages(NAImageSet** imageSets, NACursorImage** cursorImages) {
  for(size_t i = 0; i < KARO_CURSOR_COUNT; ++i) {
    if(cursorImages[i]) {naDeallocCursorImage(cursorImages[i]);}
    naRelease(imageSets[i]);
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
