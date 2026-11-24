
#ifndef KARO_PDF_CONTEXT_INCLUDED
#define KARO_PDF_CONTEXT_INCLUDED

#include "NAMath/NACoord.h"

#include "../../Application/KaroCommon.h"

KARO_PROTOTYPE(NABuffer);
KARO_PROTOTYPE(NAFile);
KARO_PROTOTYPE(NAString);
KARO_PROTOTYPE(KaroOutputContext);
KARO_PROTOTYPE(KaroPixelBuffer);



typedef struct KaroPDFContextData KaroPDFContextData;

void* karoAllocPDFContextData(void* systemContext);
void karoDeallocPDFContextData(void* contextData);

void karoActivatePDF(KaroOutputContext* context, NARect canvasRect);
void karoDeactivatePDF(KaroOutputContext* context);

void karoStartPDFPage(const KaroOutputContext* context, NARect projectionRect, float* backingColor);
void karoEndPDFPage(const KaroOutputContext* context);

void karoEmitPDFToFile(const KaroOutputContext* context, NAFile* file);
void karoEmitPDFToBuffer(const KaroOutputContext* context, NABuffer* buffer);
void karoEmitPDFToPixelBuffer(const KaroOutputContext* context, KaroPixelBuffer* buffer);

void karoStartPDFGroup(const KaroOutputContext* context, NAPos shift, double rotate, NASize scale);
void karoEndPDFGroup(const KaroOutputContext* context);

void karoActivatePDFStrokeColor(const KaroOutputContext* context);
void karoActivatePDFFillColor(const KaroOutputContext* context);
void karoActivatePDFLineWidth(const KaroOutputContext* context);

void karoDrawPDFLine(const KaroOutputContext* context, NAPos pos1, NAPos pos2);
void karoDrawPDFTriangle(const KaroOutputContext* context, NAPos pos1, NAPos pos2, NAPos pos3);
void karoDrawPDFRect(const KaroOutputContext* context, NABorder2D border);
void karoDrawPDFCircle(const KaroOutputContext* context, NAPos center, double radius, double startAng, double endAng);
void karoDrawPDFString(const KaroOutputContext* context, NAString* string);



#endif // KARO_PDF_CONTEXT_INCLUDED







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
