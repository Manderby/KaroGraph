
#ifndef KARO_TXT_CONTEXT_INCLUDED
#define KARO_TXT_CONTEXT_INCLUDED

#include "NAMath/NACoord.h"

#include "../../Application/KaroCommon.h"

KARO_PROTOTYPE(NABuffer);
KARO_PROTOTYPE(NAFile);
KARO_PROTOTYPE(NAString);
KARO_PROTOTYPE(KaroOutputContext);
KARO_PROTOTYPE(KaroPixelBuffer);



typedef struct KaroTXTContextData KaroTXTContextData;

void* karoAllocTXTContextData(void* systemContext);
void karoDeallocTXTContextData(void* contextData);

void karoActivateTXT(KaroOutputContext* context, NARect canvasRect);
void karoDeactivateTXT(KaroOutputContext* context);

void karoStartTXTPage(const KaroOutputContext* context, NARect projectionRect, float* backingColor);
void karoEndTXTPage(const KaroOutputContext* context);

void karoEmitTXTToFile(const KaroOutputContext* context, NAFile* file);
void karoEmitTXTToBuffer(const KaroOutputContext* context, NABuffer* buffer);
void karoEmitTXTToPixelBuffer(const KaroOutputContext* context, KaroPixelBuffer* buffer);

void karoStartTXTGroup(const KaroOutputContext* context, NAPos shift, double rotate, NASize scale);
void karoEndTXTGroup(const KaroOutputContext* context);

void karoActivateTXTStrokeColor(const KaroOutputContext* context);
void karoActivateTXTFillColor(const KaroOutputContext* context);
void karoActivateTXTLineWidth(const KaroOutputContext* context);

void karoDrawTXTLine(const KaroOutputContext* context, NAPos pos1, NAPos pos2);
void karoDrawTXTTriangle(const KaroOutputContext* context, NAPos pos1, NAPos pos2, NAPos pos3);
void karoDrawTXTRect(const KaroOutputContext* context, NABorder2D border);
void karoDrawTXTCircle(const KaroOutputContext* context, NAPos center, double radius, double startAng, double endAng);
void karoDrawTXTString(const KaroOutputContext* context, NAString* string);



#endif // KARO_TXT_CONTEXT_INCLUDED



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
