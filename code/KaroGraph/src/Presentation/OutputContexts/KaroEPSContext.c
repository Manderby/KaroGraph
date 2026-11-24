
#include "KaroEPSContext.h"

#include "NAStruct/NABuffer.h"
#include "NAUtility/NAString.h"
#include "NAVisual/NAColor.h"

#include "../../Application/KaroMath.h"
#include "KaroOutputContext.h"


struct KaroEPSContextData{
  NABuffer* buffer;
  NABufferIterator iter;
  NARect canvasRect;
};



void* karoAllocEPSContextData(void* systemContext) {
  NA_UNUSED(systemContext);
  KaroEPSContextData* epsContextData = naAlloc(KaroEPSContextData);
  epsContextData->buffer = naCreateBuffer(NA_FALSE);
  epsContextData->iter = naMakeBufferModifier(epsContextData->buffer);
  
  naWriteBufferLineWithFormat(&epsContextData->iter, "%%!PS-Adobe-3.0 EPSF-3.0");
  naWriteBufferLineWithFormat(&epsContextData->iter, "%%%%Creator: Karo Graph");

  return epsContextData; 
}



void karoDeallocEPSContextData(void* contextData) {
  KaroEPSContextData* epsContextData = (KaroEPSContextData*)contextData;
  naClearBufferIterator(&epsContextData->iter);
  naRelease(epsContextData->buffer);
}



void karoActivateEPS(KaroOutputContext* context, NARect canvasRect) {
  KaroEPSContextData* epsContextData = karoGetEPSContextData(context);
  epsContextData->canvasRect = canvasRect;
}



void karoDeactivateEPS(KaroOutputContext* context) {
  NA_UNUSED(context);
}



void karoStartEPSPage(const KaroOutputContext* context, NARect projectionRect, float* backingColor) {
  NA_UNUSED(projectionRect);
  NA_UNUSED(backingColor);
  KaroEPSContextData* epsContextData = karoGetEPSContextData(context);
  double hakaScale = karoGetOutputContextHakaScale(context);
  epsContextData->canvasRect = epsContextData->canvasRect;
  naWriteBufferLineWithFormat(&epsContextData->iter, "%%%%BoundingBox: 0 0 %d %d", (int)(epsContextData->canvasRect.size.width), (int)(epsContextData->canvasRect.size.height));
  naWriteBufferLineWithFormat(&epsContextData->iter, "1 setlinecap");
  naWriteBufferLineWithFormat(&epsContextData->iter, "1 setlinejoin");
  naWriteBufferLineWithFormat(&epsContextData->iter, "1 1 scale");
  naWriteBufferLineWithFormat(&epsContextData->iter, "%1.1f %1.1f translate", -epsContextData->canvasRect.pos.x, -epsContextData->canvasRect.pos.y);
  naWriteBufferLineWithFormat(&epsContextData->iter, "/%s findfont %f scalefont setfont", karo_ps_font_titles[karoGetOutputContextFont(context)], 15. * hakaScale);
}



void karoEndEPSPage(const KaroOutputContext* context) {
  KaroEPSContextData* epsContextData = karoGetEPSContextData(context);
  naWriteBufferLineWithFormat(&epsContextData->iter, "showpage");
}



void karoEmitEPSToFile(const KaroOutputContext* context, NAFile* file) {
  KaroEPSContextData* epsContextData = karoGetEPSContextData(context);
  naFixBufferRange(epsContextData->buffer);
  naWriteBufferToFile(epsContextData->buffer, file);
}



void karoEmitEPSToBuffer(const KaroOutputContext* context, NABuffer* buffer) {
  KaroEPSContextData* epsContextData = karoGetEPSContextData(context);
  naFixBufferRange(epsContextData->buffer);
  NABufferIterator iter = naMakeBufferMutator(buffer);
  naWriteBufferBuffer(&iter, epsContextData->buffer, naGetBufferRange(epsContextData->buffer));
  naClearBufferIterator(&iter);
}



void karoEmitEPSToPixelBuffer(const KaroOutputContext* context, KaroPixelBuffer* buffer) {
  NA_UNUSED(context);
  NA_UNUSED(buffer);
  #ifndef NDEBUG
    karoError("This function is not possible with EPS");
  #endif
}



