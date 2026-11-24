
#include "KaroPDFContext.h"

#if NA_OS == NA_OS_MAC_OS_X

#include "NAMath/NACoord.h"
#include "NAUtility/NAFile.h"
#include "NAVisual/NAColor.h"

#include "KaroOutputContext.h"
#include "../../Application/KaroMath.h"

#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CTFont.h>
#include <CoreText/CTLine.h>
#include <CoreText/CTRun.h>


struct KaroPDFContextData{
  NARect canvasRect;
  CGContextRef systemContext;
  NABool ownContext;
  CFMutableDataRef data;
  CTFontRef ctFont;
};



void* karoAllocPDFContextData(void* systemContext) {
  KaroPDFContextData* pdfContextData = naAlloc(KaroPDFContextData);
  
  if(systemContext) {
    pdfContextData->ownContext = NA_FALSE;
    pdfContextData->systemContext = systemContext;
  }else{  
    pdfContextData->ownContext = NA_TRUE;
    pdfContextData->data = CFDataCreateMutable(NA_NULL, 0);
    CGDataConsumerRef dataConsumer = CGDataConsumerCreateWithCFData(pdfContextData->data);
    
    CFMutableDictionaryRef dict = CFDictionaryCreateMutable(NULL, 0, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
    CFDictionarySetValue(dict, kCGPDFContextCreator, CFSTR("Karo Graph"));

    pdfContextData->systemContext = CGPDFContextCreate (dataConsumer, NA_NULL, dict);
    CFRelease(dict);
    
    CGDataConsumerRelease (dataConsumer);
  }

  return pdfContextData; 
}



void karoDeallocPDFContextData(void* contextData) {
  KaroPDFContextData* pdfContextData = (KaroPDFContextData*)contextData;
  if(pdfContextData->ownContext) {
//    CGContextRelease(pdfContextData->context); // Strangely, this can not be done here.
    CFRelease(pdfContextData->data);
  }
}



void karoActivatePDF(KaroOutputContext* context, NARect canvasRect) {
  KaroPDFContextData* pdfContextData = karoGetPDFContextData(context);
  pdfContextData->canvasRect = canvasRect;
}



void karoDeactivatePDF(KaroOutputContext* context) {
  NA_UNUSED(context);
}



void karoStartPDFPage(const KaroOutputContext* context, NARect projectionRect, float* backingColor) {
  NA_UNUSED(projectionRect);
  NA_UNUSED(backingColor);
  KaroPDFContextData* pdfContextData = karoGetPDFContextData(context);
  double hakaScale = karoGetOutputContextHakaScale(context);
  
  if(pdfContextData->ownContext) {
    CGRect cgmediaRect = CGRectMake(0, 0, pdfContextData->canvasRect.size.width, pdfContextData->canvasRect.size.height);
    CGContextBeginPage(pdfContextData->systemContext, &cgmediaRect);
  }
  CGContextTranslateCTM(pdfContextData->systemContext, -pdfContextData->canvasRect.pos.x, -pdfContextData->canvasRect.pos.y);
  CGContextSetLineCap(pdfContextData->systemContext, kCGLineCapRound);
  CGContextSetLineJoin(pdfContextData->systemContext, kCGLineJoinRound);
  
  CFStringRef fontName = CFStringCreateWithCString(
    kCFAllocatorDefault,
    karo_font_titles[karoGetOutputContextFont(context)],
    kCFStringEncodingUTF8);
  pdfContextData->ctFont = CTFontCreateWithName(fontName, 15 * hakaScale, NULL);
  CFRelease(fontName);
}



void karoEndPDFPage(const KaroOutputContext* context) {
  KaroPDFContextData* pdfContextData = karoGetPDFContextData(context);
  if(pdfContextData->ownContext) {
    CGContextEndPage(pdfContextData->systemContext);
    CFRelease(pdfContextData->ctFont);
  }
}



void karoEmitPDFToFile(const KaroOutputContext* context, NAFile* file) {
  KaroPDFContextData* pdfContextData = karoGetPDFContextData(context);
    CGContextRelease(pdfContextData->systemContext); // Strangely, this has to be done here.
  naWriteFileBytes(file, CFDataGetBytePtr(pdfContextData->data), CFDataGetLength(pdfContextData->data));
}



void karoEmitPDFToBuffer(const KaroOutputContext* context, NABuffer* buffer) {
  KaroPDFContextData* pdfContextData = karoGetPDFContextData(context);
    CGContextRelease(pdfContextData->systemContext); // Strangely, this has to be done here.
  NABufferIterator iter = naMakeBufferModifier(buffer);
  naWriteBufferBytes(&iter, CFDataGetBytePtr(pdfContextData->data), (size_t)CFDataGetLength(pdfContextData->data));
  naClearBufferIterator(&iter);
}



void karoEmitPDFToPixelBuffer(const KaroOutputContext* context, KaroPixelBuffer* buffer) {
  NA_UNUSED(context);
  NA_UNUSED(buffer);
  #ifndef NDEBUG
    karoError("This function is not possible with PDF");
  #endif
}



void karoStartPDFGroup(const KaroOutputContext* context, NAPos shift, double rotate, NASize scale) {
  KaroPDFContextData* pdfContextData = karoGetPDFContextData(context);
  CGContextSaveGState(pdfContextData->systemContext);
  CGContextTranslateCTM(pdfContextData->systemContext, shift.x, shift.y);
  CGContextRotateCTM(pdfContextData->systemContext, rotate);
  CGContextScaleCTM(pdfContextData->systemContext, scale.width, scale.height);
}



void karoEndPDFGroup(const KaroOutputContext* context) {
  KaroPDFContextData* pdfContextData = karoGetPDFContextData(context);
  CGContextRestoreGState(pdfContextData->systemContext);
}



void karoActivatePDFStrokeColor(const KaroOutputContext* context) {
  KaroPDFContextData* pdfContextData = karoGetPDFContextData(context);
  const float* strokeColor = karoGetOutputContextStrokeColor(context);
  if(karoAreOutputContextColorsCMYK(context)) {
    CGContextSetCMYKStrokeColor(pdfContextData->systemContext, strokeColor[0], strokeColor[1], strokeColor[2], strokeColor[3], 1.);
  }else{
    NAColor naColor;
    naFillColorWithSRGBv(&naColor, strokeColor);
    uint8 color[4];
    naFillSRGBu8WithColor(color, &naColor, NA_COLOR_BUFFER_RGBA, 1);
    CGContextSetRGBStrokeColor(pdfContextData->systemContext, color[0] / 255., color[1] / 255., color[2] / 255., color[3] / 255.);
  }
}


void karoActivatePDFFillColor(const KaroOutputContext* context) {
  KaroPDFContextData* pdfContextData = karoGetPDFContextData(context);
  const float* fillColor = karoGetOutputContextFillColor(context);
  if(karoAreOutputContextColorsCMYK(context)) {
    CGContextSetCMYKFillColor(pdfContextData->systemContext, fillColor[0], fillColor[1], fillColor[2], fillColor[3], 1.);
  }else{
    NAColor naColor;
    naFillColorWithSRGBv(&naColor, fillColor);
    uint8 color[4];
    naFillSRGBu8WithColor(color, &naColor, NA_COLOR_BUFFER_RGBA, 1);
    CGContextSetRGBFillColor(pdfContextData->systemContext, color[0] / 255., color[1] / 255., color[2] / 255., color[3] / 255.);
  }
}


void karoActivatePDFLineWidth(const KaroOutputContext* context) {
  KaroPDFContextData* pdfContextData = karoGetPDFContextData(context);
  CGContextSetLineWidth(pdfContextData->systemContext, karoGetOutputContextLineWidth(context));
}


void karoDrawPDFLine(const KaroOutputContext* context, NAPos pos1, NAPos pos2) {
  KaroPDFContextData* pdfContextData = karoGetPDFContextData(context);
  CGContextMoveToPoint(pdfContextData->systemContext, pos1.x, pos1.y);
  CGContextAddLineToPoint(pdfContextData->systemContext, pos2.x, pos2.y);
  CGContextStrokePath(pdfContextData->systemContext);
}



void karoFinishPDFStrokeAndFill(const KaroOutputContext* context) {
  KaroPDFContextData* pdfContextData = karoGetPDFContextData(context);  
  
  NABool strokeandfill = karoGetOutputContextStroke(context) && karoGetOutputContextFill(context);
  CGPathRef path = NA_NULL;
  if(strokeandfill) {
    path = CGContextCopyPath(pdfContextData->systemContext);
  }
  if(karoGetOutputContextFill(context)) {
    karoActivatePDFFillColor(context);
    CGContextFillPath(pdfContextData->systemContext);
  }
  if(strokeandfill) {
    CGContextAddPath(pdfContextData->systemContext, path);
    CGPathRelease(path);
  }
  if(karoGetOutputContextStroke(context)) {
    karoActivatePDFStrokeColor(context);
    CGContextStrokePath(pdfContextData->systemContext);
  }
}



void karoDrawPDFTriangle(const KaroOutputContext* context, NAPos pos1, NAPos pos2, NAPos pos3) {
  KaroPDFContextData* pdfContextData = karoGetPDFContextData(context);
  CGContextMoveToPoint(pdfContextData->systemContext, pos1.x, pos1.y);
  CGContextAddLineToPoint(pdfContextData->systemContext, pos2.x, pos2.y);
  CGContextAddLineToPoint(pdfContextData->systemContext, pos3.x, pos3.y);
  CGContextClosePath(pdfContextData->systemContext);

  karoFinishPDFStrokeAndFill(context);
}



void karoDrawPDFRect(const KaroOutputContext* context, NABorder2D border) {
  KaroPDFContextData* pdfContextData = karoGetPDFContextData(context);  

  CGContextMoveToPoint(pdfContextData->systemContext,    border.begin1,  border.end2);
  CGContextAddLineToPoint(pdfContextData->systemContext, border.end1, border.end2);
  CGContextAddLineToPoint(pdfContextData->systemContext, border.end1, border.begin2);
  CGContextAddLineToPoint(pdfContextData->systemContext, border.begin1,  border.begin2);
  CGContextClosePath(pdfContextData->systemContext);

  karoFinishPDFStrokeAndFill(context);
}



void karoDrawPDFCircle(const KaroOutputContext* context, NAPos center, double radius, double startAng, double endAng) {
  KaroPDFContextData* pdfContextData = karoGetPDFContextData(context);  

  while(endAng > startAng) {endAng -= NA_PI2;}
  while(endAng <= startAng) {endAng += NA_PI2;}
  while(startAng < 0) {startAng += NA_PI2; endAng += NA_PI2;}

  double xgrad = radius * BEZIER_CIRCLE_FACTOR;
  double ygrad = radius * BEZIER_CIRCLE_FACTOR;
  double curfrom = startAng;

  CGContextMoveToPoint(pdfContextData->systemContext, center.x + radius * naCos(curfrom), center.y + radius * naSin(curfrom));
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
    
    CGContextAddCurveToPoint(pdfContextData->systemContext,
                            startx + startgx * scale,
                            starty + startgy * scale,
                            endx + endgx * scale,
                            endy + endgy * scale,
                            endx,
                            endy);

    curfrom = curend;
  }
  
  karoFinishPDFStrokeAndFill(context);
}



