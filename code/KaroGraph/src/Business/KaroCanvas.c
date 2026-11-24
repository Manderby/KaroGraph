
#include "NAApp/NAPreferences.h"
#include "NAUtility/NAString.h"

#include "../Application/KaroPreferences.h"
#include "../Presentation/OutputContexts/KaroOutputContext.h"
#include "KaroCanvas.h"



#define KARO_GRID_SUBDIVISIONS_SHOW         0x0001
#define KARO_GRID_PAGE_BOUNDARIES_SHOW      0x0002



struct KaroCanvas{
  KaroRasterAspect rasterAspect;
  KaroGridType gridType;
  uint32 flags;
  size_t subDivisionsCount;
  double gridLinesWidth;
  double gridSpacing;
  KaroLengthUnit gridLinesWidthUnit;
  KaroLengthUnit gridSpacingUnit;
};

NA_RUNTIME_TYPE(KaroCanvas, NA_NULL, NA_FALSE);



KARO_DEF KaroCanvas* karoNewCanvas(KaroRasterAspect aspect, KaroGridType gridType) {
  KaroCanvas* canvas = naNew(KaroCanvas);
  canvas->flags = 0;
  karoSetCanvasAspect(canvas, aspect);
  karoSetCanvasGridType(canvas, gridType);

  NABool subDivisionsVisible = karoGetPrefsDocumentGridSubdivisionsVisible();
  canvas->subDivisionsCount = karoGetPrefsDocumentGridSubdivisionsCount();
  karoSetCanvasGridSubdivisionsVisible(canvas, subDivisionsVisible);
  
  canvas->gridSpacing = karoGetPrefsDocumentGridSpacing();
  canvas->gridSpacingUnit = karoGetPrefsDocumentGridSpacingUnit();
  canvas->gridLinesWidth = karoGetPrefsDocumentGridLinesWidth();
  canvas->gridLinesWidthUnit = karoGetPrefsDocumentGridLinesWidthUnit();
  
  NABool pageBoundariesVisible = karoGetPrefsDocumentPageBoundariesVisible();
  karoSetCanvasPageBoundariesVisible(canvas, pageBoundariesVisible);
  
  return canvas;
}



KARO_DEF KaroCanvas* karoNewCanvasWithCanvas(const KaroCanvas* canvas) {
  KaroCanvas* newCanvas = naNew(KaroCanvas);
  newCanvas->rasterAspect = canvas->rasterAspect;
  newCanvas->gridType = canvas->gridType;
  newCanvas->flags = canvas->flags;
  newCanvas->subDivisionsCount = canvas->subDivisionsCount;
  newCanvas->gridLinesWidth = canvas->gridLinesWidth;
  newCanvas->gridSpacing = canvas->gridSpacing;
  newCanvas->gridLinesWidthUnit = canvas->gridLinesWidthUnit;
  newCanvas->gridSpacingUnit = canvas->gridSpacingUnit;
  return newCanvas;
}



KARO_DEF NABool karoEqualCanvas(const KaroCanvas* canvas1, const KaroCanvas* canvas2) {
  return canvas1->rasterAspect == canvas2->rasterAspect
    && canvas1->gridType == canvas2->gridType
    && canvas1->flags == canvas2->flags
    && canvas1->subDivisionsCount == canvas2->subDivisionsCount
    && canvas1->gridLinesWidth == canvas2->gridLinesWidth
    && canvas1->gridSpacing == canvas2->gridSpacing
    && canvas1->gridLinesWidthUnit == canvas2->gridLinesWidthUnit
    && canvas1->gridSpacingUnit == canvas2->gridSpacingUnit;
}



KARO_DEF KaroRasterAspect karoGetCanvasRasterAspect(const KaroCanvas* canvas) {
  return canvas->rasterAspect;
}
KARO_DEF KaroGridType karoGetCanvasGridType(const KaroCanvas* canvas) {
  return canvas->gridType;
}
KARO_DEF NABool karoSetCanvasAspect(KaroCanvas* canvas, KaroRasterAspect aspect) {
  NABool didChange = canvas->rasterAspect != aspect;
  canvas->rasterAspect = aspect;
  return didChange;
}
KARO_DEF NABool karoSetCanvasGridType(KaroCanvas* canvas, KaroGridType gridType) {
  NABool didChange = canvas->gridType != gridType;
  canvas->gridType = gridType;
  return didChange;
}



