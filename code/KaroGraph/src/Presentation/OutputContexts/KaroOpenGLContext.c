
#include "KaroOpenGLContext.h"

#include "NAApp/NAApp.h"
#include "NAVisual/NA3DHelper.h"
#include "NAVisual/NAColor.h"
#include "NAVisual/NAImage.h"
#include "NAMath/NAVectorAlgebra.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroPreferences.h"
#include "../../Application/KaroMath.h"
#include "../KaroColorIds.h"
#include "../KaroUIMetrics.h"
#include "KaroOutputContext.h"



#if NA_OS == NA_OS_WINDOWS
  #include <GL/GL.h>
#else
  #undef GL_SILENCE_DEPRECATION
  #define GL_SILENCE_DEPRECATION
  #include <OpenGL/gl.h>
#endif



typedef struct KaroOpenGLContextData KaroOpenGLContextData;
struct KaroOpenGLContextData{
  void* systemContext;
  void* offscreenContext;
  NABool activated;
  NARect canvasRect;
  NASizes frame;
};



void* karoAllocOpenGLContextData(void* systemContext) {
  NA_UNUSED(systemContext);
  KaroOpenGLContextData* openGLContextData = naAlloc(KaroOpenGLContextData);
  openGLContextData->systemContext = systemContext;
  openGLContextData->offscreenContext = NA_NULL;
  openGLContextData->activated = NA_FALSE;
  return openGLContextData; 
}



void karoDeallocOpenGLContextData(void* contextData) {
  #if NA_DEBUG
    KaroOpenGLContextData* openGLContextData = (KaroOpenGLContextData*)contextData;
    if(openGLContextData->activated)
      karoError("context still activated");
    if(openGLContextData->offscreenContext)
      karoError("Offscreen context still existing");
  #endif
}



void karoActivateOpenGL(KaroOutputContext* context, NARect canvasRect) {
  KaroOpenGLContextData* openGLContextData = karoGetOpenGLContextData(context);

  openGLContextData->canvasRect = canvasRect;
  openGLContextData->canvasRect.size.width *= karoGetOutputContextScaleFactor(context);
  openGLContextData->canvasRect.size.height *= karoGetOutputContextScaleFactor(context);

  openGLContextData->frame = naMakeSizes(
    (size_t)openGLContextData->canvasRect.size.width,
    (size_t)openGLContextData->canvasRect.size.height);

  // Offscreen contexts have no system context.
  if(!openGLContextData->systemContext) {
    #if NA_DEBUG
      if(openGLContextData->offscreenContext)
        karoError("Offscreen context still existing");
    #endif

    openGLContextData->offscreenContext = naAllocateOpenGLOffscreenContext();
    naActivateOpenGLOffscreenContext(openGLContextData->offscreenContext, openGLContextData->frame);
  }
  
  openGLContextData->activated = NA_TRUE;

  karoActivateOpenGLStrokeColor(context);
  karoActivateOpenGLFillColor(context);
}



void karoDeactivateOpenGL(KaroOutputContext* context) {
  KaroOpenGLContextData* openGLContextData = karoGetOpenGLContextData(context);

  openGLContextData->activated = NA_FALSE;

  // Offscreen contexts have no system context.
  if(!openGLContextData->systemContext) {
    naDeactivateOpenGLOffscreenContext(openGLContextData->offscreenContext);  
    naDeallocateOpenGLOffscreenContext(openGLContextData->offscreenContext);
    openGLContextData->offscreenContext = NA_NULL;
  }
}



