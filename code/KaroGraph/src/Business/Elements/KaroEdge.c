
#include "KaroEdge.h"

#include "NAStruct/NAStack.h"
#include "NAStruct/NATree.h"
#include "NAMath/NAVectorAlgebra.h"

#include "../../Application/KaroApplication.h"
#include "../../Presentation/OutputContexts/KaroOutputContext.h"
#include "../Chunk/KaroChunk.h"
#include "../KaroLayer.h"
#include "../KaroCanvas.h"
#include "KaroElement.h"
#include "KaroJoin.h"


struct KaroEdge{
  KaroElement elem;
  KaroJoin* p1;
  KaroJoin* p2;
  KaroColorId color;
  KaroLineThickness thickness;
  KaroArrowHead arrowHead1;
  KaroArrowHead arrowHead2;
  uint32 flags;
};

void karo_DestructEdge(KaroEdge* edge);
NA_RUNTIME_TYPE(KaroEdge, karo_DestructEdge, NA_TRUE);



KARO_DEF KaroEdge* karoCreateEdge(KaroJoin* join1, KaroJoin* join2, KaroColorId color, KaroLineThickness thickness, KaroArrowHead arrowHead1, KaroArrowHead arrowHead2, uint32 flags) {
  KaroEdge* edge = naCreate(KaroEdge);
  karoInitElement(&edge->elem, KARO_ELEMENT_EDGE);
  
  edge->p1 = naRetain(join1);
  edge->p2 = naRetain(join2);

  edge->color = color;
  edge->thickness = thickness;
  edge->arrowHead1 = arrowHead1;
  edge->arrowHead2 = arrowHead2;
  edge->flags = flags;
    
  return edge;
}



KARO_HDEF void karo_DestructEdge(KaroEdge* edge) {
  naRelease(edge->p1);
  naRelease(edge->p2);
}



KARO_DEF void karoFillEdgeChunkStack(KaroEdge* edge, NAStack* chunkStack, int16 leafExponent) {
  const KaroJoin* join1;
  const KaroJoin* join2;
  karoGetEdgeMainJoinsConst(edge, &join1, &join2);
  NAPos origin = karoGetJoinAnchorPos(join1);
  NAPos pos2 = karoGetJoinAnchorPos(join2);

  NASize size = naMakeSizeE(pos2.x - origin.x, pos2.y - origin.y);
  int64 xDir = (size.width < 0) ? -1 : 1;
  if(size.width == 0) {xDir = 0;}
  int64 yDir = (size.height < 0) ? -1 : 1;
  if(size.height == 0) {yDir = 0;}
  
  // Find all chunks, this edge is overlapping with.
  NARect chunkRect;
  NAPos coord = karoGetJoinAnchorPos(join1);

  double leafwidth = naMakeDoubleWithExponent((int32)leafExponent);
  NASize leafsize = naMakeSize(leafwidth, leafwidth);
  NARect leafalign = naMakeRect(naMakePos(0, 0), leafsize);
  chunkRect = naMakeRect(naMakePosWithAlignment(naMakePos(naRound(coord.x), naRound(coord.y)), leafalign), leafsize);

  while(1) {
    *(NAPosi64*)naPushStack(chunkStack) = karoMakePosi64WithPos(chunkRect.pos);
    
    double xt = 999;
    if(xDir == -1) {xt = (chunkRect.pos.x - origin.x) / size.width;}
    else if(xDir ==  1) {xt = (naGetRectEndX(chunkRect) - origin.x) / size.width;}
    double yt = 999;
    if(yDir == -1) {yt = (chunkRect.pos.y - origin.y) / size.height;}
    else if(yDir ==  1) {yt = (naGetRectEndY(chunkRect) - origin.y) / size.height;}
    
    if(xt < yt) {
      if(xt > 1) {break;}
      chunkRect.pos.x += xDir * chunkRect.size.width;
    }else{
      if(yt > 1) {break;}
      chunkRect.pos.y += yDir * chunkRect.size.height;
    }
    
  }
}



KARO_DEF NAPos karoGetEdgeAnchorPos(const KaroEdge* edge) {
  return karoGetJoinAnchorPos(edge->p1);
}



