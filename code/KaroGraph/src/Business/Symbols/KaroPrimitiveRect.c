
#include "KaroPrimitiveRect.h"

#include "NAUtility/NAMemory.h"
#include "NAUtility/NAString.h"

#include "../../Presentation/OutputContexts/KaroOutputContext.h"
#include "../../Presentation/KaroColor.h"
#include "KaroPrimitive.h"



struct KaroPrimitiveRect{
  KaroPrimitive primitive;
  NABorder2D border;
  double lineWidth;
  KaroColorId strokeColor;
  KaroColorId fillColor;
};

NA_RUNTIME_TYPE(KaroPrimitiveRect, NA_NULL, NA_FALSE);



KARO_DEF KaroPrimitiveRect* karoNewRectPrimitive(NABorder2D border, double lineWidth, KaroColorId strokeColor, KaroColorId fillColor) {
  KaroPrimitiveRect* rect = naNew(KaroPrimitiveRect);
  karoInitPrimitive(&rect->primitive, KARO_PRIMITIVE_RECT);
  rect->border = border;
  rect->lineWidth = lineWidth;
  rect->strokeColor = strokeColor;
  rect->fillColor = fillColor;
  return rect;
}



KARO_DEF void karoDrawRectPrimitive(const KaroPrimitiveRect* rect, KaroOutputContext* context) {
  double hakaScale = karoGetOutputContextHakaScale(context);
  double silhouette = karoGetOutputContextSilhouette(context);
  if(silhouette == 0.f) {
    karoSetOutputContextLineWidth(context, rect->lineWidth * hakaScale);
    karoSetOutputContextStrokeColorId(context, karoGetOutputContextComputedForegroundColor(context, rect->strokeColor));
    karoSetOutputContextFillColorId(context, karoGetOutputContextComputedForegroundColor(context, rect->fillColor));
  }else{
    karoSetOutputContextLineWidth(context, (rect->lineWidth + silhouette) * hakaScale);
  }
  NABorder2D scaledBorder = {
    rect->border.begin1 * hakaScale,
    rect->border.end1 * hakaScale,
    rect->border.begin2 * hakaScale,
    rect->border.end2 * hakaScale};
  karoDrawRect(context, scaledBorder);
}



KARO_DEF NAString* karoNewStringWithRectPrimitive(KaroPrimitiveRect* rect) {
  return naNewStringWithFormat(
    "Rect %s %s %s %s %s %s %s",
    karoNewStringWithDouble(rect->border.end2),
    karoNewStringWithDouble(rect->border.end1),
    karoNewStringWithDouble(rect->border.begin2),
    karoNewStringWithDouble(rect->border.begin1),
    karoNewStringWithDouble(rect->lineWidth),
    karoNewStringWithColor(rect->strokeColor),
    karoNewStringWithColor(rect->fillColor));
}



KARO_DEF KaroPrimitiveRect* karoParseRectPrimitive(NABufferIterator* iter) {
  KaroPrimitiveRect* rect = karoNewRectPrimitive(naMakeBorder2D(10., 10., 10., 10.), 1., KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT);
  NAString* token;
  
  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {rect->border.end2 = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);
  
  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {rect->border.end1 = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);

  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {rect->border.begin2 = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);
  
  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {rect->border.begin1 = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);

  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {rect->lineWidth = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);

  token = naParseBufferToken(iter);
  rect->strokeColor = karoParseColor(token);
  naDelete(token);

  token = naParseBufferToken(iter);
  rect->fillColor = karoParseColor(token);
  naDelete(token);

  return rect;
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