KARO_DEF NABool karoGetCanvasGridSubdivisionsVisible(const KaroCanvas* canvas) {
  return naGetFlagu32(canvas->flags, KARO_GRID_SUBDIVISIONS_SHOW);
}
KARO_DEF void karoSetCanvasGridSubdivisionsVisible(KaroCanvas* canvas, NABool visible) {
  naSetFlagu32(&canvas->flags, KARO_GRID_SUBDIVISIONS_SHOW, visible);
}
KARO_DEF size_t karoGetCanvasGridSubDivisionsCount(const KaroCanvas* canvas) {
  return canvas->subDivisionsCount;
}
KARO_DEF void karoSetCanvasGridSubDivisionsCount(KaroCanvas* canvas, size_t dist) {
  canvas->subDivisionsCount = dist;
}



KARO_DEF NABool karoGetCanvasPageBoundariesVisible(const KaroCanvas* canvas) {
  return naGetFlagu32(canvas->flags, KARO_GRID_PAGE_BOUNDARIES_SHOW);
}
KARO_DEF void karoSetCanvasPageBoundariesVisible(KaroCanvas* canvas, NABool visible) {
  naSetFlagu32(&canvas->flags, KARO_GRID_PAGE_BOUNDARIES_SHOW, visible);
}



KARO_DEF double karoGetCanvasGridSpacing(const KaroCanvas* canvas) {
  return canvas->gridSpacing;
}
KARO_DEF void karoSetCanvasGridSpacing(KaroCanvas* canvas, double gridSpacing) {
  canvas->gridSpacing = gridSpacing;
}
KARO_DEF KaroLengthUnit karoGetCanvasGridSpacingUnit(const KaroCanvas* canvas) {
  return canvas->gridSpacingUnit;
}
KARO_DEF void karoSetCanvasGridSpacingUnit(KaroCanvas* canvas, KaroLengthUnit gridSpacingUnit) {
  canvas->gridSpacingUnit = gridSpacingUnit;
}



KARO_DEF double karoGetCanvasGridLinesWidth(const KaroCanvas* canvas) {
  return canvas->gridLinesWidth;
}
KARO_DEF void karoSetCanvasGridLinesWidth(KaroCanvas* canvas, double gridLinesWidth) {
  canvas->gridLinesWidth = gridLinesWidth;
}
KARO_DEF KaroLengthUnit karoGetCanvasGridLinesWidthUnit(const KaroCanvas* canvas) {
  return canvas->gridLinesWidthUnit;
}
KARO_DEF void karoSetCanvasGridLinesWidthUnit(KaroCanvas* canvas, KaroLengthUnit gridLinesWidthUnit) {
  canvas->gridLinesWidthUnit = gridLinesWidthUnit;
}



#define KARO_FAR_DIST 10000