KARO_DEF double karoGetEdgeDistance(KaroEdge* edge, NAPos coord) {
  double dist = 999.;
  NAPos pos1 = karoGetJoinAnchorPos(edge->p1);
  NAPos pos2 = karoGetJoinAnchorPos(edge->p2);
  
  NAVec2d vec = {pos2.x - pos1.x, pos2.y - pos1.y};
  double vecdot = naDotV2dS(vec);
  if(vecdot != 0.) {
    double t = -(vec[0] * (pos1.x - coord.x) + vec[1] * (pos1.y - coord.y)) / vecdot;
    if(t < 0.) {t = 0.;}
    if(t > 1.) {t = 1.;}
    NAPos desiredpos = naMakePos(pos1.x + t * vec[0], pos1.y + t * vec[1]);

    dist = karoDistancePosPos(coord, desiredpos);
  }
  return dist;
}



KARO_DEF NARecti64 karoGetEdgeBounds(const KaroEdge* edge) {
  NAPos pos1 = karoGetJoinAnchorPos(edge->p1);
  NAPos pos2 = karoGetJoinAnchorPos(edge->p2);
  return naMakeRecti64Combination(
    karoMakePosi64WithPosRound(pos1),
    karoMakePosi64WithPosRound(pos2));
}



KARO_DEF NABool karoIsEdgeContainedInRect(const KaroEdge* edge, NARect rect) {
  NAPos pos1 = karoGetJoinAnchorPos(edge->p1);
  NAPos pos2 = karoGetJoinAnchorPos(edge->p2);
  return karoClipLine(&pos1, &pos2, &rect, NA_NULL, NA_NULL);
}



KARO_DEF void karoGetEdgeMainJoinsConst(const KaroEdge* edge, const KaroJoin** join1, const KaroJoin** join2) {
  *join1 = edge->p1;
  *join2 = edge->p2;
}



KARO_DEF void karoGetEdgeMainJoinsMutable(const KaroEdge* edge, KaroJoin** join1, KaroJoin** join2) {
  *join1 = edge->p1;
  *join2 = edge->p2;
}



KARO_DEF KaroColorId karoGetEdgeColor(const KaroEdge* edge) {
  return edge->color;
}



KARO_DEF KaroLineThickness karoGetLineThickness(const KaroEdge* edge) {
  return edge->thickness;
}



KARO_DEF KaroArrowHead karoGetEdgeArrowHead1(const KaroEdge* edge) {
  return edge->arrowHead1;
}



KARO_DEF KaroArrowHead karoGetEdgeArrowHead2(const KaroEdge* edge) {
  return edge->arrowHead2;
}



KARO_DEF uint32 karoGetEdgeFlags(const KaroEdge* edge) {
  return edge->flags;
}



KARO_DEF void karoSelectEdge(KaroEdge* edge, KaroLayer* selection, NARect coverRect, NABool add, NABool recursive) {
  karoSelectLayerObject(selection, (KaroObject*)edge, add);
  const KaroJoin* join1;
  const KaroJoin* join2;
  karoGetEdgeMainJoinsConst(edge, &join1, &join2);
  if(recursive) {
    karoSelectObject((KaroObject*)join1, selection, coverRect, add, recursive);
    karoSelectObject((KaroObject*)join2, selection, coverRect, add, recursive);
  }else{
    int64 joinCount = 0;
    if(karoIsObjectContainedInRect((KaroObject*)join1, coverRect)) {
      joinCount++;
      karoSelectObject((KaroObject*)join1, selection, coverRect, add, recursive);
    }
    if(karoIsObjectContainedInRect((KaroObject*)join2, coverRect)) {
      joinCount++;
      karoSelectObject((KaroObject*)join2, selection, coverRect, add, recursive);
    }
    if(!joinCount) {
      karoSelectObject((KaroObject*)join1, selection, coverRect, add, recursive);
      karoSelectObject((KaroObject*)join2, selection, coverRect, add, recursive);
    }
  }
}



KARO_DEF void karoStartEdgeListening(KaroEdge* edge) {
  karoListenJoin(edge->p1, (KaroObject*)edge);
  karoListenJoin(edge->p2, (KaroObject*)edge);
}
KARO_DEF void karoStopEdgeListening(KaroEdge* edge) {
  karoUnlistenJoin(edge->p1, (KaroObject*)edge);
  karoUnlistenJoin(edge->p2, (KaroObject*)edge);
}



