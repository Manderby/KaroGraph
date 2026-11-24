
#include "KaroPrimitiveTriangle.h"

#include "NAUtility/NAMemory.h"
#include "NAUtility/NAString.h"

#include "../../Presentation/OutputContexts/KaroOutputContext.h"
#include "../../Presentation/KaroColor.h"
#include "KaroPrimitive.h"



struct KaroPrimitiveTriangle{
  KaroPrimitive primitive;
  NAPos pos1;
  NAPos pos2;
  NAPos pos3;
  double lineWidth;
  KaroColorId strokeColor;
  KaroColorId fillColor;
  NABool aa1;
  NABool aa2;
  NABool aa3;
};

NA_RUNTIME_TYPE(KaroPrimitiveTriangle, NA_NULL, NA_FALSE);



KARO_DEF KaroPrimitiveTriangle* karoNewTrianglePrimitive(NAPos pos1, NAPos pos2, NAPos pos3, double lineWidth, KaroColorId strokeColor, KaroColorId fillColor, NABool aa1, NABool aa2, NABool aa3) {
  KaroPrimitiveTriangle* triangle = naNew(KaroPrimitiveTriangle);
  karoInitPrimitive(&triangle->primitive, KARO_PRIMITIVE_TRIANGLE);
  triangle->pos1 = pos1;
  triangle->pos2 = pos2;
  triangle->pos3 = pos3;
  triangle->lineWidth = lineWidth;
  triangle->strokeColor = strokeColor;
  triangle->fillColor = fillColor;
  triangle->aa1 = aa1;
  triangle->aa2 = aa2;
  triangle->aa3 = aa3;
  return triangle;
}



KARO_DEF void karoDrawTrianglePrimitive(const KaroPrimitiveTriangle* triangle, KaroOutputContext* context) {
  double hakaScale = karoGetOutputContextHakaScale(context);
  double silhouette = karoGetOutputContextSilhouette(context);
  if(silhouette == 0.f) {
    karoSetOutputContextLineWidth(context, triangle->lineWidth * hakaScale);
    karoSetOutputContextStrokeColorId(context, karoGetOutputContextComputedForegroundColor(context, triangle->strokeColor));
    
    karoSetOutputContextAA1(context, triangle->aa1);
    karoSetOutputContextAA2(context, triangle->aa2);
    karoSetOutputContextAA3(context, triangle->aa3);
    karoSetOutputContextFillColorId(context, karoGetOutputContextComputedForegroundColor(context, triangle->fillColor));
  }else{
    karoSetOutputContextLineWidth(context, (triangle->lineWidth + silhouette) * hakaScale);
  }
  NAPos scaledPos1 = {triangle->pos1.x * hakaScale, triangle->pos1.y * hakaScale};
  NAPos scaledPos2 = {triangle->pos2.x * hakaScale, triangle->pos2.y * hakaScale};
  NAPos scaledPos3 = {triangle->pos3.x * hakaScale, triangle->pos3.y * hakaScale};
  karoDrawTriangle(context, scaledPos1, scaledPos2, scaledPos3);
}



KARO_DEF NAString* karoNewStringWithTrianglePrimitive(KaroPrimitiveTriangle* triangle) {
  return naNewStringWithFormat(
    "Triangle %s %s %s %s %s %s %s %s %s",
    karoNewStringWithDouble(triangle->pos1.x),
    karoNewStringWithDouble(triangle->pos1.y),
    karoNewStringWithDouble(triangle->pos2.x),
    karoNewStringWithDouble(triangle->pos2.y),
    karoNewStringWithDouble(triangle->pos3.x),
    karoNewStringWithDouble(triangle->pos3.y),
    karoNewStringWithDouble(triangle->lineWidth),
    karoNewStringWithColor(triangle->strokeColor),
    karoNewStringWithColor(triangle->fillColor));
}



KARO_DEF KaroPrimitiveTriangle* karoParseTrianglePrimitive(NABufferIterator* iter) {
  KaroPrimitiveTriangle* triangle = karoNewTrianglePrimitive(naMakePos(-10, -10), naMakePos(10., -10.), naMakePos(0, 10.), 1., KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT, NA_FALSE, NA_FALSE, NA_FALSE);
  NAString* token;
  
  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {triangle->pos1.x = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);
  
  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {triangle->pos1.y = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);

  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {triangle->pos2.x = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);
  
  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {triangle->pos2.y = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);

  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {triangle->pos3.x = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);
  
  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {triangle->pos3.y = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);

  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {triangle->lineWidth = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);

  token = naParseBufferToken(iter);
  triangle->strokeColor = karoParseColor(token);
  naDelete(token);

  token = naParseBufferToken(iter);
  triangle->fillColor = karoParseColor(token);
  naDelete(token);

  return triangle;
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