// In this function, we make our lifes simple by just using the clipping
// functionality of the context. We simply add a large distance number to
// the current coordinate and get our line endpoints.
KARO_DEF void karoDrawCanvasCrosshair(const KaroCanvas* canvas, NAPos pos, KaroOutputContext* context) {
  karoSetOutputContextStrokeColorId(context, KARO_COLOR_CROSSHAIR);
  karoSetOutputContextLineWidth(context, .75 / naPow(karoGetOutputContextZoom(context), 0.7));
  
  karoDrawHakaLine( context, naMakePos(pos.x, pos.y - KARO_FAR_DIST), naMakePos(pos.x, pos.y + KARO_FAR_DIST));
  karoDrawHakaLine( context, naMakePos(pos.x - KARO_FAR_DIST, pos.y - KARO_FAR_DIST), naMakePos(pos.x + KARO_FAR_DIST, pos.y + KARO_FAR_DIST));
  karoDrawHakaLine( context, naMakePos(pos.x - KARO_FAR_DIST, pos.y), naMakePos(pos.x + KARO_FAR_DIST, pos.y));
  karoDrawHakaLine( context, naMakePos(pos.x + KARO_FAR_DIST, pos.y - KARO_FAR_DIST), naMakePos(pos.x - KARO_FAR_DIST, pos.y + KARO_FAR_DIST));
  
  switch(canvas->rasterAspect) {
  case KARO_RASTER_ASPECT_PORTRAIT:
    karoDrawHakaLine( context, naMakePos(pos.x + 3 * KARO_FAR_DIST, pos.y - KARO_FAR_DIST), naMakePos(pos.x - 3 * KARO_FAR_DIST, pos.y + KARO_FAR_DIST));
    karoDrawHakaLine( context, naMakePos(pos.x - 3 * KARO_FAR_DIST, pos.y - KARO_FAR_DIST), naMakePos(pos.x + 3 * KARO_FAR_DIST, pos.y + KARO_FAR_DIST));
    break;
  case KARO_RASTER_ASPECT_SQUARE:
    break;
  case KARO_RASTER_ASPECT_LANDSCAPE:
    karoDrawHakaLine( context, naMakePos(pos.x + KARO_FAR_DIST, pos.y - 3 * KARO_FAR_DIST), naMakePos(pos.x - KARO_FAR_DIST, pos.y + 3 * KARO_FAR_DIST));
    karoDrawHakaLine( context, naMakePos(pos.x - KARO_FAR_DIST, pos.y - 3 * KARO_FAR_DIST), naMakePos(pos.x + KARO_FAR_DIST, pos.y + 3 * KARO_FAR_DIST));
    break;
  default:
    break;
  }
}



// Draws horizontal lines every step step.
KARO_HDEF void karoDrawRasterHorizontalLines(NARecti64 viewRect, int64 step, KaroOutputContext* context) {
  int64 y = viewRect.pos.y;
  while(y % step) {y++;}
  for(; y <= naGetRecti64EndY(viewRect); y += step) {
    karoDrawHakaLine(context, naMakePos((double)viewRect.pos.x, (double)y), naMakePos((double)naGetRecti64EndX(viewRect), (double)y));
  }
}



// Draws vertical lines every step steps.
KARO_HDEF void karoDrawRasterVerticalLines(NARecti64 viewRect, int64 step, KaroOutputContext* context) {
  int64 x = viewRect.pos.x;
  while(x % step) {x++;}
  for(; x <= naGetRecti64EndX(viewRect); x += step) {
    karoDrawHakaLine(context, naMakePos((double)x, (double)viewRect.pos.y), naMakePos((double)x, (double)naGetRecti64EndY(viewRect)));
  }
}



// Draws a checkerboard.
KARO_HDEF void karoDrawRasterCheckerboard(NARecti64 viewRect, int64 step, KaroOutputContext* context) {
  int64 y;
  int64 x;
  for(y = viewRect.pos.y; y < naGetRecti64EndY(viewRect); y += 1) {
    for(x = viewRect.pos.x; x < naGetRecti64EndX(viewRect); x += 1) {
      if((step == 1) || (((int64)naFloor((double)x / step) + (int64)naFloor((double)y / step)) % 2)) {
      if((x + y) % 2) {continue;}
        karoDrawHakaRect(context, naMakeBorder2D(x-.5, x+.5, y-.5, y+.5));
      }
    }
  }
}



// Draws the main lines of a checkerboard.
KARO_HDEF void karoDrawRasterMainCheckerboard(NARecti64 viewRect, int64 step, KaroOutputContext* context) {
  int64 y;
  int64 x;
  for(y = viewRect.pos.y; y < naGetRecti64EndY(viewRect); y += 1) {
    for(x = viewRect.pos.x; x < naGetRecti64EndX(viewRect); x += 1) {
      if(((int64)naFloor((double)x / step) + (int64)naFloor((double)y / step)) % 2) {continue;}
      if((x + y) % 2) {continue;}
      karoDrawHakaRect(context, naMakeBorder2D(x-.5, x+.5, y-.5, y+.5));
    }
  }
}



