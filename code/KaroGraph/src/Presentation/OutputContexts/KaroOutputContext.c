
#include "KaroOutputContext.h"

#include "NAStruct/NAArray.h"
#include "NAMath/NAVectorAlgebra.h"

#include "../../Business/KaroCanvas.h"
#include "../../Business/KaroDocument.h"
#include "../../Business/KaroExporter.h"
#include "../KaroColor.h"
#include "KaroEPSContext.h"
#include "KaroMetalContext.h"
#include "KaroOpenGLContext.h"
#include "KaroPDFContext.h"
#include "KaroSVGContext.h"
#include "KaroTXTContext.h"



#define KARO_DRAWCONTEXT_FILL         0x01
#define KARO_DRAWCONTEXT_COLORS_CMYK  0x02

// Anti Aliasing flags:
#define KARO_DRAWCONTEXT_AA1   0x10
#define KARO_DRAWCONTEXT_AA2   0x20
#define KARO_DRAWCONTEXT_AA3   0x40
#define KARO_DRAWCONTEXT_AA4   0x80

#define KARO_DEFAULT_PALETTE_COLOR_STROKE       KARO_COLOR_BLACK
#define KARO_DEFAULT_PALETTE_COLOR_FILL         KARO_COLOR_WHITE
#define KARO_DEFAULT_PALETTE_COLOR_FOREGROUND   KARO_COLOR_BLACK




struct KaroOutputContext{
  KaroDrawTarget target;
  void* contextData;

  NASize hakaSize;
  int64 lineHeight;
  double zoom;
  KaroCommentType commentType;
  NABool compressHeight;
  uint32 flags;

  double scaleFactor;

  NARect clipRect;
  double lineWidth;
  
  float alpha;
  double silhouette;
  NABool invertBlack;
  
  KaroColorId strokeColor;
  KaroColorId maskColor;
  KaroColorId fillColor;
  KaroColorId fgColor;
  KaroMonospaceFont font;
    
  float cachedForegroundColor[4];
  float cachedStrokeColor[4];
  float cachedFillColor[4];
  
  // Allocation and deallocation
  void* (*allocContextData)   (void* systemContext);
  void  (*deallocContextData) (void* contextData);
  // Activation and deactivation
  void  (*activate)           (KaroOutputContext* context, NARect canvasRect);
  void  (*deactivate)         (KaroOutputContext* context);
  // Start of a single page
  void  (*startPage)          (const KaroOutputContext* context, NARect projectionRect, float* backingColor);
  void  (*endPage)            (const KaroOutputContext* context);
  // Emitting to different outputs
  void  (*emitToFile)         (const KaroOutputContext* context, NAFile* file);
  void  (*emitToBuffer)       (const KaroOutputContext* context, NABuffer* buffer);
  void  (*emitToPixelBuffer)  (const KaroOutputContext* context, KaroPixelBuffer* buffer);
  // Grouping
  void  (*startGroup)         (const KaroOutputContext* context, NAPos shift, double rotate, NASize scale);
  void  (*endGroup)           (const KaroOutputContext* context);
  // State handling
  void  (*activateStrokeColor)(const KaroOutputContext* context);
  void  (*activateFillColor)  (const KaroOutputContext* context);
  void  (*activateLineWidth)  (const KaroOutputContext* context);
  // Drawing primitives
  void  (*drawCircle)         (const KaroOutputContext* context, NAPos center, double radius, double startAng, double endAng);
  void  (*drawRect)           (const KaroOutputContext* context, NABorder2D border);
  void  (*drawLine)           (const KaroOutputContext* context, NAPos pos1, NAPos pos2);
  void  (*drawHakaCubicBezier)(const KaroOutputContext* context, const NAPos parameters[4]);
  void  (*drawTriangle)       (const KaroOutputContext* context, NAPos pos1, NAPos pos2, NAPos pos3);
  void  (*drawString)         (const KaroOutputContext* context, NAString* string);
};


