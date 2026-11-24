
#ifndef KARO_DRAW_CONTEXT_INCLUDED
#define KARO_DRAW_CONTEXT_INCLUDED

#include "NAMath/NACoord.h"

#include "../../Application/KaroCommon.h"
#include "../KaroColorIds.h"

KARO_PROTOTYPE(NAArray);
KARO_PROTOTYPE(NABuffer);
KARO_PROTOTYPE(NAFile);
KARO_PROTOTYPE(NAString);
KARO_PROTOTYPE(KaroCanvas);
KARO_PROTOTYPE(KaroDocument);
KARO_PROTOTYPE(KaroExporter);

KARO_PROTOTYPE(KaroEPSContextData);
KARO_PROTOTYPE(KaroOpenGLContextData);
KARO_PROTOTYPE(KaroMetalContextData);
KARO_PROTOTYPE(KaroPDFContextData);
KARO_PROTOTYPE(KaroSVGContextData);
KARO_PROTOTYPE(KaroTXTContextData);



typedef struct KaroPixelBuffer KaroPixelBuffer;
struct KaroPixelBuffer {
  uint8* buf;
  NASizes frame;
  size_t bytesPerPixel;
};



typedef struct KaroOutputContext KaroOutputContext;

typedef enum{
  KARO_DRAW_TARGET_OPENGL,
  KARO_DRAW_TARGET_METAL,
  KARO_DRAW_TARGET_PDF,
  KARO_DRAW_TARGET_EPS,
  KARO_DRAW_TARGET_SVG,
  KARO_DRAW_TARGET_TXT,
} KaroDrawTarget;

KaroOutputContext* karoAllocOutputContext(
  KaroDrawTarget      target,
  void*               systemContext,
  NABool              cmyk);
void karoDeallocOutputContext(KaroOutputContext* context);

void karoEmitOutputContextToFile(const KaroOutputContext* context, NAFile* file);
void karoEmitOutputContextToBuffer(const KaroOutputContext* context, NABuffer* buffer);
void karoEmitOutputContextToPixelBuffer(const KaroOutputContext* context, KaroPixelBuffer* buffer);

KaroDrawTarget karoGetOutputContextDrawTarget(const KaroOutputContext* context);

void karoSetOutputContextColorAlpha        (KaroOutputContext* context, float alpha);
void karoSetOutputContextForegroundColorId (KaroOutputContext* context, KaroColorId color);
void karoSetOutputContextMaskColorId       (KaroOutputContext* context, KaroColorId color);
void karoSetOutputContextStrokeColorId     (KaroOutputContext* context, KaroColorId color);
void karoSetOutputContextFillColorId       (KaroOutputContext* context, KaroColorId color);

const float karoGetOutputContextAlpha(const KaroOutputContext* context);
const float* karoGetOutputContextStrokeColor(const KaroOutputContext* context);
const float* karoGetOutputContextFillColor  (const KaroOutputContext* context);
KaroColorId karoGetOutputContextStrokeColorId(const KaroOutputContext* context);
KaroColorId karoGetOutputContextFillColorId  (const KaroOutputContext* context);

KaroColorId karoGetOutputContextComputedForegroundColor(KaroOutputContext* context, KaroColorId color);

KaroOpenGLContextData* karoGetOpenGLContextData(const KaroOutputContext* context);
KaroMetalContextData* karoGetMetalContextData(const KaroOutputContext* context);
KaroPDFContextData* karoGetPDFContextData(const KaroOutputContext* context);
KaroEPSContextData* karoGetEPSContextData(const KaroOutputContext* context);
KaroSVGContextData* karoGetSVGContextData(const KaroOutputContext* context);
KaroTXTContextData* karoGetTXTContextData(const KaroOutputContext* context);

NABool karoGetOutputContextStroke(const KaroOutputContext* context);
NABool karoGetOutputContextFill(const KaroOutputContext* context);
NABool karoGetOutputContextClip(const KaroOutputContext* context);
NABool karoAreOutputContextColorsCMYK(const KaroOutputContext* context);

NABool karoGetOutputContextAA1(const KaroOutputContext* context);
NABool karoHasOutputContextAA2(const KaroOutputContext* context);
NABool karoHasOutputContextAA3(const KaroOutputContext* context);
NABool karoHasOutputContextAA4(const KaroOutputContext* context);
void karoSetOutputContextAA1(KaroOutputContext* context, NABool aa);
void karoSetOutputContextAA2(KaroOutputContext* context, NABool aa);
void karoSetOutputContextAA3(KaroOutputContext* context, NABool aa);
void karoSetOutputContextAA4(KaroOutputContext* context, NABool aa);