void karoStartOpenGLPage(const KaroOutputContext* context, NARect projectionRect, float* backingColor) {
  KaroOpenGLContextData* openGLContextData = karoGetOpenGLContextData(context);

  glViewport(
    (GLint)openGLContextData->canvasRect.pos.x,
    (GLint)openGLContextData->canvasRect.pos.y,
    (GLsizei)openGLContextData->frame.width,
    (GLsizei)openGLContextData->frame.height);

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  NAMat44d ortho;
  naFillMatrixOrtho(
    ortho,
    projectionRect.pos.x,
    naGetRectEndX(projectionRect),
    projectionRect.pos.y,
    naGetRectEndY(projectionRect),
    -1, 1);
  glMultMatrixd(ortho);

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  // Start with a group to correct for odd sizes.
  double transx = 0.f;
  double transy = 0.f;
  double zoom = karoGetOutputContextZoom(context);
  if(openGLContextData->frame.width % 2 == 1) {
    transx = .5 / zoom;
  }
  if(openGLContextData->frame.height % 2 == 1) {
    transy = .5 / zoom;
  }
  karoStartOpenGLGroup(context, naMakePos(transx, transy), 0., naMakeSize(1.f, 1.f));

  glEnable(GL_BLEND);
  glEnable(GL_POINT_SMOOTH);
  glEnable(GL_LINE_SMOOTH);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  glClearColor(backingColor[0], backingColor[1], backingColor[2], backingColor[3]);
  glClear(GL_COLOR_BUFFER_BIT);
}



void karoEndOpenGLPage(const KaroOutputContext* context) {  
  // End the group which corrects for odd sizes.
  karoEndOpenGLGroup(context);
}



void karoEmitOpenGLToFile(const KaroOutputContext* context, NAFile* file) {
  NA_UNUSED(context);
  NA_UNUSED(file);
  #ifndef NDEBUG
    karoError("This function is not possible with OpenGL");
  #endif
}



void karoEmitOpenGLToBuffer(const KaroOutputContext* context, NABuffer* buffer) {
  NA_UNUSED(context);
  NA_UNUSED(buffer);
  #ifndef NDEBUG
    karoError("This function is not possible with OpenGL");
  #endif
}



void karoEmitOpenGLToPixelBuffer(const KaroOutputContext* context, KaroPixelBuffer* buffer) {
  KaroOpenGLContextData* openGLContextData = karoGetOpenGLContextData(context);

  buffer->frame = openGLContextData->frame;
  buffer->bytesPerPixel = 4 * sizeof(uint8);
  buffer->buf = naMalloc(naGetSizesIndexCount(buffer->frame) * buffer->bytesPerPixel);

  size_t imageByteCount = buffer->bytesPerPixel * openGLContextData->frame.width * openGLContextData->frame.height;

  glReadPixels(
    0, 0,
    (GLsizei)openGLContextData->frame.width,
    (GLsizei)openGLContextData->frame.height,
    GL_RGBA, GL_UNSIGNED_BYTE, buffer->buf);
    
  // Strangely, it looks as OpenGL treats the alpha channel radiometric.
  // Therefore, we introduce a correction to perceptual here. todo
  NAByte* alphaPtr = &buffer->buf[3];
  for(size_t i = 0; i < imageByteCount; i += buffer->bytesPerPixel) {
    *alphaPtr = (NAByte)(naPowf(((float)*alphaPtr / 255.f), 1.f / 2.2f) * 255.f);
    alphaPtr += 4;
  }
}



void karoStartOpenGLGroup(const KaroOutputContext* context, NAPos shift, double rotate, NASize scale) {
  NA_UNUSED(context);
  glPushMatrix();
  glTranslated(shift.x, shift.y, 0);
  glRotated(naRadToDeg(rotate), 0., 0., 1.);
  glScaled(scale.width, scale.height, 1);
}



void karoEndOpenGLGroup(const KaroOutputContext* context) {
  NA_UNUSED(context);
  glPopMatrix();
}




void karoActivateOpenGLStrokeColor(const KaroOutputContext* context) {
  KaroOpenGLContextData* openGLContextData = karoGetOpenGLContextData(context);
  if(openGLContextData->activated) {
    NAColor naColor;
    naFillColorWithSRGBv(&naColor, karoGetOutputContextStrokeColor(context));
    uint8 color[4];
    naFillSRGBu8WithColor(color, &naColor, NA_COLOR_BUFFER_RGBA, 1);
    glColor4ubv(color);
  }
}