void karoStartEPSGroup(const KaroOutputContext* context, NAPos shift, double rotate, NASize scale) {
  KaroEPSContextData* epsContextData = karoGetEPSContextData(context);
  naWriteBufferLineWithFormat(&epsContextData->iter, "gsave");
  naWriteBufferLineWithFormat(&epsContextData->iter, "%f %f translate", shift.x, shift.y);
  naWriteBufferLineWithFormat(&epsContextData->iter, "%f rotate", rotate);
  naWriteBufferLineWithFormat(&epsContextData->iter, "%f %f scale", scale.width, scale.height);
}



void karoEndEPSGroup(const KaroOutputContext* context) {
  KaroEPSContextData* epsContextData = karoGetEPSContextData(context);
  naWriteBufferLineWithFormat(&epsContextData->iter, "grestore");
}



void karoActivateEPSStrokeColor(const KaroOutputContext* context) {
  KaroEPSContextData* epsContextData = karoGetEPSContextData(context);
  const float* strokeColor = karoGetOutputContextStrokeColor(context);
  if(karoAreOutputContextColorsCMYK(context)) {
    naWriteBufferLineWithFormat(&epsContextData->iter, "%f %f %f %f setcmykcolor", strokeColor[0], strokeColor[1], strokeColor[2], strokeColor[3]);
  }else{
    NAColor naColor;
    naFillColorWithSRGBv(&naColor, strokeColor);
    uint8 color[4];
    naFillSRGBu8WithColor(color, &naColor, NA_COLOR_BUFFER_RGBA, 1);
    naWriteBufferLineWithFormat(&epsContextData->iter, "%f %f %f setrgbcolor", color[0] / 255., color[1] / 255., color[2] / 255.);
  }
}


void karoActivateEPSFillColor(const KaroOutputContext* context) {
  KaroEPSContextData* epsContextData = karoGetEPSContextData(context);
  const float* fillColor = karoGetOutputContextFillColor(context);
  if(karoAreOutputContextColorsCMYK(context)) {
    naWriteBufferLineWithFormat(&epsContextData->iter, "%f %f %f %f setcmykcolor", fillColor[0], fillColor[1], fillColor[2], fillColor[3]);
  }else{
    NAColor naColor;
    naFillColorWithSRGBv(&naColor, fillColor);
    uint8 color[4];
    naFillSRGBu8WithColor(color, &naColor, NA_COLOR_BUFFER_RGBA, 1);
    naWriteBufferLineWithFormat(&epsContextData->iter, "%f %f %f setrgbcolor", color[0] / 255., color[1] / 255., color[2] / 255.);
  }
}



void karoActivateEPSLineWidth(const KaroOutputContext* context) {
  KaroEPSContextData* epsContextData = karoGetEPSContextData(context);
  naWriteBufferLineWithFormat(&epsContextData->iter, "%f setlinewidth", karoGetOutputContextLineWidth(context));
}



void karoDrawEPSLine(const KaroOutputContext* context, NAPos pos1, NAPos pos2) {
  KaroEPSContextData* epsContextData = karoGetEPSContextData(context);
  naWriteBufferLineWithFormat(&epsContextData->iter, "newpath %f %f moveto %f %f lineto stroke", pos1.x, pos1.y, pos2.x, pos2.y);
}



void karoFinishEPSStrokeAndFill(const KaroOutputContext* context) {
  KaroEPSContextData* epsContextData = karoGetEPSContextData(context);
  NABool strokeandfill = karoGetOutputContextStroke(context) && karoGetOutputContextFill(context);
  if(strokeandfill) {
    naWriteBufferStringWithFormat(&epsContextData->iter, "gsave ");
  }
  if(karoGetOutputContextFill(context)) {
    karoActivateEPSFillColor(context);
    naWriteBufferStringWithFormat(&epsContextData->iter, "fill ");
  }
  if(strokeandfill) {
    naWriteBufferStringWithFormat(&epsContextData->iter, "grestore ");
  }
  if(karoGetOutputContextStroke(context)) {
    karoActivateEPSStrokeColor(context);
    naWriteBufferStringWithFormat(&epsContextData->iter, "stroke ");
  }
  naWriteBufferNewLine(&epsContextData->iter);
}