// Draws suare grid dots.
KARO_HDEF void karoDrawRasterSquareGridDots(NARecti64 viewRect, int64 step, KaroOutputContext* context) {
  int64 y;
  int64 x;

  karoSetOutputContextLineWidth(context, 0.);

  for(y = viewRect.pos.y; y < naGetRecti64EndY(viewRect) + 1; y++) {
    for(x = viewRect.pos.x; x < naGetRecti64EndX(viewRect) + 1; x++) {
      if(!(x % (2 * step)) && ((y % (2 * step)) == 0)) {
        karoDrawHakaCircle(context, naMakePos((double)x, (double)y), 2, 0., 0.);
      }
    }
  }

  karoSetOutputContextLineWidth(context, 1.);
}



// Draws isometric dots.
KARO_HDEF void karoDrawRasterIsometricDots(NARecti64 viewRect, int64 step, KaroOutputContext* context) {
  int64 y;
  int64 x;

  karoSetOutputContextLineWidth(context, 0.);

  for(y = viewRect.pos.y; y < naGetRecti64EndY(viewRect) + 1; y++) {
    for(x = viewRect.pos.x; x < naGetRecti64EndX(viewRect) + 1; x++) {
      if(!((x + y) % (2 * step)) && ((y % step) == 0)) {
        karoDrawHakaCircle(context, naMakePos((double)x, (double)y), 2, 0., 0.);
      }
    }
  }

  karoSetOutputContextLineWidth(context, 1.);
}



// Draws inverse isometric dots for landscape.
KARO_HDEF void karoDrawRasterInverseIsometricLandscapeDots(NARecti64 viewRect, int64 step, KaroOutputContext* context) {
  int64 y;
  int64 x;
  for(y = viewRect.pos.y; y < naGetRecti64EndY(viewRect) + 1; y++) {
    for(x = viewRect.pos.x; x < naGetRecti64EndX(viewRect) + 1; x++) {
      if(!((x + y) % (2 * step)) && ((y % (3 * step)) == 0)) {
        karoDrawHakaLine(context, naMakePos((double)x + 0., (double)y + 1.), naMakePos((double)x - .5, (double)y + .5));
        karoDrawHakaLine(context, naMakePos((double)x - .5, (double)y + .5), naMakePos((double)x - .5, (double)y - .5));
        karoDrawHakaLine(context, naMakePos((double)x - .5, (double)y - .5), naMakePos((double)x + 0., (double)y - 1.));
        karoDrawHakaLine(context, naMakePos((double)x + 0., (double)y - 1.), naMakePos((double)x + .5, (double)y - .5));
        karoDrawHakaLine(context, naMakePos((double)x + .5, (double)y - .5), naMakePos((double)x + .5, (double)y + .5));
        karoDrawHakaLine(context, naMakePos((double)x + .5, (double)y + .5), naMakePos((double)x + 0., (double)y + 1.));
      }
    }
  }
}



// Draws inverse isometric dots for portrait.
KARO_HDEF void karoDrawRasterInverseIsometricPortraitDots(NARecti64 viewRect, int64 step, KaroOutputContext* context) {
  int64 y;
  int64 x;
  for(y = viewRect.pos.y; y < naGetRecti64EndY(viewRect) + 1; y++) {
    for(x = viewRect.pos.x; x < naGetRecti64EndX(viewRect) + 1; x++) {
      if(!((x + y) % (2 * step)) && ((x % (3 * step)) == 0)) {
        karoDrawHakaLine(context, naMakePos((double)x + 1., (double)y + 0.), naMakePos((double)x + .5, (double)y + .5));
        karoDrawHakaLine(context, naMakePos((double)x + .5, (double)y + .5), naMakePos((double)x - .5, (double)y + .5));
        karoDrawHakaLine(context, naMakePos((double)x - .5, (double)y + .5), naMakePos((double)x - 1., (double)y + 0.));
        karoDrawHakaLine(context, naMakePos((double)x - 1., (double)y + 0.), naMakePos((double)x - .5, (double)y - .5));
        karoDrawHakaLine(context, naMakePos((double)x - .5, (double)y - .5), naMakePos((double)x + .5, (double)y - .5));
        karoDrawHakaLine(context, naMakePos((double)x + .5, (double)y - .5), naMakePos((double)x + 1., (double)y + 0.));
      }
    }
  }
}



