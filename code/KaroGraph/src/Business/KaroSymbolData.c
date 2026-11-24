
#include "KaroSymbolData.h"

#include "NAApp/NAApp.h"
#include "NAVisual/NAImage.h"
#include "NAStruct/NAList.h"
#include "NAUtility/NAString.h"

#include "../Application/KaroApplication.h"
#include "../Application/KaroPreferences.h"
#include "../Data/Assets/KaroAsset.h"
#include "../Presentation/KaroUIMetrics.h"
#include "../Presentation/OutputContexts/KaroOutputContext.h"
#include "Symbols/KaroPrimitive.h"
#include "Symbols/KaroPrimitiveCircle.h"
#include "Symbols/KaroPrimitiveLine.h"
#include "Symbols/KaroPrimitiveRect.h"
#include "Symbols/KaroPrimitiveTriangle.h"

#include "../Presentation/OutputContexts/KaroMetalContext.h"
#include "../Presentation/OutputContexts/KaroOpenGLContext.h"


struct KaroSymbolData{
  NAList primitives;
  NAString* name;
  NAString* code;
  NAUTF8Char ascii;
  NABool large;
  NABool invertBlack;
};



KARO_HDEF void karo_DestructSymbolData(KaroSymbolData*);
NA_RUNTIME_TYPE(KaroSymbolData, karo_DestructSymbolData, NA_FALSE);



KARO_DEF KaroSymbolData* karoNewSymbolData() {
  KaroSymbolData* symbolData = naNew(KaroSymbolData);

  naInitList(&symbolData->primitives);
  symbolData->name = naNewString();
  symbolData->code = naNewString();
  symbolData->ascii = KARO_DEFAULT_ASCII;
  symbolData->large = NA_FALSE;
  symbolData->invertBlack = NA_FALSE;

  return symbolData;
}



KARO_HDEF void karo_DestructSymbolData(KaroSymbolData* symbolData) {
  naClearList(&symbolData->primitives, (NAMutator)naDelete);
  naDelete(symbolData->name);
  naDelete(symbolData->code);
}



KARO_DEF KaroSymbolData* karoNewSymbolDataWithData(const KaroSymbolData* symbolData) {
  KaroSymbolData* newSymbolData = naNew(KaroSymbolData);

  naInitList(&newSymbolData->primitives);
  newSymbolData->name = naNewStringExtraction(symbolData->name, 0, -1);
  newSymbolData->code = naNewString();
  karoSetSymbolDataCode(newSymbolData, naGetStringUTF8Pointer(karoGetSymbolDataCode(symbolData)));
  newSymbolData->ascii = symbolData->ascii;
  newSymbolData->large = symbolData->large;
  newSymbolData->invertBlack = symbolData->invertBlack;
  
  return newSymbolData;
}



KARO_DEF const NAString* karoGetSymbolDataCode(const KaroSymbolData* symbolData) {
  return symbolData->code;
}

KARO_DEF void karoSetSymbolDataCode(KaroSymbolData* symbolData, const NAUTF8Char* code) {
  naDelete(symbolData->code);
  symbolData->code = naNewStringWithFormat(code);
  naEmptyList(&symbolData->primitives, (NAMutator)naDelete);

  NABufferIterator iter = naMakeBufferMutator(naGetStringBufferMutable(symbolData->code));
  naLocateBufferAtStart(&iter, 0);
  while(1) {
    NAString* line = naParseBufferLine(&iter, NA_TRUE);
    if(naIsStringEmpty(line)) {naDelete(line); break;}
    KaroPrimitive* prim = karoParsePrimitive(line);
    if(prim) {naAddListLastMutable(&symbolData->primitives, prim);}
    naDelete(line);
  }
  naClearBufferIterator(&iter);
}



KARO_DEF const NAUTF8Char* karoGetSymbolDataName(const KaroSymbolData* symbolData) {
  return naGetStringUTF8Pointer(symbolData->name);
}

KARO_DEF void karoSetSymbolDataName(KaroSymbolData* symbolData, const NAUTF8Char* name) {
  naDelete(symbolData->name);
  symbolData->name = naNewStringWithFormat(name);
}



KARO_DEF NAUTF8Char karoGetSymbolDataAscii(const KaroSymbolData* symbolData) {
  return symbolData->ascii;
}
KARO_DEF void karoSetSymbolDataAscii(KaroSymbolData* symbolData, NAUTF8Char ascii) {
  symbolData->ascii = ascii;
}
KARO_DEF NABool karoGetSymbolDataLarge(const KaroSymbolData* symbolData) {
  return symbolData->large;
}
KARO_DEF void karoSetSymbolDataLarge(KaroSymbolData* symbolData, NABool large) {
  symbolData->large = large;
}
KARO_DEF NABool karoGetSymbolDataInvertBlack(const KaroSymbolData* symbolData) {
  return symbolData->invertBlack;
}
KARO_DEF void karoSetSymbolDataInvertBlack(KaroSymbolData* symbolData, NABool invertBlack) {
  symbolData->invertBlack = invertBlack;
}



KARO_DEF NABool karoIsSymbolDataEmpty(const KaroSymbolData* symbolData) {
  return naIsListEmpty(&symbolData->primitives);
}

KARO_DEF void karoAddSymbolDataPrimitive(KaroSymbolData* symbolData, KaroPrimitive* prim) {
  naAddListLastMutable(&symbolData->primitives, prim);
}