void karoDrawEPSTriangle(const KaroOutputContext* context, NAPos pos1, NAPos pos2, NAPos pos3) {
  KaroEPSContextData* epsContextData = karoGetEPSContextData(context);
  naWriteBufferLineWithFormat(&epsContextData->iter, "newpath %f %f moveto %f %f lineto %f %f lineto closepath", pos1.x, pos1.y, pos2.x, pos2.y, pos3.x, pos3.y);

  karoFinishEPSStrokeAndFill(context);
}



void karoDrawEPSRect(const KaroOutputContext* context, NABorder2D border) {
  KaroEPSContextData* epsContextData= karoGetEPSContextData(context);
  naWriteBufferLineWithFormat(&epsContextData->iter, "newpath %f %f moveto %f %f lineto %f %f lineto %f %f lineto closepath",
    border.begin1,  border.end2,
    border.end1, border.end2,
    border.end1, border.begin2,
    border.begin1,  border.begin2);

  karoFinishEPSStrokeAndFill(context);
}



void karoDrawEPSCircle(const KaroOutputContext* context, NAPos center, double radius, double startAng, double endAng) {
  KaroEPSContextData* epsContextData = karoGetEPSContextData(context);
  
  while(endAng > startAng) {endAng -= NA_PI2;}
  while(endAng <= startAng) {endAng += NA_PI2;}
  while(startAng < 0) {startAng += NA_PI2; endAng += NA_PI2;}

  double xgrad = radius * BEZIER_CIRCLE_FACTOR;
  double ygrad = radius * BEZIER_CIRCLE_FACTOR;
  double curfrom = startAng;

  naWriteBufferStringWithFormat(&epsContextData->iter, "newpath %f %f moveto ", center.x + radius * naCos(curfrom), center.y + radius * naSin(curfrom));
  while(1) {
    if(curfrom >= endAng) {break;}
    double startgx = -naSin(curfrom) * xgrad;
    double startgy = naCos(curfrom) * ygrad;
    int64 quadrant = (int64)naFloor(curfrom / NA_PI_HALF);
    double curend = (quadrant + 1) * NA_PI_HALF;
    if(curend > endAng) {curend = endAng;}
    double endgx = naSin(curend) * xgrad;
    double endgy = -naCos(curend) * ygrad;
    double scale = (curend - curfrom) / NA_PI_HALF;
    double startx = center.x + radius * naCos(curfrom);
    double starty = center.y + radius * naSin(curfrom);
    double endx = center.x + radius * naCos(curend);
    double endy = center.y + radius * naSin(curend);
    
    naWriteBufferStringWithFormat(&epsContextData->iter, "%f %f %f %f %f %f curveto ",
                            startx + startgx * scale,
                            starty + startgy * scale,
                            endx + endgx * scale,
                            endy + endgy * scale,
                            endx,
                            endy);
    curfrom = curend;
  }
  
  karoFinishEPSStrokeAndFill(context);
}



void karoDrawEPSString(const KaroOutputContext* context, NAString* string) {
  KaroEPSContextData* epsContextData = karoGetEPSContextData(context);
  double hakaScale = karoGetOutputContextHakaScale(context);

  size_t len = naGetStringByteSize(string);
  for(size_t i = 0; i < len; ++i) {
    char characters[3];
    switch(naGetStringChar(string, i)) {
    case '\\':
      characters[0] = '\\';
      characters[1] = '\\';
      characters[2] = '\0';
      break;
    case '(':
      characters[0] = '\\';
      characters[1] = '(';
      characters[2] = '\0';
      break;
    case ')':
      characters[0] = '\\';
      characters[1] = ')';
      characters[2] = '\0';
      break;
    default:
      characters[0] = naGetStringChar(string, i);
      characters[1] = '\0';
      break;
    }
    naWriteBufferStringWithFormat(&epsContextData->iter, "%f %f moveto (%s) show ", -KARO_HAKA_SPACING_BASE * .5 * hakaScale, -KARO_HAKA_SPACING_BASE * .5 * hakaScale, characters);
  }
  naWriteBufferNewLine(&epsContextData->iter);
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
