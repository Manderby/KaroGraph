
#ifndef KARO_EPS_CONTEXT_INCLUDED
#define KARO_EPS_CONTEXT_INCLUDED

#include "NAMath/NACoord.h"

#include "../../Application/KaroCommon.h"

KARO_PROTOTYPE(NABuffer);
KARO_PROTOTYPE(NAFile);
KARO_PROTOTYPE(NAString);
KARO_PROTOTYPE(KaroOutputContext);
KARO_PROTOTYPE(KaroPixelBuffer);



typedef struct KaroEPSContextData KaroEPSContextData;

void* karoAllocEPSContextData(void* systemContext);
void karoDeallocEPSContextData(void* contextData);

void karoActivateEPS(KaroOutputContext* context, NARect canvasRect);
void karoDeactivateEPS(KaroOutputContext* context);

void karoStartEPSPage(const KaroOutputContext* context, NARect projectionRect, float* backingColor);
void karoEndEPSPage(const KaroOutputContext* context);

void karoEmitEPSToFile(const KaroOutputContext* context, NAFile* file);
void karoEmitEPSToBuffer(const KaroOutputContext* context, NABuffer* buffer);
void karoEmitEPSToPixelBuffer(const KaroOutputContext* context, KaroPixelBuffer* buffer);

void karoStartEPSGroup(const KaroOutputContext* context, NAPos shift, double rotate, NASize scale);
void karoEndEPSGroup(const KaroOutputContext* context);

void karoActivateEPSStrokeColor(const KaroOutputContext* context);
void karoActivateEPSFillColor(const KaroOutputContext* context);
void karoActivateEPSLineWidth(const KaroOutputContext* context);

void karoDrawEPSLine(const KaroOutputContext* context, NAPos pos1, NAPos pos2);
void karoDrawEPSTriangle(const KaroOutputContext* context, NAPos pos1, NAPos pos2, NAPos pos3);
void karoDrawEPSRect(const KaroOutputContext* context, NABorder2D border);
void karoDrawEPSCircle(const KaroOutputContext* context, NAPos center, double radius, double startAng, double endAng);
void karoDrawEPSString(const KaroOutputContext* context, NAString* string);



#endif // KARO_EPS_CONTEXT_INCLUDED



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