KARO_HDEF void karoDrawRasterPortraitHexagons(NARecti64 viewRect, KaroOutputContext* context) {
  int64 y;
  int64 x;

  for(y = viewRect.pos.y; y < naGetRecti64EndY(viewRect) + 1; y++) {
    for(x = viewRect.pos.x - 1; x < naGetRecti64EndX(viewRect) + 1; x++) {
      if(!(((x - 2) + (y * 3)) % 6)) {
        // Draw horizontal line to the right
        karoDrawHakaLine(context, naMakePos((double)(x + 0), (double)(y + 0)), naMakePos((double)(x + 2), (double)(y + 0)));
        // Draw Backslash line
        karoDrawHakaLine(context, naMakePos((double)(x + 0), (double)(y + 0)), naMakePos((double)(x - 1), (double)(y - 1)));
        // Draw Slash line
        karoDrawHakaLine(context, naMakePos((double)(x + 0), (double)(y + 0)), naMakePos((double)(x - 1), (double)(y + 1)));
      }
    }
  }
}



KARO_HDEF void karoDrawRasterLandscapeHexagons(NARecti64 viewRect, KaroOutputContext* context) {
  int64 y;
  int64 x;

  for(y = viewRect.pos.y - 1; y < naGetRecti64EndY(viewRect) + 1; y++) {
    for(x = viewRect.pos.x; x < naGetRecti64EndX(viewRect) + 1; x++) {
      if(!(((y - 2) + (x * 3)) % 6)) {
        // Draw vertical line to the right
        karoDrawHakaLine(context, naMakePos((double)(x + 0), (double)(y + 0)), naMakePos((double)(x + 0), (double)(y + 2)));
        // Draw Backslash line
        karoDrawHakaLine(context, naMakePos((double)(x + 0), (double)(y + 0)), naMakePos((double)(x - 1), (double)(y - 1)));
        // Draw Slash line
        karoDrawHakaLine(context, naMakePos((double)(x + 0), (double)(y + 0)), naMakePos((double)(x + 1), (double)(y - 1)));
      }
    }
  }
}



KARO_HDEF void karoDrawRasterSlashLines(NARecti64 viewRect, int64 step, KaroOutputContext* context) {
  int64 overscan = (naGetRecti64EndY(viewRect) - viewRect.pos.y);
  int64 x = viewRect.pos.x - overscan;
  while((x + naGetRecti64EndY(viewRect)) % step) {x++;}
  for(; x < naGetRecti64EndX(viewRect); x += step) {
    karoDrawHakaLine(
      context,
      naMakePos((double)x, (double)(viewRect.pos.y + overscan)),
      naMakePos((double)(x + overscan), (double)viewRect.pos.y));
  }
}



KARO_HDEF void karoDrawRasterBackslashLines(NARecti64 viewRect, int64 step, KaroOutputContext* context) {
  int64 overscan = (naGetRecti64EndY(viewRect) - viewRect.pos.y);
  int64 x = viewRect.pos.x - overscan;
  while((x - viewRect.pos.y) % step) {x++;}
  for(; x < (naGetRecti64EndX(viewRect)); x += step) {
    karoDrawHakaLine(
      context,
      naMakePos((double)x, (double)viewRect.pos.y),
      naMakePos((double)(x + overscan), (double)(viewRect.pos.y + overscan)));
  }
}