// sytemcontext expected:
// OpenGL: CGLContextObj
// Metal:  CAMetalLayer*
// PDF:    CGContextRef
KaroOutputContext* karoAllocOutputContext(KaroDrawTarget target, void* systemContext, NABool cmyk) {
  KaroOutputContext* context = naAlloc(KaroOutputContext);
  
  context->target = target;
  switch(context->target) {
  case KARO_DRAW_TARGET_OPENGL:
    context->allocContextData    = karoAllocOpenGLContextData;
    context->deallocContextData  = karoDeallocOpenGLContextData;
    context->activate            = karoActivateOpenGL;
    context->deactivate          = karoDeactivateOpenGL;
    context->startPage           = karoStartOpenGLPage;
    context->endPage             = karoEndOpenGLPage;
    context->emitToFile          = karoEmitOpenGLToFile;
    context->emitToBuffer        = karoEmitOpenGLToBuffer;
    context->emitToPixelBuffer   = karoEmitOpenGLToPixelBuffer;
    context->startGroup          = karoStartOpenGLGroup;
    context->endGroup            = karoEndOpenGLGroup;
    context->activateStrokeColor = karoActivateOpenGLStrokeColor;
    context->activateFillColor   = karoActivateOpenGLFillColor;
    context->activateLineWidth   = karoActivateOpenGLLineWidth;
    context->drawCircle          = karoDrawOpenGLCircle;
    context->drawRect            = karoDrawOpenGLRect;
    context->drawLine            = karoDrawOpenGLLine;
    context->drawHakaCubicBezier = karoDrawOpenGLHakaCubicBezier;
    context->drawTriangle        = karoDrawOpenGLTriangle;
    context->drawString          = karoDrawOpenGLString;
    break;
  
  #if NA_OS == NA_OS_MAC_OS_X
  case KARO_DRAW_TARGET_METAL:
    context->allocContextData    = karoAllocMetalContextData;
    context->deallocContextData  = karoDeallocMetalContextData;
    context->activate            = karoActivateMetal;
    context->deactivate          = karoDeactivateMetal;
    context->startPage           = karoStartMetalPage;
    context->endPage             = karoEndMetalPage;
    context->emitToFile          = karoEmitMetalToFile;
    context->emitToBuffer        = karoEmitMetalToBuffer;
    context->emitToPixelBuffer   = karoEmitMetalToPixelBuffer;
    context->startGroup          = karoStartMetalGroup;
    context->endGroup            = karoEndMetalGroup;
    context->activateStrokeColor = karoActivateMetalStrokeColor;
    context->activateFillColor   = karoActivateMetalFillColor;
    context->activateLineWidth   = karoActivateMetalLineWidth;
    context->drawCircle          = karoDrawMetalCircle;
    context->drawRect            = karoDrawMetalRect;
    context->drawLine            = karoDrawMetalLine;
    context->drawHakaCubicBezier = karoDrawMetalHakaCubicBezier;
    context->drawTriangle        = karoDrawMetalTriangle;
    context->drawString          = karoDrawMetalString;
    break;
  case KARO_DRAW_TARGET_PDF:
    context->allocContextData    = karoAllocPDFContextData;
    context->deallocContextData  = karoDeallocPDFContextData;
    context->activate            = karoActivatePDF;
    context->deactivate          = karoDeactivatePDF;
    context->startPage           = karoStartPDFPage;
    context->endPage             = karoEndPDFPage;
    context->emitToFile          = karoEmitPDFToFile;
    context->emitToBuffer        = karoEmitPDFToBuffer;
    context->emitToPixelBuffer   = karoEmitPDFToPixelBuffer;
    context->startGroup          = karoStartPDFGroup;
    context->endGroup            = karoEndPDFGroup;
    context->activateStrokeColor = karoActivatePDFStrokeColor;
    context->activateFillColor   = karoActivatePDFFillColor;
    context->activateLineWidth   = karoActivatePDFLineWidth;
    context->drawCircle          = karoDrawPDFCircle;
    context->drawRect            = karoDrawPDFRect;
    context->drawLine            = karoDrawPDFLine;
//    context->drawCubicBezier          = karoDrawPDFCubicBezier;
    context->drawTriangle        = karoDrawPDFTriangle;
    context->drawString          = karoDrawPDFString;
    break;
#endif // NA_OS == NA_OS_MAC_OS_X

  case KARO_DRAW_TARGET_EPS:
    context->allocContextData    = karoAllocEPSContextData;
    context->deallocContextData  = karoDeallocEPSContextData;
    context->activate            = karoActivateEPS;
    context->deactivate          = karoDeactivateEPS;
    context->startPage           = karoStartEPSPage;
    context->endPage             = karoEndEPSPage;
    context->emitToFile          = karoEmitEPSToFile;
    context->emitToBuffer        = karoEmitEPSToBuffer;
    context->emitToPixelBuffer   = karoEmitEPSToPixelBuffer;
    context->startGroup          = karoStartEPSGroup;
    context->endGroup            = karoEndEPSGroup;
    context->activateStrokeColor = karoActivateEPSStrokeColor;
    context->activateFillColor   = karoActivateEPSFillColor;
    context->activateLineWidth   = karoActivateEPSLineWidth;
    context->drawCircle          = karoDrawEPSCircle;
    context->drawRect            = karoDrawEPSRect;
    context->drawLine            = karoDrawEPSLine;
//    context->drawCubicBezier          = karoDrawEPSCubicBezier;
    context->drawTriangle        = karoDrawEPSTriangle;
    context->drawString          = karoDrawEPSString;
    break;
  case KARO_DRAW_TARGET_SVG:
    context->allocContextData    = karoAllocSVGContextData;
    context->deallocContextData  = karoDeallocSVGContextData;
    context->activate            = karoActivateSVG;
    context->deactivate          = karoDeactivateSVG;
    context->startPage           = karoStartSVGPage;
    context->endPage             = karoEndSVGPage;
    context->emitToFile          = karoEmitSVGToFile;
    context->emitToBuffer        = karoEmitSVGToBuffer;
    context->emitToPixelBuffer   = karoEmitSVGToPixelBuffer;
    context->startGroup          = karoStartSVGGroup;
    context->endGroup            = karoEndSVGGroup;
    context->activateStrokeColor = karoActivateSVGStrokeColor;
    context->activateFillColor   = karoActivateSVGFillColor;
    context->activateLineWidth   = karoActivateSVGLineWidth;
    context->drawCircle          = karoDrawSVGCircle;
    context->drawRect            = karoDrawSVGRect;
    context->drawLine            = karoDrawSVGLine;
//    context->drawCubicBezier          = karoDrawSVGCubicBezier;
    context->drawTriangle        = karoDrawSVGTriangle;
    context->drawString          = karoDrawSVGString;
    break;
  case KARO_DRAW_TARGET_TXT:
    context->allocContextData    = karoAllocTXTContextData;
    context->deallocContextData  = karoDeallocTXTContextData;
    context->activate            = karoActivateTXT;
    context->deactivate          = karoDeactivateTXT;
    context->startPage           = karoStartTXTPage;
    context->endPage             = karoEndTXTPage;
    context->emitToFile          = karoEmitTXTToFile;
    context->emitToBuffer        = karoEmitTXTToBuffer;
    context->emitToPixelBuffer   = karoEmitTXTToPixelBuffer;
    context->startGroup          = karoStartTXTGroup;
    context->endGroup            = karoEndTXTGroup;
    context->activateStrokeColor = karoActivateTXTStrokeColor;
    context->activateFillColor   = karoActivateTXTFillColor;
    context->activateLineWidth   = karoActivateTXTLineWidth;
    context->drawCircle          = karoDrawTXTCircle;
    context->drawRect            = karoDrawTXTRect;
    context->drawLine            = karoDrawTXTLine;
//    context->drawCubicBezier          = karoDrawTXTCubicBezier;
    context->drawTriangle        = karoDrawTXTTriangle;
    context->drawString          = karoDrawTXTString;
    break;
  }

  context->contextData = context->allocContextData(systemContext);

  context->hakaSize = karoGetRasterAspectHakaSize(KARO_RASTER_ASPECT_SQUARE, KARO_HAKA_SPACING_BASE);
  context->lineHeight = karoGetRasterAspectLineHeight(KARO_RASTER_ASPECT_SQUARE);

  context->zoom = 1.;
  context->scaleFactor = 1.;
  context->commentType = KARO_COMMENT_TYPE_NONE;
  context->compressHeight = NA_TRUE;
  context->flags = 0;
  context->clipRect = naMakeRectZero();
  if(cmyk) {context->flags |= KARO_DRAWCONTEXT_COLORS_CMYK;}
  context->lineWidth = -1.f;

  context->font = KARO_MONOSPACE_FONT_COURIER;

  context->alpha = 1.f;
  context->silhouette = 0.f;
  context->invertBlack = NA_FALSE;

  karoSetOutputContextMaskColorId(context, KARO_COLOR_TRANSPARENT);
  karoSetOutputContextForegroundColorId(context, KARO_DEFAULT_PALETTE_COLOR_FOREGROUND);
  karoSetOutputContextFillColorId(context, KARO_DEFAULT_PALETTE_COLOR_FILL);
  karoSetOutputContextStrokeColorId(context, KARO_DEFAULT_PALETTE_COLOR_STROKE);

  return context;
}