void karoActivateOpenGLFillColor(const KaroOutputContext* context) {
  KaroOpenGLContextData* openGLContextData = karoGetOpenGLContextData(context);
  if(openGLContextData->activated) {
    NAColor naColor;
    naFillColorWithSRGBv(&naColor, karoGetOutputContextFillColor(context));
    uint8 color[4];
    naFillSRGBu8WithColor(color, &naColor, NA_COLOR_BUFFER_RGBA, 1);
    glColor4ubv(color);
  }
}



void karoActivateOpenGLLineWidth(const KaroOutputContext* context) {
  // No need to activate.
  NA_UNUSED(context);
}



KARO_HIDEF void karoDrawOpenGLRawTriangle(NAPos pos1, NAPos pos2, NAPos pos3) {
  glVertex2d(pos1.x, pos1.y);
  glVertex2d(pos2.x, pos2.y);
  glVertex2d(pos3.x, pos3.y);
}



KARO_HIDEF void karoDrawOpenGLRawQuad(NAPos pos1, NAPos pos2, NAPos pos3, NAPos pos4) {
  karoDrawOpenGLRawTriangle(pos1, pos2, pos3);
  karoDrawOpenGLRawTriangle(pos3, pos4, pos1);
}



void karoDrawOpenGLDisc(const KaroOutputContext* context, NAPos pos, double radius, double startAng, double endAng) {
  NA_UNUSED(context);
//  double zoom = karoGetOutputContextZoom(context);

  if((startAng > endAng) || ((endAng - startAng) > NA_PI2) || (startAng == endAng)) {startAng = 0; endAng = NA_PI2;}
  int64 firstIndex = (int64)naCeil((startAng / NA_PI2) * KARO_CIRCLE_SUBDIVISIONS);
  int64 lastIndex = (int64)naFloor((endAng / NA_PI2) * KARO_CIRCLE_SUBDIVISIONS);
  NAPos pos1;
  NAPos pos2;

  if(0) {
    // this code has shown lots of artifacts, so even though it is more
    // performant, it is commented out at this moment.
//  if(2 * radius * zoom < 5) {
//    glPointSize((GLfloat)(radius * zoom * 2.));
//    glBegin(GL_POINTS);
//      glVertex2d(pos.x, pos.y);
//    glEnd();
  }else{
    glBegin(GL_TRIANGLE_FAN);
      // Draw the center
      glVertex2d(pos.x, pos.y);

      // The disc has a beginning, a potential middle and an end.

      // Draw the beginning
      pos1 = naMakePos(pos.x + radius * naCos(startAng), pos.y + radius * naSin(startAng));
      glVertex2d(pos1.x, pos1.y);

      //Draw the middle
      while(firstIndex < lastIndex) {
        firstIndex++;
        pos2 = naMakePos(pos.x + radius * karoCos(firstIndex), pos.y + radius * karoSin(firstIndex));
        glVertex2d(pos2.x, pos2.y);
      }

      // Draw the end
      pos2 = naMakePos(pos.x + radius * naCos(endAng), pos.y + radius * naSin(endAng));
      glVertex2d(pos2.x, pos2.y);

    glEnd();
  }
}