KARO_HDEF void karoDrawRasterLines(KaroOutputContext* context, const KaroCanvas* canvas, NARect viewRect) {
  size_t subDivisions = karoGetCanvasGridSubdivisionsVisible(canvas) ? karoGetCanvasGridSubDivisionsCount(canvas) * 2 : 1;
  NASize hakaSize = karoGetRasterAspectHakaSize(canvas->rasterAspect, karoGetCanvasGridSpacing(canvas));

  NARect hakaViewRect = karoConvertPointToHakaRect(hakaSize, viewRect);
  NARecti64 viewRectInt = naMakeRecti64Combination(
    naMakePosi64(
      (int64)naFloor(hakaViewRect.pos.x),
      (int64)naFloor(hakaViewRect.pos.y)),
    naMakePosi64(
      (int64)naFloor(naGetRectEndX(hakaViewRect)),
      (int64)naFloor(naGetRectEndY(hakaViewRect))));

  karoSetOutputContextLineWidth(context, karoGetCanvasGridLinesWidth(canvas));
  if(canvas->gridType == KARO_GRID_TYPE_RECTANGLES) {
    karoDrawRasterHorizontalLines(viewRectInt, 2, context);
    karoDrawRasterVerticalLines(viewRectInt, 2, context);
  }else if(canvas->gridType == KARO_GRID_TYPE_DIAMONDS) {
    karoDrawRasterSlashLines(viewRectInt, 2, context);
    karoDrawRasterBackslashLines(viewRectInt, 2, context);
  }else if(canvas->gridType == KARO_GRID_TYPE_TRIANGLES && canvas->rasterAspect == KARO_RASTER_ASPECT_PORTRAIT) {
    karoDrawRasterSlashLines(viewRectInt, 2, context);
    karoDrawRasterBackslashLines(viewRectInt, 2, context);
    karoDrawRasterHorizontalLines(viewRectInt, 1, context);
  }else if(canvas->gridType == KARO_GRID_TYPE_TRIANGLES && canvas->rasterAspect == KARO_RASTER_ASPECT_LANDSCAPE) {
    karoDrawRasterSlashLines(viewRectInt, 2, context);
    karoDrawRasterBackslashLines(viewRectInt, 2, context);
    karoDrawRasterVerticalLines(viewRectInt, 1, context);
  }else if(canvas->gridType == KARO_GRID_TYPE_COMBS && canvas->rasterAspect == KARO_RASTER_ASPECT_PORTRAIT) {
    karoDrawRasterPortraitHexagons(viewRectInt, context);
  }else if(canvas->gridType == KARO_GRID_TYPE_COMBS && canvas->rasterAspect == KARO_RASTER_ASPECT_LANDSCAPE) {
    karoDrawRasterLandscapeHexagons(viewRectInt, context);
  }else if(canvas->gridType == KARO_GRID_TYPE_DOTS && canvas->rasterAspect == KARO_RASTER_ASPECT_SQUARE) {
    karoDrawRasterSquareGridDots(viewRectInt, 1, context);
  }else if(canvas->gridType == KARO_GRID_TYPE_DOTS) {
    karoDrawRasterIsometricDots(viewRectInt, 1, context);
  }else if(canvas->gridType == KARO_GRID_TYPE_CHECKERS) {
    karoSetOutputContextLineWidth(context, 0);
    karoDrawRasterCheckerboard(viewRectInt, (int64)subDivisions, context);
  }else{
  }
}