KaroMonospaceFont karoGetOutputContextFont(const KaroOutputContext* context);

double karoGetOutputContextSilhouette(const KaroOutputContext* context);
void karoSetOutputContextSilhouette(KaroOutputContext* context, double silhouette);

NABool karoGetOutputContextInvertBlack(const KaroOutputContext* context);
void karoSetOutputContextInvertBlack(KaroOutputContext* context, NABool invertBlack);

double karoGetOutputContextLineWidth(const KaroOutputContext* context);
void karoSetOutputContextLineWidth(KaroOutputContext* context, double lineWidth);

void karoActivateStrokeColor(KaroOutputContext* context);
void karoActivateFillColor(KaroOutputContext* context);


// Copies the values of clipRect, if not NA_NULL
void karoSetOutputContextEnvironmentSettings(KaroOutputContext* context, const KaroCanvas* canvas, const KaroExporter* exporter);
void karoSetOutputContextClipRect(KaroOutputContext* context, const NARect* clipRect);

NASize karoGetOutputContextHakaSize(const KaroOutputContext* context);
double karoGetOutputContextHakaScale(const KaroOutputContext* context);
int64 karoGetOutputContextLineHeight(const KaroOutputContext* context);

double karoGetOutputContextZoom(const KaroOutputContext* context);
void karoSetOutputContextZoom(KaroOutputContext* context, double zoom);

double karoGetOutputContextScaleFactor(const KaroOutputContext* context);
void karoSetOutputContextScaleFactor(KaroOutputContext* context, double scaleFactor);

KaroCommentType karoGetOutputContextComments(const KaroOutputContext* context);
void karoSetOutputContextComments(KaroOutputContext* context, KaroCommentType commentType);

NAArray* naInitArrayWithBresenhamLine(NAArray* array, NAPosi64 pos1, NAPosi64 pos2);

// Alters points i1 and i2 such that it is contained in clipRect. Returns
// NA_FALSE if the resulting line is completely outside of clipRect.
// The two clipLength parameters can be used to get the length of the line
// being clipped on the i1 side and the i2 side respecively. They can be null.
NABool karoClipLine(NAPos* i1, NAPos* i2, const NARect* clipRect, double* clipLength1, double* clipLength2);

NABool karoGetOutputContextCompressHeight(const KaroOutputContext* context);
void karoSetOutputContextCompressHeight(KaroOutputContext* context, NABool compressHeight);

void karoActivateOutputContext(KaroOutputContext* context, NARect canvasRect);
void karoDeactivateOutputContext(KaroOutputContext* context);

void karoStartOutputContextPage(KaroOutputContext* context, NARect projectionRect, float* backingColor);
void karoEndOutputContextPage(const KaroOutputContext* context);

void karoStartOutputContextGroup(const KaroOutputContext* context, NAPos shift, double rotate, NASize scale);
void karoEndOutputContextGroup(const KaroOutputContext* context);

void karoDrawCircle (const KaroOutputContext* context, NAPos center, double radius, double startAng, double endAng);
void karoDrawHakaCircle(const KaroOutputContext* context, NAPos center, double radius, double startAng, double endAng);
void karoDrawRect   (const KaroOutputContext* context, NABorder2D border);
void karoDrawHakaRect(const KaroOutputContext* context, NABorder2D border);
void karoDrawLine         (const KaroOutputContext* context, NAPos pos1, NAPos pos2);
void karoDrawHakaLine(const KaroOutputContext* context, NAPos pos1, NAPos pos2);
void karoDrawHakaCubicBezier(const KaroOutputContext* context, const NAPos parameters[4]);
void karoDrawTriangle(const KaroOutputContext* context, NAPos pos1, NAPos pos2, NAPos pos3);
void karoDrawHakaTriangle(const KaroOutputContext* context, NAPos pos1, NAPos pos2, NAPos pos3);
void karoDrawString       (const KaroOutputContext* context, NAString* string);

// Getting precise clipping rectangles with a given margin (can be negative).
// The clipRect returns the precise rectangle on where the zone with the given
// viewSize of the window, center, size and zoom shall be clipped.
// The viewRect returns a haka rectangle containing all hakas partially or
// fully being visible with the given parameters.
KARO_API NARect getViewRect(NASize viewSize, NAPos center, double zoom, int64 margin);



#endif // KARO_DRAW_CONTEXT_INCLUDED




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
