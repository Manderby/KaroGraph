
#include "KaroPrimitiveCircle.h"

#include "NAUtility/NAMemory.h"
#include "NAUtility/NAString.h"

#include "../../Presentation/OutputContexts/KaroOutputContext.h"
#include "../../Presentation/KaroColor.h"
#include "KaroPrimitive.h"



struct KaroPrimitiveCircle{
  KaroPrimitive primitive;
  NAPos center;
  double radius;
  double lineWidth;
  KaroColorId strokeColor;
  KaroColorId fillColor;
  double startAng;
  double endAng;
};

NA_RUNTIME_TYPE(KaroPrimitiveCircle, NA_NULL, NA_FALSE);



KARO_DEF KaroPrimitiveCircle* karoNewCirclePrimitive(NAPos center, double radius, double startAng, double endAng, double lineWidth, KaroColorId strokeColor, KaroColorId fillColor) {
  KaroPrimitiveCircle* circle = naNew(KaroPrimitiveCircle);
  karoInitPrimitive(&circle->primitive, KARO_PRIMITIVE_CIRCLE);
  circle->center = center;
  circle->radius = radius;
  circle->startAng = naDegToRad(startAng);
  circle->endAng = naDegToRad(endAng);
  circle->lineWidth = lineWidth;
  circle->strokeColor = strokeColor;
  circle->fillColor = fillColor;
  return circle;
}



KARO_DEF void karoDrawCirclePrimitive(const KaroPrimitiveCircle* circle, KaroOutputContext* context) {
  double hakaScale = karoGetOutputContextHakaScale(context);
  double silhouette = karoGetOutputContextSilhouette(context);
  if(silhouette == 0.f) {
    karoSetOutputContextLineWidth(context, circle->lineWidth * hakaScale);
    karoSetOutputContextStrokeColorId(context, karoGetOutputContextComputedForegroundColor(context, circle->strokeColor));
    karoSetOutputContextFillColorId(context, karoGetOutputContextComputedForegroundColor(context, circle->fillColor));
  }else{
    karoSetOutputContextLineWidth(context, (circle->lineWidth + silhouette) * hakaScale);
  }
  NAPos scaledCenter = {circle->center.x * hakaScale, circle->center.y * hakaScale};
  karoDrawCircle(context, scaledCenter, circle->radius * hakaScale, circle->startAng, circle->endAng);
}



KARO_DEF NAString* karoNewStringWithCirclePrimitive(KaroPrimitiveCircle* circle) {
  return naNewStringWithFormat(
    "Circle %s %s %s %s %s %s %s %s",
    karoNewStringWithDouble(circle->center.x),
    karoNewStringWithDouble(circle->center.y),
    karoNewStringWithDouble(circle->radius),
    karoNewStringWithDouble(naRadToDeg(circle->startAng)),
    karoNewStringWithDouble(naRadToDeg(circle->endAng)),
    karoNewStringWithDouble(circle->lineWidth),
    karoNewStringWithColor(circle->strokeColor),
    karoNewStringWithColor(circle->fillColor));
}



KARO_DEF KaroPrimitiveCircle* karoParseCirclePrimitive(NABufferIterator* iter) {
  KaroPrimitiveCircle* circle = karoNewCirclePrimitive(naMakePos(0., 0.), 10., 0., 0., 1., KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT);
  NAString* token;
  
  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {circle->center.x = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);
  
  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {circle->center.y = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);

  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {circle->radius = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);
  
  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {circle->startAng = naDegToRad(atof(naGetStringUTF8Pointer(token)));}
  naDelete(token);

  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {circle->endAng = naDegToRad(atof(naGetStringUTF8Pointer(token)));}
  naDelete(token);

  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {circle->lineWidth = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);

  token = naParseBufferToken(iter);
  circle->strokeColor = karoParseColor(token);
  naDelete(token);

  token = naParseBufferToken(iter);
  circle->fillColor = karoParseColor(token);
  naDelete(token);

  return circle;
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