KARO_HDEF void karoDrawRasterMainLines(KaroOutputContext* context, const KaroCanvas* canvas, NARect viewRect) {
  int64 subDivisions = (int64)karoGetCanvasGridSubDivisionsCount(canvas);
  NASize hakaSize = karoGetRasterAspectHakaSize(canvas->rasterAspect, karoGetCanvasGridSpacing(canvas));
  
  NARect hakaViewRect = karoConvertPointToHakaRect(hakaSize, viewRect);
  NARecti64 viewRectInt = naMakeRecti64Combination(
    naMakePosi64(
      (int64)naFloor(hakaViewRect.pos.x),
      (int64)naFloor(hakaViewRect.pos.y)),
    naMakePosi64(
      (int64)naFloor(naGetRectEndX(hakaViewRect)),
      (int64)naFloor(naGetRectEndY(hakaViewRect))));
  
  karoSetOutputContextLineWidth(context, karoGetCanvasGridLinesWidth(canvas));
  if(canvas->gridType == KARO_GRID_TYPE_RECTANGLES) {
    karoDrawRasterHorizontalLines(viewRectInt, 2 * subDivisions, context);
    karoDrawRasterVerticalLines(viewRectInt, 2 * subDivisions, context);
  }else if(canvas->gridType == KARO_GRID_TYPE_DIAMONDS) {
    karoDrawRasterSlashLines(viewRectInt, 2 * subDivisions, context);
    karoDrawRasterBackslashLines(viewRectInt, 2 * subDivisions, context);
  }else if(canvas->gridType == KARO_GRID_TYPE_TRIANGLES && canvas->rasterAspect == KARO_RASTER_ASPECT_PORTRAIT) {
    karoDrawRasterSlashLines(viewRectInt, 2 * subDivisions, context);
    karoDrawRasterBackslashLines(viewRectInt, 2 * subDivisions, context);
    karoDrawRasterHorizontalLines(viewRectInt, 1 * subDivisions, context);
  }else if(canvas->gridType == KARO_GRID_TYPE_TRIANGLES && canvas->rasterAspect == KARO_RASTER_ASPECT_LANDSCAPE) {
    karoDrawRasterSlashLines(viewRectInt, 2 * subDivisions, context);
    karoDrawRasterBackslashLines(viewRectInt, 2 * subDivisions, context);
    karoDrawRasterVerticalLines(viewRectInt, 1 * subDivisions, context);
  }else if(canvas->gridType == KARO_GRID_TYPE_COMBS && canvas->rasterAspect == KARO_RASTER_ASPECT_PORTRAIT) {
    karoDrawRasterInverseIsometricPortraitDots(viewRectInt, 1 * subDivisions, context);
  }else if(canvas->gridType == KARO_GRID_TYPE_COMBS && canvas->rasterAspect == KARO_RASTER_ASPECT_LANDSCAPE) {
    karoDrawRasterInverseIsometricLandscapeDots(viewRectInt, 1 * subDivisions, context);
  }else if(canvas->gridType == KARO_GRID_TYPE_DOTS && canvas->rasterAspect == KARO_RASTER_ASPECT_SQUARE) {
    karoDrawRasterSquareGridDots(viewRectInt, subDivisions, context);
  }else if(canvas->gridType == KARO_GRID_TYPE_DOTS) {
    karoDrawRasterIsometricDots(viewRectInt, 1 * subDivisions, context);
  }else if(canvas->gridType == KARO_GRID_TYPE_CHECKERS) {
    karoSetOutputContextLineWidth(context, 0);
    karoDrawRasterMainCheckerboard(viewRectInt, subDivisions * 2, context);
  }else{
  }
}


KARO_DEF void karoDrawCanvasGrid(KaroOutputContext* context, const KaroCanvas* canvas, NARect viewRect, double preAlpha, double fadeOutPoint) {
  karoSetOutputContextLineWidth(context, 1.);
  double zoom = karoGetOutputContextZoom(context);
  
  // To make the display pixel perfect, we treat zoom factors smaller than 1
  // differently.
  double gridLineAlpha;
  double gridLineAlphaMain;
  if(zoom >= fadeOutPoint) {
    gridLineAlpha = 1.;
  }else{
    gridLineAlpha = 1.2 / fadeOutPoint * zoom - .2;
  }
  if(zoom >= fadeOutPoint * .5) {
    gridLineAlphaMain = 1.;
  }else{
    gridLineAlphaMain = 1.2 / (fadeOutPoint * .5) * zoom - .2;
  }

  gridLineAlpha *= preAlpha;
  gridLineAlphaMain *= preAlpha;

  if(gridLineAlpha > 0.)
  {
    karoSetOutputContextColorAlpha(context, (float)gridLineAlpha);
    if(karoGetCanvasGridSubdivisionsVisible(canvas)) {
      karoSetOutputContextStrokeColorId(context, KARO_COLOR_GRID_LIGHT);
      karoSetOutputContextFillColorId(context, KARO_COLOR_GRID_LIGHT);
      karoDrawRasterLines(context, canvas, viewRect);
    }else{
      karoSetOutputContextStrokeColorId(context, KARO_COLOR_GRID_MEDIUM);
      karoSetOutputContextFillColorId(context, KARO_COLOR_GRID_MEDIUM);
      karoDrawRasterLines(context, canvas, viewRect);
    }
  }

  if(gridLineAlphaMain > 0.)
  {
    karoSetOutputContextColorAlpha(context, (float)gridLineAlphaMain);
    if(karoGetCanvasGridSubdivisionsVisible(canvas)) {
      karoSetOutputContextStrokeColorId(context, KARO_COLOR_GRID_STRONG);
      karoSetOutputContextFillColorId(context, KARO_COLOR_GRID_STRONG);
      karoDrawRasterMainLines(context, canvas, viewRect);
    }
  }
  
  karoSetOutputContextColorAlpha(context, 1.);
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
