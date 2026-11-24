
#ifndef KARO_SVG_CONTEXT_INCLUDED
#define KARO_SVG_CONTEXT_INCLUDED

#include "NAMath/NACoord.h"

#include "../../Application/KaroCommon.h"

KARO_PROTOTYPE(NABuffer);
KARO_PROTOTYPE(NAFile);
KARO_PROTOTYPE(NAString);
KARO_PROTOTYPE(KaroOutputContext);
KARO_PROTOTYPE(KaroPixelBuffer);



typedef struct KaroSVGContextData KaroSVGContextData;

void* karoAllocSVGContextData(void* systemContext);
void karoDeallocSVGContextData(void* contextData);

void karoActivateSVG(KaroOutputContext* context, NARect canvasRect);
void karoDeactivateSVG(KaroOutputContext* context);

void karoStartSVGPage(const KaroOutputContext* context, NARect projectionRect, float* backingColor);
void karoEndSVGPage(const KaroOutputContext* context);

void karoEmitSVGToFile(const KaroOutputContext* context, NAFile* file);
void karoEmitSVGToBuffer(const KaroOutputContext* context, NABuffer* buffer);
void karoEmitSVGToPixelBuffer(const KaroOutputContext* context, KaroPixelBuffer* buffer);

void karoStartSVGGroup(const KaroOutputContext* context, NAPos shift, double rotate, NASize scale);
void karoEndSVGGroup(const KaroOutputContext* context);

void karoActivateSVGStrokeColor(const KaroOutputContext* context);
void karoActivateSVGFillColor(const KaroOutputContext* context);
void karoActivateSVGLineWidth(const KaroOutputContext* context);

void karoDrawSVGLine(const KaroOutputContext* context, NAPos pos1, NAPos pos2);
void karoDrawSVGTriangle(const KaroOutputContext* context, NAPos pos1, NAPos pos2, NAPos pos3);
void karoDrawSVGRect(const KaroOutputContext* context, NABorder2D border);
void karoDrawSVGCircle(const KaroOutputContext* context, NAPos center, double radius, double startAng, double endAng);
void karoDrawSVGString(const KaroOutputContext* context, NAString* string);



#endif // KARO_SVG_CONTEXT_INCLUDED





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
