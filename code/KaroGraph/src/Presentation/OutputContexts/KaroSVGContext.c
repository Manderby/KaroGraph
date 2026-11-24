
#include "KaroSVGContext.h"

#include "NAMath/NACoord.h"
#include "NAStruct/NABuffer.h"
#include "NAUtility/NAString.h"
#include "NAVisual/NAColor.h"

#include "KaroOutputContext.h"
#include "../../Application/KaroMath.h"


struct KaroSVGContextData{
  NARect canvasRect;
  NABuffer* buffer;
  NABufferIterator iter;
};



void* karoAllocSVGContextData(void* systemContext) {
  NA_UNUSED(systemContext);
  KaroSVGContextData* svgContextData = naAlloc(KaroSVGContextData);
  svgContextData->buffer = naCreateBuffer(NA_FALSE);
  svgContextData->iter = naMakeBufferModifier(svgContextData->buffer);
  
  naWriteBufferLineWithFormat(&svgContextData->iter, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>");
  naWriteBufferLineWithFormat(&svgContextData->iter, "<!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\" \"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd\">");

  return svgContextData; 
}



void karoDeallocSVGContextData(void* contextData) {
  KaroSVGContextData* svgContextData = (KaroSVGContextData*)contextData;
  naClearBufferIterator(&svgContextData->iter);
  naRelease(svgContextData->buffer);
}



void karoActivateSVG(KaroOutputContext* context, NARect canvasRect) {
  KaroSVGContextData* svgContextData = karoGetSVGContextData(context);
  svgContextData->canvasRect = canvasRect;
}



void karoDeactivateSVG(KaroOutputContext* context) {
  NA_UNUSED(context);
}



void karoStartSVGPage(const KaroOutputContext* context, NARect projectionRect, float* backingColor) {
  NA_UNUSED(projectionRect);
  NA_UNUSED(backingColor);
  KaroSVGContextData* svgContextData = karoGetSVGContextData(context);
  double hakaScale = karoGetOutputContextHakaScale(context);
  naWriteBufferLineWithFormat(&svgContextData->iter, "<svg xmlns=\"http://www.w3.org/2000/svg\" xmlns:xlink=\"http://www.w3.org/1999/xlink\" xmlns:ev=\"http://www.w3.org/2001/xml-events\" version=\"1.1\" baseProfile=\"full\" width=\"%dpx\" height=\"%dpx\" viewBox=\"%f %f %f %f\">", (int)(svgContextData->canvasRect.size.width), (int)(svgContextData->canvasRect.size.height), svgContextData->canvasRect.pos.x, svgContextData->canvasRect.pos.y, svgContextData->canvasRect.size.width, svgContextData->canvasRect.size.height);

  naWriteBufferLineWithFormat(&svgContextData->iter, "<defs>");
  naWriteBufferLineWithFormat(&svgContextData->iter, "<style type=\"text/css\"><![CDATA[");
  naWriteBufferLineWithFormat(&svgContextData->iter, "text{font-family:%s,monotype;font-size:%fpx;stroke:none", karo_font_titles[karoGetOutputContextFont(context)], 15. * hakaScale);
  naWriteBufferLineWithFormat(&svgContextData->iter, "]]></style>");
  naWriteBufferLineWithFormat(&svgContextData->iter, "</defs>");
  
  karoStartSVGGroup(
    context,
    naMakePos(0., (svgContextData->canvasRect.size.height + 2 * svgContextData->canvasRect.pos.y)),
    0.,
    naMakeSizeE(1., -1.));
}



void karoEndSVGPage(const KaroOutputContext* context) {
  KaroSVGContextData* svgContextData = karoGetSVGContextData(context);
  karoEndSVGGroup(context);
  naWriteBufferLineWithFormat(&svgContextData->iter, "</svg>");
}



void karoEmitSVGToFile(const KaroOutputContext* context, NAFile* file) {
  KaroSVGContextData* svgContextData = karoGetSVGContextData(context);
  naFixBufferRange(svgContextData->buffer);
  naWriteBufferToFile(svgContextData->buffer, file);
}



void karoEmitSVGToBuffer(const KaroOutputContext* context, NABuffer* buffer) {
  KaroSVGContextData* svgContextData = karoGetSVGContextData(context);
  naFixBufferRange(svgContextData->buffer);
  NABufferIterator iter = naMakeBufferModifier(buffer);
  naWriteBufferBuffer(&iter, svgContextData->buffer, naGetBufferRange(svgContextData->buffer));
  naClearBufferIterator(&iter);
}



void karoEmitSVGToPixelBuffer(const KaroOutputContext* context, KaroPixelBuffer* buffer) {
  NA_UNUSED(context);
  NA_UNUSED(buffer);
  #ifndef NDEBUG
    karoError("This function is not possible with SVG");
  #endif
}



void karoStartSVGGroup(const KaroOutputContext* context, NAPos shift, double rotate, NASize scale) {
  KaroSVGContextData* svgContextData = karoGetSVGContextData(context);
  naWriteBufferLineWithFormat(&svgContextData->iter, "<g transform=\"");
  naWriteBufferLineWithFormat(&svgContextData->iter, "translate(%f,%f), ", shift.x, shift.y);
  naWriteBufferLineWithFormat(&svgContextData->iter, "rotate(%f), ", rotate);
  naWriteBufferLineWithFormat(&svgContextData->iter, "scale(%f,%f)", scale.width, scale.height);
  naWriteBufferLineWithFormat(&svgContextData->iter, "\" ");
  naWriteBufferLineWithFormat(&svgContextData->iter, ">");
}



void karoEndSVGGroup(const KaroOutputContext* context) {
  KaroSVGContextData* svgContextData = karoGetSVGContextData(context);
  naWriteBufferLineWithFormat(&svgContextData->iter, "</g>");
}



void karoActivateSVGStrokeColor(const KaroOutputContext* context) {
  NA_UNUSED(context);
}


void karoActivateSVGFillColor(const KaroOutputContext* context) {
  NA_UNUSED(context);
}


void karoActivateSVGLineWidth(const KaroOutputContext* context) {
  NA_UNUSED(context);
}


void karoDrawSVGLine(const KaroOutputContext* context, NAPos pos1, NAPos pos2) {
  KaroSVGContextData* svgContextData = karoGetSVGContextData(context);
  NAColor naColor;
  naFillColorWithSRGBv(&naColor, karoGetOutputContextStrokeColor(context));
  uint8 strokergba[4];
  naFillSRGBu8WithColor(strokergba, &naColor, NA_COLOR_BUFFER_RGBAPre, 1);
  naWriteBufferLineWithFormat(&svgContextData->iter, "<line ");
  naWriteBufferLineWithFormat(&svgContextData->iter, "x1=\"%f\" ", pos1.x);
  naWriteBufferLineWithFormat(&svgContextData->iter, "y1=\"%f\" ", pos1.y);
  naWriteBufferLineWithFormat(&svgContextData->iter, "x2=\"%f\" ", pos2.x);
  naWriteBufferLineWithFormat(&svgContextData->iter, "y2=\"%f\" ", pos2.y);
  naWriteBufferLineWithFormat(&svgContextData->iter, "stroke=\"rgb(%d,%d,%d)\" ", (int)strokergba[0], (int)strokergba[1], (int)strokergba[2]);
  naWriteBufferLineWithFormat(&svgContextData->iter, "stroke-opacity=\"%f\" ", karoGetOutputContextStrokeColor(context)[3]);
  naWriteBufferLineWithFormat(&svgContextData->iter, "stroke-linecap=\"round\" ");
  naWriteBufferLineWithFormat(&svgContextData->iter, "stroke-width=\"%f\"/>", karoGetOutputContextLineWidth(context));
}



void karoFinishSVGStrokeAndFill(const KaroOutputContext* context) {
  KaroSVGContextData* svgContextData = karoGetSVGContextData(context);
  NAColor naStrokeColor;
  naFillColorWithSRGBv(&naStrokeColor, karoGetOutputContextStrokeColor(context));
  uint8 strokergba[4];
  naFillSRGBu8WithColor(strokergba, &naStrokeColor, NA_COLOR_BUFFER_RGBAPre, 1);
  NAColor naFillColor;
  naFillColorWithSRGBv(&naFillColor, karoGetOutputContextFillColor(context));
  uint8 fillrgba[4];
  naFillSRGBu8WithColor(fillrgba, &naFillColor, NA_COLOR_BUFFER_RGBAPre, 1);

  if(karoGetOutputContextFill(context)) {
    naWriteBufferLineWithFormat(&svgContextData->iter, "fill=\"rgb(%d,%d,%d)\" ", (int)fillrgba[0], (int)fillrgba[1], (int)fillrgba[2]);
    naWriteBufferLineWithFormat(&svgContextData->iter, "fill-opacity=\"%f\" ", karoGetOutputContextFillColor(context)[3]);
  }else{
    naWriteBufferLineWithFormat(&svgContextData->iter, "fill=\"none\" ");
  }
  if(karoGetOutputContextStroke(context)) {
    naWriteBufferLineWithFormat(&svgContextData->iter, "stroke=\"rgb(%d,%d,%d)\" ", (int)strokergba[0], (int)strokergba[1], (int)strokergba[2]);
    naWriteBufferLineWithFormat(&svgContextData->iter, "stroke-opacity=\"%f\" ", karoGetOutputContextStrokeColor(context)[3]);
    naWriteBufferLineWithFormat(&svgContextData->iter, "stroke-width=\"%f\" ", karoGetOutputContextLineWidth(context));
  }else{
    naWriteBufferLineWithFormat(&svgContextData->iter, "stroke=\"none\" ");
  }
  naWriteBufferLineWithFormat(&svgContextData->iter, "/>");
}




void karoDrawSVGTriangle(const KaroOutputContext* context, NAPos pos1, NAPos pos2, NAPos pos3) {
  KaroSVGContextData* svgContextData = karoGetSVGContextData(context);
  NAColor naColor;
  naFillColorWithSRGBv(&naColor, karoGetOutputContextFillColor(context));
  uint8 fillrgba[4];
  naFillSRGBu8WithColor(fillrgba, &naColor, NA_COLOR_BUFFER_RGBAPre, 1);
  naWriteBufferLineWithFormat(&svgContextData->iter, "<polygon points=\"");
  naWriteBufferLineWithFormat(&svgContextData->iter, "%f, ",   pos1.x);
  naWriteBufferLineWithFormat(&svgContextData->iter, "%f, ",   pos1.y);
  naWriteBufferLineWithFormat(&svgContextData->iter, "%f, ",   pos2.x);
  naWriteBufferLineWithFormat(&svgContextData->iter, "%f, ",   pos2.y);
  naWriteBufferLineWithFormat(&svgContextData->iter, "%f, ",   pos3.x);
  naWriteBufferLineWithFormat(&svgContextData->iter, "%f\" ",   pos3.y);
  naWriteBufferLineWithFormat(&svgContextData->iter, "stroke-linejoin=\"round\" ");

  karoFinishSVGStrokeAndFill(context);
}



void karoDrawSVGRect(const KaroOutputContext* context, NABorder2D border) {
  KaroSVGContextData* svgContextData = karoGetSVGContextData(context);
  naWriteBufferLineWithFormat(&svgContextData->iter, "<polygon points=\"");
  naWriteBufferLineWithFormat(&svgContextData->iter, "%f, ",   border.begin1);
  naWriteBufferLineWithFormat(&svgContextData->iter, "%f, ",   border.end2);
  naWriteBufferLineWithFormat(&svgContextData->iter, "%f, ",   border.end1);
  naWriteBufferLineWithFormat(&svgContextData->iter, "%f, ",   border.end2);
  naWriteBufferLineWithFormat(&svgContextData->iter, "%f, ",   border.end1);
  naWriteBufferLineWithFormat(&svgContextData->iter, "%f, ",   border.begin2);
  naWriteBufferLineWithFormat(&svgContextData->iter, "%f, ",   border.begin1);
  naWriteBufferLineWithFormat(&svgContextData->iter, "%f\" ",  border.begin2);
  
  karoFinishSVGStrokeAndFill(context);
}



void karoDrawSVGCircle(const KaroOutputContext* context, NAPos center, double radius, double startAng, double endAng) {
  KaroSVGContextData* svgContextData = karoGetSVGContextData(context);
  while(endAng > startAng) {endAng -= NA_PI2;}
  while(endAng <= startAng) {endAng += NA_PI2;}
  while(startAng < 0) {startAng += NA_PI2; endAng += NA_PI2;}

  double xgrad = radius * BEZIER_CIRCLE_FACTOR;
  double ygrad = radius * BEZIER_CIRCLE_FACTOR;
  double curfrom = startAng;

  naWriteBufferStringWithFormat(&svgContextData->iter, "<path d=\"M%f %f ", (center.x + radius * naCos(curfrom)), (center.y + radius * naSin(curfrom)));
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
    
    naWriteBufferStringWithFormat(&svgContextData->iter, "C%f %f %f %f %f %f ",
                            (startx + startgx * scale),
                            (starty + startgy * scale),
                            (endx + endgx * scale),
                            (endy + endgy * scale),
                            (endx),
                            (endy));

    curfrom = curend;
  }
  naWriteBufferLineWithFormat(&svgContextData->iter, "\" ");

  karoFinishSVGStrokeAndFill(context);
}



void karoDrawSVGString(const KaroOutputContext* context, NAString* string) {
  NAColor naColor;
  naFillColorWithSRGBv(&naColor, karoGetOutputContextFillColor(context));
  uint8 fillrgba[4];
  double hakaScale = karoGetOutputContextHakaScale(context);
  naFillSRGBu8WithColor(fillrgba, &naColor, NA_COLOR_BUFFER_RGBAPre, 1);
  karoStartSVGGroup(
    context,
    naMakePos(-KARO_HAKA_SPACING_BASE * .5 * hakaScale, -KARO_HAKA_SPACING_BASE * .5 * hakaScale),
    0.,
    naMakeSizeE(1, -1));
  KaroSVGContextData* svgContextData = karoGetSVGContextData(context);
  naWriteBufferStringWithFormat(&svgContextData->iter, "<text fill=\"rgb(%d,%d,%d)\" textLength=\"%d\">", (int)fillrgba[0], (int)fillrgba[1], (int)fillrgba[2], 1);
  NAString* svgString = naNewStringXMLEncoded(string);
  naWriteBufferString(&svgContextData->iter, svgString);
  naDelete(svgString);
  naWriteBufferStringWithFormat(&svgContextData->iter, "</text>");
  karoEndSVGGroup(context);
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