void karoDeallocOutputContext(KaroOutputContext* context) {
  context->deallocContextData(context->contextData);
  naFree(context);
}



NASize karoGetOutputContextHakaSize(const KaroOutputContext* context) {
  return context->hakaSize;
}



double karoGetOutputContextHakaScale(const KaroOutputContext* context) {
  return context->hakaSize.width / KARO_HAKA_SPACING_BASE;
}



int64 karoGetOutputContextLineHeight(const KaroOutputContext* context) {
  return context->lineHeight;
}



void karoEmitOutputContextToFile(const KaroOutputContext* context, NAFile* file) {
  context->emitToFile(context, file);
}



void karoEmitOutputContextToBuffer(const KaroOutputContext* context, NABuffer* buffer) {
  context->emitToBuffer(context, buffer);
}



void karoEmitOutputContextToPixelBuffer(const KaroOutputContext* context, KaroPixelBuffer* buffer) {
  context->emitToPixelBuffer(context, buffer);
}



KaroDrawTarget karoGetOutputContextDrawTarget(const KaroOutputContext* context) {
  return context->target;
}



KaroOpenGLContextData* karoGetOpenGLContextData(const KaroOutputContext* context) {
  #ifndef NDEBUG
    if(context->target != KARO_DRAW_TARGET_OPENGL)
      karoError("Context is not an OpenGL context");
  #endif
  return (KaroOpenGLContextData*)(context->contextData);
}