void karoDrawOpenGLArc(const KaroOutputContext* context, NAPos pos, double radius, double startAng, double endAng) {
  if((startAng > endAng) || ((endAng - startAng) > NA_PI2) || (startAng == endAng)) {startAng = 0; endAng = NA_PI2;}
  int64 firstIndex = (int64)naCeil((startAng / NA_PI2) * KARO_CIRCLE_SUBDIVISIONS);
  int64 lastIndex = (int64)naFloor((endAng / NA_PI2) * KARO_CIRCLE_SUBDIVISIONS);
  double lineWidth = karoGetOutputContextLineWidth(context);

  if(startAng != 0 || endAng != NA_PI2) {
    karoDrawOpenGLDisc( context, naMakePos(pos.x + radius * naCos(startAng), pos.y + radius * naSin(startAng)),
                        lineWidth * .5, startAng - NA_PI, startAng);
    karoDrawOpenGLDisc( context, naMakePos(pos.x + radius * naCos(endAng), pos.y + radius * naSin(endAng)),
                        lineWidth * .5, endAng, endAng + NA_PI);
  }

  NAPos pos1i;
  NAPos pos1o;
  NAPos pos2i;
  NAPos pos2o;

  glBegin(GL_TRIANGLES);
    // Draw the beginning
    pos1i = naMakePos(pos.x + (radius - lineWidth * .5) * naCos(startAng), pos.y + (radius - lineWidth * .5) * naSin(startAng));
    pos1o = naMakePos(pos.x + (radius + lineWidth * .5) * naCos(startAng), pos.y + (radius + lineWidth * .5) * naSin(startAng));

    //Draw the middle
    while(firstIndex < lastIndex) {
      firstIndex++;
      pos2i = naMakePos(pos.x + (radius - lineWidth * .5) * karoCos(firstIndex), pos.y + (radius - lineWidth * .5) * karoSin(firstIndex));
      pos2o = naMakePos(pos.x + (radius + lineWidth * .5) * karoCos(firstIndex), pos.y + (radius + lineWidth * .5) * karoSin(firstIndex));
      karoDrawOpenGLRawQuad(pos1i, pos1o, pos2o, pos2i);
      pos1i = pos2i;
      pos1o = pos2o;
    }

    // Draw the end
    pos2i = naMakePos(pos.x + (radius - lineWidth * .5) * naCos(endAng), pos.y + (radius - lineWidth * .5) * naSin(endAng));
    pos2o = naMakePos(pos.x + (radius + lineWidth * .5) * naCos(endAng), pos.y + (radius + lineWidth * .5) * naSin(endAng));
    karoDrawOpenGLRawQuad(pos1i, pos1o, pos2o, pos2i);
  glEnd();

}



void karoDrawOpenGLCircle(const KaroOutputContext* context, NAPos center, double radius, double startAng, double endAng) {
  if(karoGetOutputContextFill(context)) {
    karoActivateOpenGLFillColor(context);
    karoDrawOpenGLDisc(context, center, radius, startAng, endAng);
  }

  if(karoGetOutputContextStroke(context)) {
    karoActivateOpenGLStrokeColor(context);
    karoDrawOpenGLArc(context, center, radius, startAng, endAng);
  }
}



void karoDrawOpenGLQuad(const KaroOutputContext* context, NABorder2D border) {
  NA_UNUSED(context);
  glBegin(GL_TRIANGLES);
    glVertex2d(border.begin1,  border.end2);
    glVertex2d(border.end1, border.end2);
    glVertex2d(border.end1, border.begin2);

    glVertex2d(border.end1, border.begin2);
    glVertex2d(border.begin1,  border.begin2);
    glVertex2d(border.begin1,  border.end2);
  glEnd();
}



