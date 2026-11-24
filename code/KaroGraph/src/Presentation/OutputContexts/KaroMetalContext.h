
#ifndef KARO_METAL_CONTEXT_INCLUDED
#define KARO_METAL_CONTEXT_INCLUDED

#include "NAMath/NACoord.h"

#include "../../Application/KaroCommon.h"

KARO_PROTOTYPE(NABuffer);
KARO_PROTOTYPE(NAFile);
KARO_PROTOTYPE(NAString);
KARO_PROTOTYPE(KaroOutputContext);



typedef struct KaroMetalContextData KaroMetalContextData;



void* karoAllocMetalContextData(void* systemContext);  // expects a CAMetalLayer* or NA_NULL
void karoDeallocMetalContextData(void* contextData);

void karoActivateMetal(KaroOutputContext* context, NARect canvasRect);
void karoDeactivateMetal(KaroOutputContext* context);

void karoStartMetalPage(const KaroOutputContext* context, NARect projectionRect, float* backingColor);
void karoEndMetalPage(const KaroOutputContext* context);

void karoEmitMetalToFile(const KaroOutputContext* context, NAFile* file);
void karoEmitMetalToBuffer(const KaroOutputContext* context, NABuffer* buffer);
void karoEmitMetalToPixelBuffer(const KaroOutputContext* context, KaroPixelBuffer* buffer);

void karoStartMetalGroup(const KaroOutputContext* context, NAPos shift, double rotate, NASize scale);
void karoEndMetalGroup(const KaroOutputContext* context);

void karoActivateMetalStrokeColor(const KaroOutputContext* context);
void karoActivateMetalFillColor(const KaroOutputContext* context);
void karoActivateMetalLineWidth(const KaroOutputContext* context);

void karoDrawMetalLine(const KaroOutputContext* context, NAPos pos1, NAPos pos2);
void karoDrawMetalTriangle(const KaroOutputContext* context, NAPos pos1, NAPos pos2, NAPos pos3);
void karoDrawMetalRect(const KaroOutputContext* context, NABorder2D border);
void karoDrawMetalCircle(const KaroOutputContext* context, NAPos center, double radius, double startAng, double endAng);
void karoDrawMetalHakaCubicBezier(const KaroOutputContext* context, const NAPos parameters[4]);
void karoDrawMetalString(const KaroOutputContext* context, NAString* string);



#endif // KARO_METAL_CONTEXT_INCLUDED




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