KaroMetalContextData* karoGetMetalContextData(const KaroOutputContext* context) {
  #ifndef NDEBUG
    if(context->target != KARO_DRAW_TARGET_METAL)
      karoError("Context is not a Metal context");
  #endif
  return (KaroMetalContextData*)(context->contextData);
}



KaroPDFContextData* karoGetPDFContextData(const KaroOutputContext* context) {
  #ifndef NDEBUG
    if(context->target != KARO_DRAW_TARGET_PDF)
      karoError("Context is not an PDF context");
  #endif
  return (KaroPDFContextData*)(context->contextData);
}



KaroEPSContextData* karoGetEPSContextData(const KaroOutputContext* context) {
  #ifndef NDEBUG
    if(context->target != KARO_DRAW_TARGET_EPS)
      karoError("Context is not an EPS context");
  #endif
  return (KaroEPSContextData*)(context->contextData);
}



KaroSVGContextData* karoGetSVGContextData(const KaroOutputContext* context) {
  #ifndef NDEBUG
    if(context->target != KARO_DRAW_TARGET_SVG)
      karoError("Context is not an SVG context");
  #endif
  return (KaroSVGContextData*)(context->contextData);
}



KaroTXTContextData* karoGetTXTContextData(const KaroOutputContext* context) {
  #ifndef NDEBUG
    if(context->target != KARO_DRAW_TARGET_TXT)
      karoError("Context is not an TXT context");
  #endif
  return (KaroTXTContextData*)(context->contextData);
}



void karoStoreOutputContextColor(KaroOutputContext* context, float* dst, KaroColorId color, NABool mask) {
  #ifndef NDEBUG
    if(color >= KARO_COLOR_COUNT)
      karoError("Color out of bounds");
  #endif
      
  if(karoAreOutputContextColorsCMYK(context)) {
    const float* pureColor = karoGetColorCMYK(color);
    dst[0] = pureColor[0];
    dst[1] = pureColor[1];
    dst[2] = pureColor[2];
    dst[3] = pureColor[3];
  }else{
    const float* pureColor = karoGetColorRGBA(color);
    if(mask && context->maskColor != KARO_COLOR_TRANSPARENT) {
      const float* maskColor = karoGetColorRGBA(context->maskColor);
      dst[0] = pureColor[0] + maskColor[0];
      dst[1] = pureColor[1] + maskColor[1];
      dst[2] = pureColor[2] + maskColor[2];
      dst[3] = pureColor[3] * maskColor[3] * context->alpha;
    }else{
      dst[0] = pureColor[0];
      dst[1] = pureColor[1];
      dst[2] = pureColor[2];
      dst[3] = pureColor[3] * context->alpha;
    }
  }
}



NABool karoAreOutputContextColorsCMYK(const KaroOutputContext* context) {
  return naGetFlagu32(context->flags, KARO_DRAWCONTEXT_COLORS_CMYK);
}