void karoDrawOpenGLBox(const KaroOutputContext* context, NABorder2D border) {  

  #ifndef NDEBUG
    if((border.begin1 > border.end1) || (border.begin2 > border.end2))
      karoError("Border values are not useful");
  #endif

  double lineWidth = karoGetOutputContextLineWidth(context);
//  double zoom = karoGetOutputContextZoom(context);

  if(0) {
    // this code has shown lots of artifacts, so even though it is more
    // performant, it is commented out at this moment.
//  if(lineWidth * zoom < 5) {
//    glLineWidth((GLfloat)(lineWidth * zoom));
//    glPointSize((GLfloat)(lineWidth * zoom));
//    glBegin(GL_LINE_LOOP);
//      glVertex2d(border.begin1,  border.begin2);
//      glVertex2d(border.end1, border.begin2);
//      glVertex2d(border.end1, border.end2);
//      glVertex2d(border.begin1,  border.end2);
//    glEnd();
//    if(lineWidth * zoom > 2) {
//      glBegin(GL_POINTS);
//        glVertex2d(border.begin1,  border.begin2);
//        glVertex2d(border.end1, border.begin2);
//        glVertex2d(border.end1, border.end2);
//        glVertex2d(border.begin1,  border.end2);
//      glEnd();
//    }
  }else{

    karoDrawOpenGLDisc(context, naMakePos(border.begin1,  border.begin2), lineWidth * .5, NA_PI, 3. * NA_PI_HALF);
    karoDrawOpenGLDisc(context, naMakePos(border.end1, border.begin2), lineWidth * .5, -NA_PI_HALF, 0);
    karoDrawOpenGLDisc(context, naMakePos(border.end1, border.end2), lineWidth * .5, 0, NA_PI_HALF);
    karoDrawOpenGLDisc(context, naMakePos(border.begin1,  border.end2), lineWidth * .5, NA_PI_HALF, NA_PI);

    glBegin(GL_TRIANGLES);
      karoDrawOpenGLRawQuad(  naMakePos(border.begin1,  border.begin2 + lineWidth * .5),
                              naMakePos(border.end1, border.begin2 + lineWidth * .5),
                              naMakePos(border.end1, border.begin2 - lineWidth * .5),
                              naMakePos(border.begin1,  border.begin2 - lineWidth * .5));
      karoDrawOpenGLRawQuad(  naMakePos(border.end1 - lineWidth * .5, border.begin2),
                              naMakePos(border.end1 + lineWidth * .5, border.begin2),
                              naMakePos(border.end1 + lineWidth * .5, border.end2),
                              naMakePos(border.end1 - lineWidth * .5, border.end2));
      karoDrawOpenGLRawQuad(  naMakePos(border.begin1,  border.end2 + lineWidth * .5),
                              naMakePos(border.end1, border.end2 + lineWidth * .5),
                              naMakePos(border.end1, border.end2 - lineWidth * .5),
                              naMakePos(border.begin1,  border.end2 - lineWidth * .5));
      karoDrawOpenGLRawQuad(  naMakePos(border.begin1 - lineWidth * .5, border.begin2),
                              naMakePos(border.begin1 + lineWidth * .5, border.begin2),
                              naMakePos(border.begin1 + lineWidth * .5, border.end2),
                              naMakePos(border.begin1 - lineWidth * .5, border.end2));
    glEnd();
  }
}



void karoDrawOpenGLTriangle(const KaroOutputContext* context, NAPos pos1, NAPos pos2, NAPos pos3) {
  if(karoGetOutputContextFill(context)) {
    karoActivateOpenGLFillColor(context);
    glBegin(GL_TRIANGLES);
      karoDrawOpenGLRawTriangle(  naMakePos(pos1.x, pos1.y),
                                  naMakePos(pos2.x, pos2.y),
                                  naMakePos(pos3.x, pos3.y));
    glEnd();
  }

  if(karoGetOutputContextStroke(context)) {
    karoActivateOpenGLStrokeColor(context);
    karoDrawOpenGLLine(context, pos1, pos2);
    karoDrawOpenGLLine(context, pos2, pos3);
    karoDrawOpenGLLine(context, pos3, pos1);
  }
}



void karoDrawOpenGLRect(const KaroOutputContext* context, NABorder2D border) {
  if(karoGetOutputContextFill(context)) {
    karoActivateOpenGLFillColor(context);
    karoDrawOpenGLQuad(context, border);
  }

  if(karoGetOutputContextStroke(context)) {
    karoActivateOpenGLStrokeColor(context);
    karoDrawOpenGLBox(context, border);
  }
}



