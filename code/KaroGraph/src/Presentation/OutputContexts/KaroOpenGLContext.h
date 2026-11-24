
#ifndef KARO_OPENGL_CONTEXT_INCLUDED
#define KARO_OPENGL_CONTEXT_INCLUDED

#include "NAMath/NACoord.h"

#include "../../Application/KaroCommon.h"

KARO_PROTOTYPE(NAImage);
KARO_PROTOTYPE(NABuffer);
KARO_PROTOTYPE(NAFile);
KARO_PROTOTYPE(NAString);
KARO_PROTOTYPE(KaroOutputContext);
KARO_PROTOTYPE(KaroPixelBuffer);



void* karoAllocOpenGLContextData(void* systemContext);  // expects a CGLContextObj or NA_NULL
void karoDeallocOpenGLContextData(void* contextData);

void karoActivateOpenGL(KaroOutputContext* context, NARect canvasRect);
void karoDeactivateOpenGL(KaroOutputContext* context);

void karoStartOpenGLPage(const KaroOutputContext* context, NARect projectionRect, float* backingColor);
void karoEndOpenGLPage(const KaroOutputContext* context);

void karoEmitOpenGLToFile(const KaroOutputContext* context, NAFile* file);
void karoEmitOpenGLToBuffer(const KaroOutputContext* context, NABuffer* buffer);
void karoEmitOpenGLToPixelBuffer(const KaroOutputContext* context, KaroPixelBuffer* buffer);

void karoStartOpenGLGroup(const KaroOutputContext* context, NAPos shift, double rotate, NASize scale);
void karoEndOpenGLGroup(const KaroOutputContext* context);

void karoActivateOpenGLStrokeColor(const KaroOutputContext* context);
void karoActivateOpenGLFillColor(const KaroOutputContext* context);
void karoActivateOpenGLLineWidth(const KaroOutputContext* context);

void karoDrawOpenGLDisc(const KaroOutputContext* context, NAPos pos, double radius, double startAng, double endAng);
void karoDrawOpenGLCircle(const KaroOutputContext* context, NAPos center, double radius, double startAng, double endAng);
void karoDrawOpenGLQuad(const KaroOutputContext* context, NABorder2D border);
void karoDrawOpenGLBox(const KaroOutputContext* context, NABorder2D border);
void karoDrawOpenGLRect(const KaroOutputContext* context, NABorder2D border);
void karoDrawOpenGLLine(const KaroOutputContext* context, NAPos pos1, NAPos pos2);
void karoDrawOpenGLHakaCubicBezier(const KaroOutputContext* context, const NAPos parameters[4]);
void karoDrawOpenGLTriangle(const KaroOutputContext* context, NAPos pos1, NAPos pos2, NAPos pos3);
void karoDrawOpenGLString(const KaroOutputContext* context, NAString* string);




#endif // KARO_OPENGL_CONTEXT_INCLUDED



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