KARO_HDEF NAPos karoDrawArrowHeadPlain(NAPos pos, double ang, NABool inwards, double arrowSize, KaroOutputContext* context) {
  NA_UNUSED(arrowSize);
  NAPos anchor;
  if(inwards) {
    anchor = naMakePos(pos.x + arrowSize * naCos(ang), pos.y + arrowSize * naSin(ang));
  }else{
    anchor = naMakePos(pos.x - arrowSize * naCos(ang), pos.y - arrowSize * naSin(ang));
  }
  NAPos tip = naMakePos(anchor.x + naCos(ang), anchor.y + naSin(ang));
  NAPos corner1 = naMakePos(anchor.x + naSin(ang), anchor.y - naCos(ang));
  NAPos corner2 = naMakePos(anchor.x - naSin(ang), anchor.y + naCos(ang));
  karoDrawTriangle(context, tip, corner1, corner2);
  if(inwards) {
    pos = naMakePos(pos.x + arrowSize * naCos(ang), pos.y + arrowSize * naSin(ang));
  }else{
    pos = naMakePos(pos.x - arrowSize * naCos(ang), pos.y - arrowSize * naSin(ang));
  }
  return pos;
}

KARO_HDEF NAPos karoDrawArrowHeadFilledStump(NAPos pos, double ang, NABool inwards, double arrowSize, KaroOutputContext* context) {
  NAPos anchor;
  if(inwards) {
    anchor = naMakePos(pos.x, pos.y);
  }else{
    anchor = naMakePos(pos.x - (arrowSize * 5./9.) * naCos(ang), pos.y - (arrowSize * 5./9.) * naSin(ang));
  }
  NAPos tip = naMakePos(anchor.x + (arrowSize * 5./9.) * naCos(ang), anchor.y + (arrowSize * 5./9.) * naSin(ang));
  NAPos corner1 = naMakePos(anchor.x + (arrowSize * 5./9.) * naSin(ang), anchor.y - (arrowSize * 5./9.) * naCos(ang));
  NAPos corner2 = naMakePos(anchor.x - (arrowSize * 5./9.) * naSin(ang), anchor.y + (arrowSize * 5./9.) * naCos(ang));
  karoDrawTriangle(context, tip, corner1, corner2);
  if(inwards) {
    pos = naMakePos(pos.x + (arrowSize * 5./9.) * naCos(ang), pos.y + (arrowSize * 5./9.) * naSin(ang));
  }
  return pos;
}

KARO_HDEF NAPos karoDrawArrowHeadFilledPointy(NAPos pos, double ang, NABool inwards, double arrowSize, KaroOutputContext* context) {
  NAPos anchor;
  if(inwards) {
    anchor = naMakePos(pos.x, pos.y);
  }else{
    anchor = naMakePos(pos.x - arrowSize * naCos(ang), pos.y - arrowSize * naSin(ang));
  }
  NAPos tip = naMakePos(anchor.x + arrowSize * naCos(ang), anchor.y + arrowSize * naSin(ang));
  NAPos corner1 = naMakePos(anchor.x + (arrowSize * 3.5/9.) * naSin(ang), anchor.y - (arrowSize * 3.5/9.) * naCos(ang));
  NAPos corner2 = naMakePos(anchor.x - (arrowSize * 3.5/9.) * naSin(ang), anchor.y + (arrowSize * 3.5/9.) * naCos(ang));
  karoDrawTriangle(context, tip, corner1, corner2);
  if(inwards) {
    pos = naMakePos(pos.x + arrowSize * naCos(ang), pos.y + arrowSize * naSin(ang));
  }
  return pos;
}