void karoDrawOpenGLLine(const KaroOutputContext* context, NAPos pos1, NAPos pos2) {

  if(karoGetOutputContextStroke(context)) {
//    double zoom = karoGetOutputContextZoom(context);
    double lineWidth = karoGetOutputContextLineWidth(context);

    if(0) {
    // this code has shown lots of artifacts, so even though it is more
    // performant, it is commented out at this moment.
    //if(lineWidth * zoom < 5) {
//      glLineWidth((GLfloat)(lineWidth * zoom));
//      glPointSize((GLfloat)(lineWidth * zoom));
//      glBegin(GL_LINES);
//        glVertex2d(pos1.x, pos1.y);
//        glVertex2d(pos2.x, pos2.y);
//      glEnd();
//      if(lineWidth * zoom > 1) {
//        glBegin(GL_POINTS);
//          glVertex2d(pos1.x, pos1.y);
//          glVertex2d(pos2.x, pos2.y);
//        glEnd();
//      }
    }else{
      double lineang = naAtan2(pos2.y - pos1.y, pos2.x - pos1.x);

      karoDrawOpenGLDisc(context, pos1, lineWidth * .5, lineang + NA_PI_HALF, lineang + 3. * NA_PI_HALF);
      karoDrawOpenGLDisc(context, pos2, lineWidth * .5, lineang - NA_PI_HALF, lineang + NA_PI_HALF);

      double linespanx = naCos(lineang + NA_PI_HALF) * lineWidth * .5;
      double linespany = naSin(lineang + NA_PI_HALF) * lineWidth * .5;
      glBegin(GL_TRIANGLES);
        karoDrawOpenGLRawQuad(  naMakePos(pos1.x + linespanx, pos1.y + linespany),
                                naMakePos(pos1.x - linespanx, pos1.y - linespany),
                                naMakePos(pos2.x - linespanx, pos2.y - linespany),
                                naMakePos(pos2.x + linespanx, pos2.y + linespany));
      glEnd();
    }
  }
}


#define KARO_OPENGL_SEGMENTS_PER_LINE 100

void karoDrawOpenGLHakaCubicBezier(const KaroOutputContext* context, const NAPos parameters[4]) {
  if(karoGetOutputContextStroke(context)) {
    double zoom = karoGetOutputContextZoom(context);
    double lineWidth = karoGetOutputContextLineWidth(context);
    NASize hakaSize = karoGetOutputContextHakaSize(context);

//     ( 1 1 1 1 )     ( p2 )           ( -2  2  1  1 )
// A = ( 0 0 0 1 ) b = ( p1 )    A^-1 = (  3 -3 -1 -2 )
//     ( 3 2 1 0 )     ( q2-p2 )        (  0  0  0  1 )
//     ( 0 0 1 0 )     ( q1-p1 )        (  0  1  0  0 )

//    NAPos p[4];
//    double xa = -3 * p2.x + p1.x + q2.x + q1.x;
//    double xb = 4 * p2.x - p1.x - q2.x -2 * q1.x;
//    double xc = q1.x - p1.x;
//    double xd = p1.x;
//    double ya = -3 * p2.y + p1.y + q2.y + q1.y;
//    double yb = 4 * p2.y - p1.y - q2.y -2 * q1.y;
//    double yc = q1.y - p1.y;
//    double yd = p1.y;

    glLineWidth((GLfloat)(lineWidth * zoom));
    glPointSize((GLfloat)(lineWidth * zoom));
    glBegin(GL_LINES);
      for(size_t i = 0; i < KARO_OPENGL_SEGMENTS_PER_LINE; ++i) {
        double t = (i / (double)KARO_OPENGL_SEGMENTS_PER_LINE);
        glVertex2d(
        hakaSize.width * (((parameters[0].x * t + parameters[1].x) * t + parameters[2].x) * t + parameters[3].x),
        hakaSize.height * (((parameters[0].y * t + parameters[1].y) * t + parameters[2].y) * t + parameters[3].y));
      }
    glEnd();
  }
}



void karoDrawOpenGLString(const KaroOutputContext* context, NAString* string) {
  NA_UNUSED(context);
  NA_UNUSED(string);
  // OpenGL can not draw text currentry.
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
