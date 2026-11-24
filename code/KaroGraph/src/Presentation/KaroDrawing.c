
#include "KaroDrawing.h"

#include "NAApp/NAPreferences.h"
#include "NAMath/NACoord.h"

#include "../Application/KaroApplication.h"
#include "../Application/KaroPreferences.h"
#include "../Business/Elements/KaroElement.h"
#include "../Business/Zone/KaroTextCursor.h"
#include "../Business/Zone/KaroZone.h"
#include "../Business/KaroCanvas.h"
#include "../Business/KaroDocument.h"
#include "../Business/KaroLayer.h"
#include "../Business/KaroSymbolData.h"
#include "../Business/KaroToolStatus.h"
#include "../Business/KaroWork.h"
#include "OutputContexts/KaroOutputContext.h"
#include "OutputContexts/KaroOpenGLContext.h"
#include "KaroUIManager.h"



void karoDrawZone(const KaroZone* zone, NASize viewSize, KaroOutputContext* context) {
  const KaroWork* work = karoGetZoneWorkConst(zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(work);
  const KaroLayer* selection = karoGetWorkSelectionConst(work);
  const KaroLayer* layer = karoGetWorkLayerConst(work);
  const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
  KaroRasterAspect aspect = karoGetCanvasRasterAspect(canvas);
  KaroToolStatus* toolStatus = karoGetZoneToolStatus(zone);
  double uiScale = karoGetZoneUIScale(zone);
  double zoom = karoGetZoneZoom(zone) * uiScale;

  NASize hakaSize = karoGetRasterAspectHakaSize(aspect, karoGetCanvasGridSpacing(canvas));
  
  NARect canvasRect = naMakeRectS(0, 0, viewSize.width, viewSize.height);
  
  karoActivateOutputContext(context, canvasRect);
  
  // Setup the projection
  NAPos ppcenter = karoConvertHakaToPointPos(hakaSize, karoGetZoneCenter(zone));
  ppcenter = naMakePos(
    naFloor(ppcenter.x * zoom) / zoom,
    naFloor(ppcenter.y * zoom) / zoom);
  if(zoom <= 1.) {
    ppcenter.x += .5;
    ppcenter.y += .5;
  }

  NARect projectionRect = getViewRect(viewSize, ppcenter, zoom, + 0);
  NARect clipRect       = getViewRect(viewSize, ppcenter, zoom, - 0);
  NARecti64 clipBounds    = naMakeRecti64Combination(
    naMakePosi64(
      (int64)naFloor(clipRect.pos.x / hakaSize.width),
      (int64)naFloor(clipRect.pos.y / hakaSize.height)),
    naMakePosi64(
      (int64)naCeil(naGetRectEndX(clipRect) / hakaSize.width),
      (int64)naCeil(naGetRectEndY(clipRect) / hakaSize.height)));

  float backingColor[4] = {1.f, 1.f, 1.f, 1.f};

  karoStartOutputContextPage(
    context,
    projectionRect,
    backingColor);
    
  karoSetOutputContextZoom(context, zoom);

  // ///////////////////////////////////
  // Document outline
  // ///////////////////////////////////

  NARecti64 workBounds = karoGetWorkBounds(work);
  if(!naIsRecti64Empty(workBounds)) {
    workBounds = naClampRecti64(workBounds, clipBounds);
  }

  karoSetOutputContextStrokeColorId(context, KARO_COLOR_TRANSPARENT);
  karoSetOutputContextFillColorId(context, KARO_COLOR_DOCUMENT_BOUNDS);
  karoDrawRect(context, naMakeBorder2D(
    clipRect.pos.x,
    naGetRectEndX(clipRect),
    clipRect.pos.y,
    naGetRectEndY(clipRect)));

  if(naIsRecti64Useful(workBounds)) {
    karoSetOutputContextFillColorId(context, KARO_COLOR_WHITE);
    karoDrawHakaRect(context, naMakeBorder2D(
      workBounds.pos.x - .5,
      naGetRecti64EndX(workBounds) - .5,
      workBounds.pos.y - .5,
      naGetRecti64EndY(workBounds) - .5));
  }
  
  // ///////////////////////////////////
  // Grid
  // ///////////////////////////////////

  // Draw the grid.
  if(karoGetToolStatusGridVisible(toolStatus)) {
    double gridOpacity = karoGetPrefsGridOpacity();
    karoSetOutputContextLineWidth(context, 1.);
    karoSetOutputContextClipRect(context, &clipRect);
    karoDrawCanvasGrid(context, canvas, clipRect, gridOpacity, .5);
    karoSetOutputContextClipRect(context, NA_NULL);
    karoSetOutputContextColorAlpha(context, 1.f);
  }  

  // Page boundaries
  if(karoGetCanvasPageBoundariesVisible(canvas)) {
    NASize printingBounds = karoGetWorkPrintableArea(work);
    karoSetOutputContextLineWidth(context, 3.);
    karoSetOutputContextStrokeColorId(context, KARO_COLOR_PAGE_BOUNDARIES);

    NASizei64 integerBounds = naMakeSizei64(
      (int64)naRound(printingBounds.width / hakaSize.width),
      (int64)naRound(printingBounds.height / hakaSize.height));
      
    int64 x = (int64)naFloor(clipRect.pos.x / hakaSize.width);
    while(x % integerBounds.width) {x++;}
    for(; x <= (naGetRectEndX(clipRect) / hakaSize.width) + 1; x += integerBounds.width) {
      karoDrawHakaLine(
        context,
        naMakePos((double)x, clipRect.pos.y / (double)hakaSize.height),
        naMakePos((double)x, naGetRectEndY(clipRect) / (double)hakaSize.height));
    }

    int64 y = (int64)naFloor(clipRect.pos.y / hakaSize.height);
    while(y % integerBounds.height) {y++;}
    for(; y <= (naGetRectEndY(clipRect) / hakaSize.height) + 1; y += integerBounds.height) {
      karoDrawHakaLine(
        context,
        naMakePos(clipRect.pos.x / (double)hakaSize.width, (double)y),
        naMakePos(naGetRectEndX(clipRect) / (double)hakaSize.width, (double)y));
    }
  }

  // ///////////////////////////////////
  // View bounds (only for debugging)
  // ///////////////////////////////////

  // Draw the clipRect outline. Just for debugging.
//  karoSetOutputContextLineWidth(context, 1. / zone->zoom);
//  karoSetOutputContextFillColorId(context, KARO_COLOR_TRANSPARENT);
//  karoSetOutputContextStrokeColorId(context, 20);
//  karoDrawRect(context, naMakeBorder2D(clipRect.pos.x, naGetRectEndX(clipRect), clipRect.pos.y, naGetRectEndY(clipRect)));
//  karoSetOutputContextStrokeColorId(context, 24);
//  karoDrawHakaRect(context, naMakeBorder2D(clipBounds.pos.x, naGetRecti64EndX(clipBounds), clipBounds.pos.y, naGetRecti64EndY(clipBounds)));
//  if(naIsRecti64Useful(workBounds)) {
//    NARect workBoundsReal = naMakeRectS(workBounds.pos.x, workBounds.pos.y, workBounds.size.width, workBounds.size.height);
//    karoSetOutputContextStrokeColorId(context, 47);
//    karoDrawHakaRect(context, naMakeBorder2D(workBoundsReal.pos.x, naGetRectEndX(workBoundsReal), workBoundsReal.pos.y, naGetRectEndY(workBoundsReal)));
//  }

//  karoSetOutputContextFillColorId(context, KARO_COLOR_GRID_LIGHT);
//  karoSetOutputContextStrokeColorId(context, KARO_COLOR_GRID_LIGHT);
//  karoSetOutputContextLineWidth(context, 0);
//  NARect cursorRect = karoGetZoneCursorCover(zone);
//  karoDrawHakaRect(context, naMakeBorder2D(cursorRect.pos.x, naGetRectEndX(cursorRect), cursorRect.pos.y, naGetRectEndY(cursorRect)));


  // ///////////////////////////////////
  // Content and Selection
  // ///////////////////////////////////

  NARect hakaclipRect = karoConvertPointToHakaRect(hakaSize, clipRect);
  
  // Draw the layer content
  karoTick();
  karoDrawLayerInRecti(layer, &hakaclipRect, context, doc, NA_FALSE);

  // Draw the layer selection
  karoSetOutputContextLineWidth(context, KARO_LINE_THICKNESS_1);
  karoTick();
  karoDrawLayerInRecti(selection, &hakaclipRect, context, doc, NA_TRUE);

  // Draw the hovered objects
//  if(zone->hoverElem) {
//    karoSetOutputContextFillColorId(context, KARO_COLOR_HOVER);
//    karoDrawElement(zone->hoverElem, context, NA_TRUE);
//  }



  // ///////////////////////////////////
  // Ruler
  // ///////////////////////////////////
  
  if(karoGetToolStatusRulerVisible(toolStatus)) {

    KaroGridType gridType = karoGetCanvasGridType(canvas);

    size_t mult = 1;
    size_t distance = 1;
    while(distance * hakaSize.width * 2. * zoom / uiScale < 80) {
      switch(mult) {
      case 1: distance = distance * 2;      mult = 2; break;
      case 2: distance = distance / 2 * 5;  mult = 5; break;
      case 5: distance = distance * 2;      mult = 1; break;
      }
    }

    double smallness = zoom / uiScale / (karoGetPrefsRulerSize() / 2./* + .25*/);
    karoStartOutputContextGroup(context, naMakePos(0., 0.), 0., naMakeSizeE(1. / smallness, 1. / smallness));
    
      // Top and Bottom Ruler
      int64 x = (int64)(clipRect.pos.x / hakaSize.width * 0.5);
      int64 endX = (int64)(naGetRectEndX(clipRect) / hakaSize.width * 0.5);
      
      x = (int64)((naFloor(x / (double)distance) * distance) - distance);
      endX = (int64)((naCeil(endX / (double)distance) * distance) + 2 * distance);
      
      while(x < endX) {
        int64 coord = (gridType == KARO_GRID_TYPE_CHECKERS) ? x * 2 : x;
        NAUTF8Char* rulerString = naAllocSprintf(NA_TRUE, "%d", (int)coord);
        size_t textWidth = naStrlen(rulerString);
        
        for(size_t i = 0; i < textWidth; ++i) {
          const KaroSymbolData* letter = karoGetFontSymbolData(rulerString[i]);

          NAPos pureBottomPos = naMakePos(x * 2 * smallness, (clipRect.pos.y / hakaSize.height) * smallness);
          NAPos translateBottomPos = karoConvertHakaToPointPos(hakaSize, pureBottomPos);
          translateBottomPos.x += hakaSize.width * (i - (double)(textWidth - 1) * .5);
          translateBottomPos.y += KARO_RULER_BORDER_DISTANCE_BASE;

          karoStartOutputContextGroup(context, translateBottomPos, 0., naMakeSizeE(1., 1.));
            karoSetOutputContextStrokeColorId(context, KARO_COLOR_WHITE);
            karoSetOutputContextSilhouette(context, 2.);
            karoDrawSymbolData(letter, context, NA_TRUE);
            
            karoSetOutputContextForegroundColorId(context, KARO_COLOR_RULER_NUMBER);
            karoSetOutputContextSilhouette(context, 0.);
            karoDrawSymbolData(letter, context, NA_TRUE);
          karoEndOutputContextGroup(context);

          NAPos pureTopPos = naMakePos(x * 2 * smallness, (naGetRectEndY(clipRect) / hakaSize.height) * smallness);
          NAPos translateTopPos = karoConvertHakaToPointPos(hakaSize, pureTopPos);
          translateTopPos.x += hakaSize.width * (i - (double)(textWidth - 1) * .5);
          translateTopPos.y -= KARO_RULER_BORDER_DISTANCE_HEAD;

          karoStartOutputContextGroup(context, translateTopPos, 0., naMakeSizeE(1., 1.));
            karoSetOutputContextStrokeColorId(context, KARO_COLOR_WHITE);
            karoSetOutputContextSilhouette(context, 2.);
            karoDrawSymbolData(letter, context, NA_TRUE);
            
            karoSetOutputContextForegroundColorId(context, KARO_COLOR_RULER_NUMBER);
            karoSetOutputContextSilhouette(context, 0.);
            karoDrawSymbolData(letter, context, NA_TRUE);
          karoEndOutputContextGroup(context);
        }

        x += distance;
      }

    karoEndOutputContextGroup(context);
    karoStartOutputContextGroup(context, naMakePos(0., 0.), NA_PI_HALFf, naMakeSizeE(1. / smallness, 1. / smallness));

      // Left and Right Ruler
      int64 y = (int64)(clipRect.pos.y / hakaSize.height * 0.5);
      int64 endY = (int64)(naGetRectEndY(clipRect) / hakaSize.height * 0.5);
      
      y = (int64)((naFloor(y / (double)distance) * distance) - distance);
      endY = (int64)((naCeil(endY / (double)distance) * distance) + 2 * distance);
      
      while(y < endY) {
        int64 coord = (gridType == KARO_GRID_TYPE_CHECKERS) ? y * 2 : y;
        NAUTF8Char* rulerString = naAllocSprintf(NA_TRUE, "%d", (int)coord);
        size_t textWidth = naStrlen(rulerString);
        
        for(size_t i = 0; i < textWidth; ++i) {
          const KaroSymbolData* letter = karoGetFontSymbolData(rulerString[i]);

          NAPos pureLeftPos = naMakePos(y * 2 * smallness * hakaSize.height / hakaSize.width, (-clipRect.pos.x / hakaSize.height) * smallness);
          NAPos translateLeftPos = karoConvertHakaToPointPos(hakaSize, pureLeftPos);
          translateLeftPos.x += hakaSize.width * (i - (double)(textWidth - 1) * .5);
          translateLeftPos.y -= KARO_RULER_BORDER_DISTANCE_HEAD;

          karoStartOutputContextGroup(context, translateLeftPos, 0., naMakeSizeE(1., 1.));
            karoSetOutputContextStrokeColorId(context, KARO_COLOR_WHITE);
            karoSetOutputContextSilhouette(context, 2.);
            karoDrawSymbolData(letter, context, NA_TRUE);
            
            karoSetOutputContextForegroundColorId(context, KARO_COLOR_RULER_NUMBER);
            karoSetOutputContextSilhouette(context, 0.);
            karoDrawSymbolData(letter, context, NA_TRUE);
          karoEndOutputContextGroup(context);

          NAPos pureRightPos = naMakePos(y * 2 * smallness * hakaSize.height / hakaSize.width, (-naGetRectEndX(clipRect) / hakaSize.height) * smallness);
          NAPos translateRightPos = karoConvertHakaToPointPos(hakaSize, pureRightPos);
          translateRightPos.x += hakaSize.width * (i - (double)(textWidth - 1) * .5);
          translateRightPos.y += KARO_RULER_BORDER_DISTANCE_BASE;

          karoStartOutputContextGroup(context, translateRightPos, 0., naMakeSizeE(1., 1.));
            karoSetOutputContextStrokeColorId(context, KARO_COLOR_WHITE);
            karoSetOutputContextSilhouette(context, 2.);
            karoDrawSymbolData(letter, context, NA_TRUE);
            
            karoSetOutputContextForegroundColorId(context, KARO_COLOR_RULER_NUMBER);
            karoSetOutputContextSilhouette(context, 0.);
            karoDrawSymbolData(letter, context, NA_TRUE);
          karoEndOutputContextGroup(context);
        }

        y += distance;
      }

    karoEndOutputContextGroup(context);
  }
  


  // ///////////////////////////////////
  // Cursor hover
  // ///////////////////////////////////

  // Draw the highlight
  KaroHighlightType highlightType = karoGetZoneHighlightType(zone);

  NAPos textpos = karoMakePosWithSubPos(karoGetZoneCursorText(zone));
  NAPos lastPos = karoMakePosWithSubPos(karoGetZoneLastPos(zone));
  NAPos firstPos = karoMakePosWithSubPos(karoGetZoneFirstPos(zone));
  NARecti64 outlineRect = naMakeRecti64Combination(karoMakePosi64WithPosRound(firstPos), karoMakePosi64WithPosRound(lastPos));

  // Draw the mouse crosshair
  NAPos ppCursorMouse = karoGetZonePPCursorMouse(zone);
  if(karoGetToolStatusCrosshairVisible(toolStatus) && karoHasZoneValidMouse(zone)) {
    karoDrawCanvasCrosshair(canvas, ppCursorMouse, context);
  }

  if(karoGetZoneTextCursorActive(zone)) {
    karoSetOutputContextStrokeColorId(context, KARO_COLOR_TRANSPARENT);
    karoSetOutputContextFillColorId(context, KARO_COLOR_TEXT_CURSOR);
    karoDrawHakaRect(context, naMakeBorder2D(
      textpos.x - .5,
      textpos.x + .5,
      textpos.y - .5,
      textpos.y + .5));
  }

  switch(highlightType) {
  case KARO_HIGHLIGHT_TYPE_NONE:
    break;
  case KARO_HIGHLIGHT_TYPE_HOVER:
    karoSetOutputContextStrokeColorId(context, KARO_COLOR_HOVER);
    karoSetOutputContextFillColorId(context, KARO_COLOR_HOVER);
    karoDrawElement(karoGetZoneHoverElementConst(zone), context, NA_TRUE);
//    karoSetOutputContextStrokeColorId(context, KARO_COLOR_TRANSPARENT);
//    karoSetOutputContextFillColorId(context, KARO_COLOR_HOVER);
//    karoDrawHakaRect(context, naMakeBounds4(ppCursorMouse.y + .5, ppCursorMouse.x + .5, ppCursorMouse.y - .5, ppCursorMouse.x - .5));
    break;
  case KARO_HIGHLIGHT_TYPE_COVER:
//    karoSetOutputContextStrokeColorId(context, KARO_COLOR_TRANSPARENT);
//    karoSetOutputContextFillColorId(context, KARO_COLOR_HOVER);
//    karoDrawHakaRect(context, eraserBounds);
    break;
  case KARO_HIGHLIGHT_TYPE_TEXT:
//    lastPos = karoMakePosWithSubPos(lastPos);
//    firstPos = karoMakePosWithSubPos(firstPos);
//    karoSetOutputContextFillColorId(context, KARO_COLOR_HOVER);
//    karoDrawHakaRect(context, naMakeBounds4(lastPos.y + .5, lastPos.x + .5, lastPos.y - .5, lastPos.x - .5));
    karoSetOutputContextFillColorId(context, KARO_COLOR_START);
    karoDrawHakaRect(context, naMakeBorder2D(
      firstPos.x - .5,
      firstPos.x - .25,
      firstPos.y - 999,
      firstPos.y + 999));
    break;
  case KARO_HIGHLIGHT_TYPE_FIRST:
    karoSetOutputContextStrokeColorId(context, KARO_COLOR_TRANSPARENT);
    karoSetOutputContextFillColorId(context, KARO_COLOR_START);
    karoDrawHakaRect(context, naMakeBorder2D(
      firstPos.x - .5,
      firstPos.x + .5,
      firstPos.y - .5,
      firstPos.y + .5));
    break;
  case KARO_HIGHLIGHT_TYPE_LAST:
    karoSetOutputContextStrokeColorId(context, KARO_COLOR_TRANSPARENT);
    karoSetOutputContextFillColorId(context, KARO_COLOR_START);
    karoDrawHakaRect(context, naMakeBorder2D(
      lastPos.x - .5,
      lastPos.x + .5,
      lastPos.y - .5,
      lastPos.y + .5));
    break;
  case KARO_HIGHLIGHT_TYPE_BOTH:
    karoSetOutputContextStrokeColorId(context, KARO_COLOR_TRANSPARENT);
    karoSetOutputContextFillColorId(context, KARO_COLOR_HOVER);
    karoDrawHakaRect(context, naMakeBorder2D(
      lastPos.x - .5,
      lastPos.x + .5,
      lastPos.y - .5,
      lastPos.y + .5));
    karoSetOutputContextFillColorId(context, KARO_COLOR_START);
    karoDrawHakaRect(context, naMakeBorder2D(
      firstPos.x - .5,
      firstPos.x + .5,
      firstPos.y - .5,
      firstPos.y + .5));
    break;
  case KARO_HIGHLIGHT_TYPE_BORDER:
    karoSetOutputContextFillColorId(context, KARO_COLOR_SELECT_FILL);
    karoSetOutputContextStrokeColorId(context, KARO_COLOR_SELECT_STROKE);
    karoSetOutputContextLineWidth(context, 1.);
    karoDrawHakaRect(context, naMakeBorder2D(
      outlineRect.pos.x - .5,
      naGetRecti64EndX(outlineRect) - .5,
      outlineRect.pos.y - .5,
      naGetRecti64EndY(outlineRect) - .5));
  }


  karoEndOutputContextPage(context);
  
  karoDeactivateOutputContext(context);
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