KARO_DEF void karoMakeSymbolDataCode(KaroSymbolData* symbolData) {
  naDelete(symbolData->code);
  symbolData->code = naNewString();

  NAListIterator iter = naMakeListAccessor(&symbolData->primitives);
  while(naIterateList(&iter)) {
    const KaroPrimitive* prim = naGetListCurConst(&iter);

    NAString* primCode;
    switch(karoGetPrimitiveType(prim)) {
    case KARO_PRIMITIVE_LINE:     primCode = karoNewStringWithLinePrimitive     ((KaroPrimitiveLine*)prim);     break;
    case KARO_PRIMITIVE_CIRCLE:   primCode = karoNewStringWithCirclePrimitive   ((KaroPrimitiveCircle*)prim);   break;
    case KARO_PRIMITIVE_RECT:     primCode = karoNewStringWithRectPrimitive     ((KaroPrimitiveRect*)prim);     break;
    case KARO_PRIMITIVE_TRIANGLE: primCode = karoNewStringWithTrianglePrimitive ((KaroPrimitiveTriangle*)prim); break;
    default:
      #if NA_DEBUG
        naCrash("Invalid primitive");
      #endif
      break;
    }
    naAppendStringString(symbolData->code, primCode);
    naAppendStringFormat(symbolData->code, NA_NL);
    naDelete(primCode);
  }
  naClearListIterator(&iter);
  naFixBufferRange(naGetStringBufferMutable(symbolData->code));
}



KARO_HDEF void karo_DrawSymbolDataASCII(const KaroSymbolData* symbolData, KaroOutputContext* context) {
  NAString* symbolstring = naNewStringWithFormat("%c", karoGetSymbolDataAscii(symbolData));
  karoDrawString(context, symbolstring);
  naDelete(symbolstring);
}



KARO_DEF void karoDrawSymbolDataNonAscii(const KaroSymbolData* symbolData, KaroOutputContext* context) {
  karoDrawSymbolData(symbolData, context, NA_FALSE);
}

KARO_DEF void karoDrawSymbolData(const KaroSymbolData* symbolData, KaroOutputContext* context, NABool isASCII) {
  if(karoGetOutputContextDrawTarget(context) == KARO_DRAW_TARGET_TXT) {
    karo_DrawSymbolDataASCII(symbolData, context);
  }else{
    if(isASCII && (karoGetOutputContextDrawTarget(context) != KARO_DRAW_TARGET_OPENGL) && (karoGetOutputContextDrawTarget(context) != KARO_DRAW_TARGET_METAL)) {
      karo_DrawSymbolDataASCII(symbolData, context);
    }else{
      NAListIterator iter = naMakeListAccessor(&symbolData->primitives);
      while(naIterateList(&iter)) {
        const KaroPrimitive* prim = naGetListCurConst(&iter);

        karoSetOutputContextInvertBlack(context, symbolData->invertBlack);
        karoDrawPrimitive(prim, context);
      }
      naClearListIterator(&iter);
    }
  }
}



KARO_HDEF NAImage* karo_CreateSymbolDataImage(const KaroSymbolData* symbolData, double factor, size_t subPixels, KaroToolsSize toolsSize, NARect projectionRect) {
  NASizes canvasSize1x = karoGetUIMetricButtonSize(toolsSize);
  if(karoIsSymbolDataEmpty(symbolData)) {
    return naCreateImageCopy(karoGetMiscImage(KARO_MISC_ASSET_NO_CONTENT, toolsSize));
  }else{
    KaroOutputContext* offscreenRendererContext = karoGetOffscreenRendererUsesMetal()
      ? karoGetOffscreenRendererMetal()
      : karoGetOffscreenRendererOpenGL();
       
    NARect canvasRect = naMakeRect(
      naMakePosZero(),
      naMakeSize(
        naFloor((double)canvasSize1x.width  * factor) * (double)subPixels,
        naFloor((double)canvasSize1x.height * factor) * (double)subPixels));
         
    karoActivateOutputContext(offscreenRendererContext, canvasRect);
    karoSetOutputContextZoom(offscreenRendererContext, factor);

   
    float backingColor[4] = {0.0f, 0.0f, 0.0f, 0.0f};

    karoStartOutputContextPage(
      offscreenRendererContext,
      projectionRect,
      backingColor);

    karoDrawSymbolDataNonAscii(symbolData, offscreenRendererContext);

    karoEndOutputContextPage(offscreenRendererContext);

    KaroPixelBuffer pixelBuffer;
    karoEmitOutputContextToPixelBuffer(offscreenRendererContext, &pixelBuffer);

    karoDeactivateOutputContext(offscreenRendererContext);

    NASizes canvasSize = naMakeSizes(
      (size_t)canvasRect.size.width,
      (size_t)canvasRect.size.height);

    NAImage* symbolImage = naCreateImage(canvasSize, NA_NULL);
    naFillImageWithu8(symbolImage, pixelBuffer.buf, NA_FALSE, NA_COLOR_BUFFER_RGBA);

    while(subPixels != 1) {
      NAImage* tmpImage = naCreateImageWithHalfSize(symbolImage);
      naRelease(symbolImage);
      symbolImage = tmpImage;
      subPixels /= 2;
    }
    
    return symbolImage;
  }
}





KARO_DEF NAImage* karoCreateSymbolDataImage(
  const KaroSymbolData* symbolData,
  double factor,
  KaroToolsSize toolsSize,
  NARect projectionRect)
{
  return karo_CreateSymbolDataImage(
    symbolData,
    factor,
    karoGetSubpixels(),
    toolsSize,
    projectionRect);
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