KARO_HDEF NAPos karoDrawArrowHeadFilledSpear(NAPos pos, double ang, NABool inwards, double arrowSize, KaroOutputContext* context) {
  NAPos anchor;
  if(inwards) {
    anchor = naMakePos(pos.x + (arrowSize * 2.5/9.) * naCos(ang), pos.y + (arrowSize * 2.5/9.) * naSin(ang));
  }else{
    anchor = naMakePos(pos.x - (arrowSize * 7.5/9.) * naCos(ang), pos.y - (arrowSize * 7.5/9.) * naSin(ang));
  }
  NAPos tip = naMakePos(anchor.x + (arrowSize * 7.5/9.) * naCos(ang), anchor.y + (arrowSize * 7.5/9.) * naSin(ang));
  NAPos corner1 = naMakePos(anchor.x + (arrowSize * 4./9.) * naSin(ang) - (arrowSize * 2.5/9.) * naCos(ang), anchor.y - (arrowSize * 4./9.) * naCos(ang) - (arrowSize * 2.5/9.) * naSin(ang));
  NAPos corner2 = naMakePos(anchor.x - (arrowSize * 4./9.) * naSin(ang) - (arrowSize * 2.5/9.) * naCos(ang), anchor.y + (arrowSize * 4./9.) * naCos(ang) - (arrowSize * 2.5/9.) * naSin(ang));
  karoDrawTriangle(context, anchor, corner1, tip);
  karoDrawTriangle(context, anchor, corner2, tip);
  if(inwards) {
    pos = naMakePos(pos.x + (arrowSize * 7.5/9.) * naCos(ang), pos.y + (arrowSize * 7.5/9.) * naSin(ang));
  }
  return pos;
}

KARO_HDEF NAPos karoDrawArrowHeadLinePointy(NAPos pos, double ang, NABool inwards, double arrowSize, KaroOutputContext* context) {
  NAPos anchor;
  if(inwards) {
    anchor = naMakePos(pos.x + (arrowSize * 6.5/9.) * naCos(ang), pos.y + (arrowSize * 6.5/9.) * naSin(ang));
  }else{
    anchor = naMakePos(pos.x - (arrowSize * 2.5/9.) * naCos(ang), pos.y - (arrowSize * 2.5/9.) * naSin(ang));
  }
  NAPos tip = naMakePos(anchor.x + (arrowSize * 2.5/9.) * naCos(ang), anchor.y + (arrowSize * 2.5/9.) * naSin(ang));
  NAPos corner1 = naMakePos(anchor.x + (arrowSize * 4./9.) * naSin(ang) - (arrowSize * 6.5/9.) * naCos(ang), anchor.y - (arrowSize * 4./9.) * naCos(ang) - (arrowSize * 6.5/9.) * naSin(ang));
  NAPos corner2 = naMakePos(anchor.x - (arrowSize * 4./9.) * naSin(ang) - (arrowSize * 6.5/9.) * naCos(ang), anchor.y + (arrowSize * 4./9.) * naCos(ang) - (arrowSize * 6.5/9.) * naSin(ang));
  karoDrawTriangle(context, anchor, corner1, tip);
  karoDrawTriangle(context, anchor, corner2, tip);
  if(inwards) {
    pos = naMakePos(pos.x + (arrowSize * 9./9.) * naCos(ang), pos.y + (arrowSize * 9./9.) * naSin(ang));
  }
  return pos;
}

KARO_HDEF NAPos karoDrawArrowHeadLineStump(NAPos pos, double ang, NABool inwards, double arrowSize, KaroOutputContext* context) {
  NAPos anchor;
  if(inwards) {
    anchor = naMakePos(pos.x, pos.y);
  }else{
    anchor = naMakePos(pos.x - (arrowSize * 5/9.) * naCos(ang), pos.y - (arrowSize * 5/9.) * naSin(ang));
  }
  NAPos tip = naMakePos(anchor.x + (arrowSize * 5./9.) * naCos(ang), anchor.y + (arrowSize * 5./9.) * naSin(ang));
  NAPos corner1 = naMakePos(anchor.x - (arrowSize * 5./9.) * naSin(ang), anchor.y + (arrowSize * 5./9.) * naCos(ang));
  NAPos corner2 = naMakePos(anchor.x + (arrowSize * 5./9.) * naSin(ang), anchor.y - (arrowSize * 5./9.) * naCos(ang));
  karoDrawLine(context, corner1, tip);
  karoDrawLine(context, corner2, tip);
  if(inwards) {
    pos = naMakePos(pos.x + (arrowSize * 5./9.) * naCos(ang), pos.y + (arrowSize * 5./9.) * naSin(ang));
  }
  return pos;
}