void karoSetOutputContextMaskColorId(KaroOutputContext* context, KaroColorId color) {
  context->maskColor = color;
}



void karoSetOutputContextColorAlpha(KaroOutputContext* context, float alpha) {
  context->alpha = alpha;
}



void karoSetOutputContextForegroundColorId(KaroOutputContext* context, KaroColorId color) {
//  #ifndef NDEBUG
//    if(color >= KARO_COLOR_TRANSPARENT)
//      karoError("Color must be a real color.");
//  #endif

  context->fgColor = color;
  karoStoreOutputContextColor(context, context->cachedForegroundColor, color, NA_FALSE);
}



void karoSetOutputContextStrokeColorId(KaroOutputContext* context, KaroColorId color) {
  #ifndef NDEBUG
    if(color >= KARO_COLOR_COUNT)
      karoError("Color out of bounds");
  #endif
  
  context->strokeColor = color;
  if(color != KARO_COLOR_TRANSPARENT) {
    karoStoreOutputContextColor(context, context->cachedStrokeColor, color, NA_TRUE);
  }  
  
  context->activateStrokeColor(context);
}



void karoSetOutputContextFillColorId(KaroOutputContext* context, KaroColorId color) {
  #ifndef NDEBUG
    if(color >= KARO_COLOR_COUNT)
      karoError("Color out of bounds");
  #endif
  
  context->fillColor = color;
  if(color == KARO_COLOR_TRANSPARENT) {
    naSetFlagu32(&context->flags, KARO_DRAWCONTEXT_FILL, NA_FALSE);
  }else{
    naSetFlagu32(&context->flags, KARO_DRAWCONTEXT_FILL, NA_TRUE);
    karoStoreOutputContextColor(context, context->cachedFillColor, color, NA_TRUE);
  }
  
  context->activateFillColor(context);
}



KaroColorId karoGetOutputContextComputedForegroundColor(KaroOutputContext* context, KaroColorId color) {
  if(color == KARO_COLOR_FOREGROUND) {
    if(context->invertBlack && context->fgColor == KARO_COLOR_BLACK) {
      return KARO_COLOR_WHITE;
    }else{
      return context->fgColor;
    }
  }else{
    #ifndef NDEBUG
      if(color >= KARO_COLOR_COUNT)
        karoError("Given color is invalid");
    #endif
    return color;
  }
}



KaroMonospaceFont karoGetOutputContextFont(const KaroOutputContext* context) {
  return context->font;
}



double karoGetOutputContextSilhouette(const KaroOutputContext* context) {
  return context->silhouette;
}



void karoSetOutputContextSilhouette(KaroOutputContext* context, double silhouette) {
  context->silhouette = silhouette;
}



NABool karoGetOutputContextInvertBlack(const KaroOutputContext* context) {
  return context->invertBlack;
}



void karoSetOutputContextInvertBlack(KaroOutputContext* context, NABool invertBlack) {
  context->invertBlack = invertBlack;
}



double karoGetOutputContextLineWidth(const KaroOutputContext* context) {
  return context->lineWidth;
}



void karoSetOutputContextLineWidth(KaroOutputContext* context, double lineWidth) {
  context->lineWidth = lineWidth;
  if(context->lineWidth != 0.f) {context->activateLineWidth(context);}
}



void karoActivateStrokeColor(KaroOutputContext* context) {
  context->activateStrokeColor(context);
}



void karoActivateFillColor(KaroOutputContext* context) {
  context->activateFillColor(context);
}



KaroColorId karoGetOutputContextStrokeColorId(const KaroOutputContext* context) {
  return context->strokeColor;
}



KaroColorId karoGetOutputContextFillColorId  (const KaroOutputContext* context) {
  return context->fillColor;
}



void karoSetOutputContextEnvironmentSettings(KaroOutputContext* context, const KaroCanvas* canvas, const KaroExporter* exporter) {
  KaroRasterAspect aspect = karoGetCanvasRasterAspect(canvas);
  context->lineHeight = karoGetRasterAspectLineHeight(aspect);
  context->hakaSize = karoGetRasterAspectHakaSize(aspect, karoGetCanvasGridSpacing(canvas));
  context->font = karoGetExporterFont(exporter);
}



void karoSetOutputContextClipRect(KaroOutputContext* context, const NARect* clipRect) {
  if(clipRect) {
    context->clipRect = *clipRect;
  }else{
    context->clipRect = naMakeRectZero();
  }
}