void karoDrawPDFString(const KaroOutputContext* context, NAString* string) {
  KaroPDFContextData* pdfContextData = karoGetPDFContextData(context);  
  double hakaScale = karoGetOutputContextHakaScale(context);

  size_t len = naGetStringByteSize(string);
  for(size_t i = 0; i < len; ++i) {
    NAUTF8Char curchar = naGetStringChar(string, i);

    NAUTF8Char characterString[2] = {curchar, '\0'};
    CFStringRef stringToDraw = CFStringCreateWithCString(
      kCFAllocatorDefault,
      characterString,
      kCFStringEncodingUTF8);

    CFAttributedStringRef attribString = CFAttributedStringCreate(kCFAllocatorDefault, stringToDraw, nil);
    CTLineRef line = CTLineCreateWithAttributedString(attribString);
    
    CFArrayRef glyphRuns = CTLineGetGlyphRuns(line);
    const CGGlyph * glyphs = CTRunGetGlyphsPtr(CFArrayGetValueAtIndex(glyphRuns, 0));
    CGPoint position = {-KARO_HAKA_SPACING_BASE * .5 * hakaScale, -KARO_HAKA_SPACING_BASE * .5 * hakaScale};
    CTFontDrawGlyphs(pdfContextData->ctFont, glyphs, &position, 1, pdfContextData->systemContext);

    CFRelease(line);
    CFRelease(attribString);
    CFRelease(stringToDraw);

  }
}

#endif // NA_OS == NA_OS_MAC_OS_X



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