KARO_DEF NAPos karoDrawArrowHead(NAPos pos, double ang, NABool inwards, KaroArrowHead arrowHead, double arrowSize, KaroOutputContext* context) {

  if(karoGetOutputContextDrawTarget(context) == KARO_DRAW_TARGET_TXT) {
  
    if(arrowHead != KARO_ARROW_HEAD_NONE) {
      pos = karoDrawArrowHeadPlain(pos, ang, inwards, arrowSize, context);
    }

  }else{

    switch(arrowHead) {
    case KARO_ARROW_HEAD_FILLED_STUMP: 
      pos = karoDrawArrowHeadFilledStump(pos, ang, inwards, arrowSize, context);
      break;
    case KARO_ARROW_HEAD_FILLED_POINTY: 
      pos = karoDrawArrowHeadFilledPointy(pos, ang, inwards, arrowSize, context);
      break;
    case KARO_ARROW_HEAD_FILLED_SPEAR: 
      pos = karoDrawArrowHeadFilledSpear(pos, ang, inwards, arrowSize, context);
      break;
    case KARO_ARROW_HEAD_LINE_POINTY: 
      pos = karoDrawArrowHeadLinePointy(pos, ang, inwards, arrowSize, context);
      break;
    case KARO_ARROW_HEAD_LINE_STUMP: 
      pos = karoDrawArrowHeadLineStump(pos, ang, inwards, arrowSize, context);
      break;
    default:
      break;
    }
  }
  
  return pos;
}



#define KARO_DOTTED_LINE_LEN 2.
#define KARO_DASHED_LINE_LEN 6.