double karoGetOutputContextZoom(const KaroOutputContext* context) {
  return context->zoom;
}



void karoSetOutputContextZoom(KaroOutputContext* context, double zoom) {
  context->zoom = zoom;
}



double karoGetOutputContextScaleFactor(const KaroOutputContext* context) {
  return context->scaleFactor;
}



void karoSetOutputContextScaleFactor(KaroOutputContext* context, double scaleFactor) {
  if(scaleFactor != 0.)
    context->scaleFactor = scaleFactor;
}



KaroCommentType karoGetOutputContextComments(const KaroOutputContext* context) {
  return context->commentType;
}



void karoSetOutputContextComments(KaroOutputContext* context, KaroCommentType commentType) {
  context->commentType = commentType;
}



// Returns an array of NAPosi
NAArray* naInitArrayWithBresenhamLine(NAArray* array, NAPosi64 pos1, NAPosi64 pos2) {
  #ifndef NDEBUG
  if(!array)
    {karoCrash("array is NULL"); return NA_NULL;}
  #endif
  int64 diffx = naAbsi64(pos2.x - pos1.x);
  int64 diffy = naAbsi64(pos2.y - pos1.y);
  int64 incx = (pos2.x > pos1.x) ? 1 : -1;
  int64 incy = (pos2.y > pos1.y) ? 1 : -1;
  if(diffx > diffy) {
    size_t count = (size_t)diffx + 1;
    naInitArrayWithCount(array, sizeof(NAPosi64), count);
    NAArrayIterator iter = naMakeArrayMutator(array);
    int64 error = diffx / 2;
    int64 x = pos1.x;
    int64 y = pos1.y;
    while(count) {
      naIterateArray(&iter, 1);
      NAPosi64* curPos = naGetArrayCurMutable(&iter);
      curPos->x = x;
      curPos->y = y;
      x += incx;
      error -= diffy;
      if(error < 0) {error += diffx; y += incy;}
      curPos++;
      count--;
    }
    naClearArrayIterator(&iter);
  }else{
    size_t count = (size_t)diffy + 1;
    naInitArrayWithCount(array, sizeof(NAPosi64), count);
    NAArrayIterator iter = naMakeArrayMutator(array);
    int64 error = diffy / 2;
    int64 x = pos1.x;
    int64 y = pos1.y;
    while(count) {
      naIterateArray(&iter, 1);
      NAPosi64* curPos = naGetArrayCurMutable(&iter);
      curPos->y = y;
      curPos->x = x;
      y += incy;
      error -= diffx;
      if(error < 0) {error += diffy; x += incx;}
      curPos++;
      count--;
    }
    naClearArrayIterator(&iter);
  }
  return array;
}



double clipPosToXAlongLine(NAPos* pos, NASize diff, double clipx) {
  double retValue;
  if(diff.width == 0) {
    retValue = -1.;
  }else{
    double distx = clipx - pos->x;
    double disty = diff.height * distx / diff.width;
    pos->y += disty;
    pos->x = clipx;
    retValue = naSqrt(distx * distx + disty * disty);
  }
  return retValue;
}
double clipPosToYAlongLine(NAPos* pos, NASize diff, double clipy) {
  double retValue;
  if(diff.height == 0) {
    retValue = -1;
  }else{
    double disty = clipy - pos->y;
    double distx = diff.width * disty / diff.height;
    pos->x += distx;
    pos->y = clipy;
    retValue = naSqrt(distx * distx + disty * disty);
  }
  return retValue;
}


size_t computeOutCodeX(const NAPos* pos, const NARect* clipRect) {
  size_t outcode = 0;
  outcode |= (size_t)(pos->x > naGetRectEndXE(*clipRect)) << 2;
  outcode |= (size_t)(pos->x < clipRect->pos.x) << 0;
  return outcode;
}
size_t computeOutCodeY(const NAPos* pos, const NARect* clipRect) {
  size_t outcode = 0;
  outcode |= (size_t)(pos->y < clipRect->pos.y) << 3;
  outcode |= (size_t)(pos->y > naGetRectEndYE(*clipRect)) << 1;
  return outcode;
}


