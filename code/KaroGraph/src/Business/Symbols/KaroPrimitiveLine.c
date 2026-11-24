
#include "KaroPrimitiveLine.h"

#include "NAUtility/NAMemory.h"
#include "NAUtility/NAString.h"

#include "../../Presentation/KaroColor.h"
#include "../../Presentation/OutputContexts/KaroOutputContext.h"
#include "KaroPrimitive.h"



struct KaroPrimitiveLine{
  KaroPrimitive primitive;
  NAPos pos1;
  NAPos pos2;
  double lineWidth;
  KaroColorId strokeColor;
};

NA_RUNTIME_TYPE(KaroPrimitiveLine, NA_NULL, NA_FALSE);



KARO_DEF KaroPrimitiveLine* karoNewLinePrimitive(NAPos pos1, NAPos pos2, double lineWidth, KaroColorId strokeColor) {
  KaroPrimitiveLine* line = naNew(KaroPrimitiveLine);
  karoInitPrimitive(&line->primitive, KARO_PRIMITIVE_LINE);
  line->pos1 = pos1;
  line->pos2 = pos2;
  line->lineWidth = lineWidth;
  line->strokeColor = strokeColor;
  return line;
}


KARO_DEF void karoDrawLinePrimitive(const KaroPrimitiveLine* line, KaroOutputContext* context) {
  double hakaScale = karoGetOutputContextHakaScale(context);
  double silhouette = karoGetOutputContextSilhouette(context);
  if(silhouette == 0.f) {
    karoSetOutputContextLineWidth(context, line->lineWidth * hakaScale);
    karoSetOutputContextStrokeColorId(context, karoGetOutputContextComputedForegroundColor(context, line->strokeColor));
  }else{
    karoSetOutputContextLineWidth(context, (line->lineWidth + silhouette) * hakaScale);
  }
  NAPos scaledPos1 = {line->pos1.x * hakaScale, line->pos1.y * hakaScale};
  NAPos scaledPos2 = {line->pos2.x * hakaScale, line->pos2.y * hakaScale};
  karoDrawLine(context, scaledPos1, scaledPos2);
}



KARO_DEF NAString* karoNewStringWithLinePrimitive(KaroPrimitiveLine* line) {
  return naNewStringWithFormat(
    "Line %s %s %s %s %s %s",
    karoNewStringWithDouble(line->pos1.x),
    karoNewStringWithDouble(line->pos1.y),
    karoNewStringWithDouble(line->pos2.x),
    karoNewStringWithDouble(line->pos2.y),
    karoNewStringWithDouble(line->lineWidth),
    karoNewStringWithColor(line->strokeColor));
}



KARO_DEF KaroPrimitiveLine* karoParseLinePrimitive(NABufferIterator* iter) {
  KaroPrimitiveLine* line = karoNewLinePrimitive(naMakePos(0., 0.), naMakePos(0., 0.), 1., KARO_COLOR_FOREGROUND);
  NAString* token;
  
  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {line->pos1.x = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);
  
  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {line->pos1.y = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);

  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {line->pos2.x = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);
  
  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {line->pos2.y = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);

  token = naParseBufferToken(iter);
  if(!naIsStringEmpty(token)) {line->lineWidth = atof(naGetStringUTF8Pointer(token));}
  naDelete(token);

  token = naParseBufferToken(iter);
  line->strokeColor = karoParseColor(token);
  naDelete(token);
  
  return line;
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