KARO_DEF void karoDrawEdge(const KaroEdge* edge, KaroOutputContext* context) {
  double hakaScale = karoGetOutputContextHakaScale(context);
  
  const KaroJoin* join1;
  const KaroJoin* join2;
  karoGetEdgeMainJoinsConst(edge, &join1, &join2);
  NAPos pos1 = karoGetJoinAnchorPos(join1);
  NAPos pos2 = karoGetJoinAnchorPos(join2);

  NASize hakaSize = karoGetOutputContextHakaSize(context);
  pos1 = karoConvertHakaToPointPos(hakaSize, pos1);
  pos2 = karoConvertHakaToPointPos(hakaSize, pos2);
  NAVec2d diff = {pos2.x - pos1.x, pos2.y - pos1.y};
  double ang = naAtan2(diff[1], diff[0]);
  double arrowSize;
  double strokeWidth;

  KaroLineThickness lineThickness = edge->thickness;
  if(karoGetOutputContextDrawTarget(context) == KARO_DRAW_TARGET_TXT) {
    lineThickness = KARO_LINE_THICKNESS_1;
  }

  switch(lineThickness) {
  case KARO_LINE_THICKNESS_DOTTED:
  case KARO_LINE_THICKNESS_DASHED:
  case KARO_LINE_THICKNESS_1:
    arrowSize = 9 * hakaScale;
    strokeWidth = 1. * hakaScale;
    break;
  case KARO_LINE_THICKNESS_3:
    arrowSize = 18 * hakaScale;
    strokeWidth = 3. * hakaScale;
    break;
  case KARO_LINE_THICKNESS_5:
    arrowSize = 27 * hakaScale;
    strokeWidth = 5. * hakaScale;
    break;
  default:
    arrowSize = 9 * hakaScale;
    strokeWidth = 1. * hakaScale;
    break;
  }

  double zoom = karoGetOutputContextZoom(context);
  karoSetOutputContextStrokeColorId(context, edge->color);
  karoSetOutputContextFillColorId(context, edge->color);
  karoSetOutputContextLineWidth(context, strokeWidth);

  if(naLengthV2d(diff) != 0.) {
    karoSetOutputContextStrokeColorId(context, edge->color);

    if(edge->arrowHead1 != KARO_ARROW_HEAD_NONE && !naGetFlagu32(edge->flags, KARO_ARROW_1_DIRECTION_IN)) {
      pos1 = karoDrawArrowHead(pos1, ang + NA_PI, NA_FALSE, edge->arrowHead1, arrowSize, context);
    }else if(edge->arrowHead1 != KARO_ARROW_HEAD_NONE && naGetFlagu32(edge->flags, KARO_ARROW_1_DIRECTION_IN)) {
      pos1 = karoDrawArrowHead(pos1, ang, NA_TRUE, edge->arrowHead1, arrowSize, context);
    }

    if(!naGetFlagu32(edge->flags, KARO_ARROW_2_DIRECTION_IN)) {
      pos2 = karoDrawArrowHead(pos2, ang, NA_FALSE, edge->arrowHead2, arrowSize, context);
    }else if(edge->arrowHead2 != KARO_ARROW_HEAD_NONE && naGetFlagu32(edge->flags, KARO_ARROW_2_DIRECTION_IN)) {
      pos2 = karoDrawArrowHead(pos2, ang + NA_PI, NA_TRUE, edge->arrowHead2, arrowSize, context);
    }
  }

  switch(lineThickness) {
  case KARO_LINE_THICKNESS_DOTTED:
    {
      double dashlen = KARO_DOTTED_LINE_LEN * hakaScale;
      NAVec2d size = {pos2.x - pos1.x, pos2.y - pos1.y};
      if(size[0] != 0 || size[1] != 0) {
        if(zoom < .5) {
          karoDrawLine(context, pos1, pos2);
        }else{
          double len = naNormalizeV2dS(size);
          int segment = 0;
          karoSetOutputContextStrokeColorId(context, KARO_COLOR_TRANSPARENT);
          karoSetOutputContextFillColorId(context, edge->color);
          while((segment * dashlen) <= len) {
            NAVec2d start = {pos1.x, pos1.y};
            naMadV2dS(start, size, segment * dashlen);
            karoDrawCircle(context, naMakePos(start[0], start[1]), strokeWidth, 0., 0.);
            segment += 2;
          }
        }
      }
      break;
    }
  case KARO_LINE_THICKNESS_DASHED:
    {
      double dashlen = KARO_DASHED_LINE_LEN * hakaScale;
      NAVec2d size = {pos2.x - pos1.x, pos2.y - pos1.y};
      if(size[0] != 0 || size[1] != 0) {
        double len = naNormalizeV2dS(size);
        int segment = 0;
        while((segment * dashlen) <= len) {
          NAVec2d start = {pos1.x, pos1.y};
          NAVec2d end = {pos1.x, pos1.y};
          naMadV2dS(start, size, (segment + 0) * dashlen);
          if(((segment + 1) * dashlen) > len) {
            naFillV2d(end, pos2.x, pos2.y);
          }else{
            naMadV2dS(end, size, (segment + 1) * dashlen);
          }
          karoDrawLine(context, naMakePos(start[0], start[1]), naMakePos(end[0], end[1]));
          segment += 2;
        }
      }
      break;
    }
  case KARO_LINE_THICKNESS_1:
    karoDrawLine(context, pos1, pos2);
    break;
  case KARO_LINE_THICKNESS_3:
    karoDrawLine(context, pos1, pos2);
    break;
  case KARO_LINE_THICKNESS_5:
    karoDrawLine(context, pos1, pos2);
    break;
  default: break;
  }
}



KARO_DEF void karoDrawEdgeSurrounding(const KaroEdge* edge, KaroOutputContext* context) {
  double hakaScale = karoGetOutputContextHakaScale(context);
  NAPos pos1 = karoGetJoinAnchorPos(edge->p1);
  NAPos pos2 = karoGetJoinAnchorPos(edge->p2);

  double lineWidth;
  switch(edge->thickness) {
  case KARO_LINE_THICKNESS_DOTTED: lineWidth = 7.; break;
  case KARO_LINE_THICKNESS_DASHED: lineWidth = 5.; break;
  case KARO_LINE_THICKNESS_1: lineWidth = 5.; break;
  case KARO_LINE_THICKNESS_3: lineWidth = 9.; break;
  case KARO_LINE_THICKNESS_5: lineWidth = 11.; break;
  default:
    lineWidth = 1.;
    #ifndef NDEBUG
      karoError("Invalid edge thickness");
    #endif
    break;
  }
  
  karoSetOutputContextLineWidth(context, lineWidth * hakaScale);
  karoDrawHakaLine(context, pos1, pos2);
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