NABool karoClipLine(NAPos* i1, NAPos* i2, const NARect* clipRect, double* clipLength1, double* clipLength2) {
  double dummy = 0.;
  NABool retValue;
  if(!clipLength1) {clipLength1 = &dummy;}
  if(!clipLength2) {clipLength2 = &dummy;}
  *clipLength1 = 0.;
  *clipLength2 = 0.;
  size_t outcode1 = computeOutCodeX(i1, clipRect) | computeOutCodeY(i1, clipRect);
  size_t outcode2 = computeOutCodeX(i2, clipRect) | computeOutCodeY(i2, clipRect);
  while(1) {
    if((outcode1 == 0) && (outcode2 == 0)) {
      // No clipping
      retValue = NA_TRUE; break;
    }else{
      if(outcode1 & outcode2) {
        // Completely clipped.
        retValue = NA_FALSE; break;
      }else{
        // Potential clip. Determine, which point to clip
        NAPos* cPos1;
        NAPos* cpos2;
        size_t* cOutCode;
        double* clipLength;
        if(outcode1 == 0) {
          cPos1 = i2; cpos2 = i1; cOutCode = &outcode2; clipLength = clipLength2;
        }else{
          cPos1 = i1; cpos2 = i2; cOutCode = &outcode1; clipLength = clipLength1;
        }
        NASize diff = naSubPosPos(*cPos1, *cpos2);
        if(*cOutCode & (1<<3)) {
          double addClippedLength = clipPosToYAlongLine(cPos1, diff, clipRect->pos.y);
          if(addClippedLength == -1) {retValue = NA_FALSE; break;}
          *clipLength += addClippedLength;
          (*cOutCode) = computeOutCodeX(cPos1, clipRect);
          continue;
        }
        if(*cOutCode & (1<<2)) {
          double addClippedLength = clipPosToXAlongLine(cPos1, diff, naGetRectEndXE(*clipRect));
          if(addClippedLength == -1) {retValue = NA_FALSE; break;}
          *clipLength += addClippedLength;
          (*cOutCode) = computeOutCodeY(cPos1, clipRect);
          continue;
        }
        if(*cOutCode & (1<<1)) {
          double addClippedLength = clipPosToYAlongLine(cPos1, diff, naGetRectEndYE(*clipRect));
          if(addClippedLength == -1) {retValue = NA_FALSE; break;}
          *clipLength += addClippedLength;
          (*cOutCode) = computeOutCodeX(cPos1, clipRect);
          continue;
        }
        if(*cOutCode & (1<<0)) {
          double addClippedLength = clipPosToXAlongLine(cPos1, diff, clipRect->pos.x);
          if(addClippedLength == -1) {retValue = NA_FALSE; break;}
          *clipLength += addClippedLength;
          (*cOutCode) = computeOutCodeY(cPos1, clipRect);
          continue;
        }
      }
    }
  }
  return retValue;
}


NABool karoGetOutputContextCompressHeight(const KaroOutputContext* context) {
  return context->compressHeight;
}



void karoSetOutputContextCompressHeight(KaroOutputContext* context, NABool compressHeight) {
  context->compressHeight = compressHeight;
}



NABool karoGetOutputContextStroke(const KaroOutputContext* context) {
  return (context->strokeColor != KARO_COLOR_TRANSPARENT) && (context->lineWidth != 0.f);
}



NABool karoGetOutputContextFill(const KaroOutputContext* context) {
  return naGetFlagu32(context->flags, KARO_DRAWCONTEXT_FILL);
}



NABool karoGetOutputContextAA1(const KaroOutputContext* context) {
  return naGetFlagu32(context->flags, KARO_DRAWCONTEXT_AA1);
}
NABool karoHasOutputContextAA2(const KaroOutputContext* context) {
  return naGetFlagu32(context->flags, KARO_DRAWCONTEXT_AA2);
}
NABool karoHasOutputContextAA3(const KaroOutputContext* context) {
  return naGetFlagu32(context->flags, KARO_DRAWCONTEXT_AA3);
}
NABool karoHasOutputContextAA4(const KaroOutputContext* context) {
  return naGetFlagu32(context->flags, KARO_DRAWCONTEXT_AA4);
}



void karoSetOutputContextAA1(KaroOutputContext* context, NABool aa) {
  naSetFlagu32(&context->flags, KARO_DRAWCONTEXT_AA1, aa);
}
void karoSetOutputContextAA2(KaroOutputContext* context, NABool aa) {
  naSetFlagu32(&context->flags, KARO_DRAWCONTEXT_AA2, aa);
}
void karoSetOutputContextAA3(KaroOutputContext* context, NABool aa) {
  naSetFlagu32(&context->flags, KARO_DRAWCONTEXT_AA3, aa);
}
void karoSetOutputContextAA4(KaroOutputContext* context, NABool aa) {
  naSetFlagu32(&context->flags, KARO_DRAWCONTEXT_AA4, aa);
}



