
#ifndef KARO_CANVAS_INCLUDED
#define KARO_CANVAS_INCLUDED

#include "../Application/KaroCommon.h"
#include "../Application/KaroMath.h"

KARO_PROTOTYPE(KaroOutputContext);



typedef struct KaroCanvas KaroCanvas;

// Creates a new canvas with the given aspect and grid type.
KARO_API KaroCanvas* karoNewCanvas(
  KaroRasterAspect aspect,
  KaroGridType gridType);
KARO_API KaroCanvas* karoNewCanvasWithCanvas(
  const KaroCanvas* canvas);

KARO_API NABool karoEqualCanvas(
  const KaroCanvas* canvas1,
  const KaroCanvas* canvas2);

// Get and set aspect and type of a canvas.
// The setters return false if the setting did not change.
KARO_API KaroRasterAspect karoGetCanvasRasterAspect(
  const KaroCanvas* canvas);
KARO_API KaroGridType karoGetCanvasGridType(
  const KaroCanvas* canvas);
KARO_API NABool karoSetCanvasAspect(
  KaroCanvas* canvas,
  KaroRasterAspect aspect);
KARO_API NABool karoSetCanvasGridType(
  KaroCanvas* canvas,
  KaroGridType gridType);

// Get and set properties of the main lines
KARO_API NABool karoGetCanvasGridSubdivisionsVisible(
  const KaroCanvas* canvas);
KARO_API void karoSetCanvasGridSubdivisionsVisible(
  KaroCanvas* canvas,
  NABool visible);
KARO_API size_t karoGetCanvasGridSubDivisionsCount(
  const KaroCanvas* canvas);
KARO_API void karoSetCanvasGridSubDivisionsCount(
  KaroCanvas* canvas,
  size_t dist);

// Get and set properties of the page boundaries
KARO_API NABool karoGetCanvasPageBoundariesVisible(
  const KaroCanvas* canvas);
KARO_API void karoSetCanvasPageBoundariesVisible(
  KaroCanvas* canvas,
  NABool visible);

// Get and set properties of the grid spacing
KARO_API double karoGetCanvasGridSpacing(
  const KaroCanvas* canvas);
KARO_API void karoSetCanvasGridSpacing(
  KaroCanvas* canvas,
  double gridSpacing);
KARO_API KaroLengthUnit karoGetCanvasGridSpacingUnit(
  const KaroCanvas* canvas);
KARO_API void karoSetCanvasGridSpacingUnit(
  KaroCanvas* canvas,
  KaroLengthUnit gridSpacingUnit);

// Get and set properties of the grid lines width
KARO_API double karoGetCanvasGridLinesWidth(
  const KaroCanvas* canvas);
KARO_API void karoSetCanvasGridLinesWidth(
  KaroCanvas* canvas,
  double gridLinesWidth);
KARO_API KaroLengthUnit karoGetCanvasGridLinesWidthUnit(
  const KaroCanvas* canvas);
KARO_API void karoSetCanvasGridLinesWidthUnit(
  KaroCanvas* canvas,
  KaroLengthUnit gridLinesWidthUnit);

// Drawing canvas dependent content
KARO_API void karoDrawCanvasCrosshair(
  const KaroCanvas* canvas,
  NAPos pos,
  KaroOutputContext* context);
KARO_API void karoDrawCanvasGrid(
  KaroOutputContext* context,
  const KaroCanvas* canvas,
  NARect viewRect,
  double preAlpha,
  double fadeOutPoint);



#endif // KARO_CANVAS_INCLUDED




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