NABool karoGetOutputContextClip(const KaroOutputContext* context) {
  return naIsRectEmpty(context->clipRect);
}


const float karoGetOutputContextAlpha(const KaroOutputContext* context) {
  return context->alpha;
}

const float* karoGetOutputContextStrokeColor(const KaroOutputContext* context) {
  return context->cachedStrokeColor;
}



const float* karoGetOutputContextFillColor(const KaroOutputContext* context) {
  return context->cachedFillColor;
}



void karoActivateOutputContext(KaroOutputContext* context, NARect canvasRect) {
  context->activate(context, canvasRect);
}



void karoDeactivateOutputContext(KaroOutputContext* context) {
  context->deactivate(context);
}



void karoStartOutputContextPage(KaroOutputContext* context, NARect projectionRect, float* backingColor) {
  context->startPage(context, projectionRect, backingColor);
}



void karoEndOutputContextPage(const KaroOutputContext* context) {
  context->endPage(context);
}



void karoStartOutputContextGroup(const KaroOutputContext* context, NAPos shift, double rotate, NASize scale) {
  context->startGroup(context, shift, rotate, scale);
}



void karoEndOutputContextGroup(const KaroOutputContext* context) {
  context->endGroup(context);
}



void karoDrawCircle(const KaroOutputContext* context, NAPos center, double radius, double startAng, double endAng) {
  context->drawCircle(context, center, radius, startAng, endAng);
}



void karoDrawHakaCircle(const KaroOutputContext* context, NAPos center, double radius, double startAng, double endAng) {
  NASize hakaSize = karoGetOutputContextHakaSize(context);
  karoDrawCircle(context, karoConvertHakaToPointPos(hakaSize, center), radius, startAng, endAng);
}



void karoDrawRect(const KaroOutputContext* context, NABorder2D border) {
  context->drawRect(context, border);
}



void karoDrawHakaRect(const KaroOutputContext* context, NABorder2D border) {
  NASize hakaSize = karoGetOutputContextHakaSize(context);
  karoDrawRect(context, naMakeBorder2D(
    hakaSize.width  * border.begin1,
    hakaSize.width  * border.end1,
    hakaSize.height * border.begin2,
    hakaSize.height * border.end2));
}



void karoDrawLine(const KaroOutputContext* context, NAPos pos1, NAPos pos2) {
  if(karoGetOutputContextClip(context) || karoClipLine(&pos1, &pos2, &context->clipRect, NA_NULL, NA_NULL)) {
    context->drawLine(context, pos1, pos2);
  }
}



void karoDrawHakaLine(const KaroOutputContext* context, NAPos pos1, NAPos pos2) {
  NASize hakaSize = karoGetOutputContextHakaSize(context);
  karoDrawLine(context, karoConvertHakaToPointPos(hakaSize, pos1), karoConvertHakaToPointPos(hakaSize, pos2));
}



void karoDrawHakaCubicBezier(const KaroOutputContext* context, const NAPos parameters[4]) {
  context->drawHakaCubicBezier(context, parameters);
}



void karoDrawTriangle(const KaroOutputContext* context, NAPos pos1, NAPos pos2, NAPos pos3) {
  context->drawTriangle(context, pos1, pos2, pos3);
}



void karoDrawHakaTriangle(const KaroOutputContext* context, NAPos pos1, NAPos pos2, NAPos pos3) {
  NASize hakaSize = karoGetOutputContextHakaSize(context);
  context->drawTriangle(context, karoConvertHakaToPointPos(hakaSize, pos1), karoConvertHakaToPointPos(hakaSize, pos2), karoConvertHakaToPointPos(hakaSize, pos3));
}



void karoDrawString(const KaroOutputContext* context, NAString* string) {
  context->drawString(context, string);
}



KARO_DEF NARect getViewRect(NASize viewSize, NAPos center, double zoom, int64 margin) {
  NARect viewRect = naMakeRectCombination(
    naMakePos(  center.x - (viewSize.width  * .5 / zoom) - margin,
                center.y - (viewSize.height * .5 / zoom) - margin),
    naMakePos(  center.x + (viewSize.width  * .5 / zoom) + margin,
                center.y + (viewSize.height * .5 / zoom) + margin));
  return viewRect;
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
