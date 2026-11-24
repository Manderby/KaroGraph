
#include "KaroLayer.h"

#include "NAStruct/NAArray.h"
#include "NAMath/NACoord.h"
#include "NAMath/NAVectorAlgebra.h"

#include "../Application/KaroMath.h"
#include "../Presentation/OutputContexts/KaroOutputContext.h"
#include "Chunk/KaroCellData.h"
#include "Chunk/KaroChunk.h"
#include "Elements/KaroCell.h"
#include "Elements/KaroEdge.h"
#include "Elements/KaroElement.h"
#include "Elements/KaroJoin.h"
#include "Elements/KaroObject.h"
#include "KaroSubLayer.h"



struct KaroLayer{
  KaroSubLayer* content;
  KaroSubLayer* plus;
  KaroSubLayer* minus;
};

void karo_DestructLayer(KaroLayer* layer);
NA_RUNTIME_TYPE(KaroLayer, karo_DestructLayer, NA_TRUE);



KARO_DEF KaroLayer* karoCreateLayer(KaroSubLayer* content) {
  KaroLayer* layer = naCreate(KaroLayer);
  if(content) {
    layer->content = naRetain(content);
  }else{
    layer->content = karoCreateSubLayer(NA_FALSE);
  }
  layer->plus    = karoCreateSubLayer(NA_FALSE);
  layer->minus   = karoCreateSubLayer(NA_FALSE);
  return layer;
}



KARO_HDEF void karo_DestructLayer(KaroLayer* layer) {
  naRelease(layer->content);
  naRelease(layer->plus);
  naRelease(layer->minus);
}



KARO_DEF NABool karoIsLayerEmpty(KaroLayer* layer) {
  return (karoIsSubLayerEmpty(layer->content) && karoIsSubLayerEmpty(layer->plus) && karoIsSubLayerEmpty(layer->minus));
}



KARO_DEF NARecti64 karoGetLayerBounds(KaroLayer* layer) {
  NARecti64 bounds = naMakeRecti64UnionE(karoGetSubLayerContentRect(layer->content), karoGetSubLayerContentRect(layer->plus));
  if(naIsRecti64Empty(bounds)) {bounds = naMakeRecti64Zero();}
  return bounds;
}



KARO_DEF NABool karoHasLayerChanges(KaroLayer* layer) {
  return (!karoIsSubLayerEmpty(layer->plus) || !karoIsSubLayerEmpty(layer->minus));
}



KARO_DEF void karoDiscardLayerChanges(KaroLayer* layer) {
  karoInvalidateLayerAlternateObjects(layer);
  naRelease(layer->plus);
  naRelease(layer->minus);
  layer->plus = karoCreateSubLayer(NA_FALSE);
  layer->minus = karoCreateSubLayer(NA_FALSE);
}



KARO_DEF void karoDiscardLayerPlusChanges(KaroLayer* layer) {
  karoInvalidateLayerAlternateObjects(layer);
  naRelease(layer->plus);
  layer->plus = karoCreateSubLayer(NA_FALSE);
}



KARO_DEF void karoCombineLayerChanges(KaroLayer* layer) {
  karoCombineSubLayers(layer->minus, layer->plus, layer->content);
}



KARO_DEF void karoCommitLayerChanges(KaroLayer* layer) {
  // Subtract all things from minus, if available
  karoRefSubLayer(layer->content, layer->minus, NA_FALSE);
  // Add all things from plus.
  karoRefSubLayer(layer->content, layer->plus, NA_TRUE);
  // empty the change subLayers.
  karoDiscardLayerChanges(layer);
}



KARO_DEF KaroSubLayer* karoGetLayerContent(KaroLayer* layer) {
  return layer->content;
}



KARO_DEF KaroSubLayer* karoGetLayerMinus(KaroLayer* layer) {
  return layer->minus;
}



KARO_DEF KaroSubLayer* karoGetLayerPlus(KaroLayer* layer) {
  return layer->plus;
}



KARO_DEF void karoSetLayerMinus(KaroLayer* layer, KaroSubLayer* minus) {
  #ifndef NDEBUG
    if(!karoIsSubLayerEmpty(layer->minus))
      karoError("minus should be empty.");
  #endif

  naRelease(layer->minus);
  layer->minus = naRetain(minus);
}



KARO_DEF void karoSetLayerPlus(KaroLayer* layer, KaroSubLayer* subLayer, NAPos shift) {
  #ifndef NDEBUG
    if(!karoIsSubLayerEmpty(layer->plus))
      karoError("plus should be empty.");
    if(karoIsSubLayerActive(subLayer))
      karoError("Can not set an active subLayer");
  #endif

  naRelease(layer->plus);
  if(naEqualPos(shift, naMakePos(0., 0.))) {
    layer->plus = naRetain(subLayer);
  }else{
    layer->plus = karoCreateSubLayerShifted(subLayer, shift);
  }
}



KARO_DEF void karoRefLayerCellData(KaroLayer* layer, KaroCellData data, NAPosi64 pos, NABool add) {
  if(add) {
    karoRefSubLayerCellData(layer->plus, data, pos, NA_TRUE);
  }else{
    karoRefSubLayerCellData(layer->minus, data, pos, NA_TRUE);
  }
}



KARO_DEF void karoRefLayerCellDataLine(KaroLayer* layer, KaroCellData data, NAPos startPos, NAPos endPos, NAPos anchorpos, NABool large, NABool add) {
  NA_UNUSED(anchorpos);
  NA_UNUSED(add);
  #ifndef NDEBUG
    if(!add)
      karoError("Not add is not implemented");
  #endif
  NAArray bresenham;
  naInitArrayWithBresenhamLine(
    &bresenham,
    karoMakePosi64WithPosRound(startPos),
    karoMakePosi64WithPosRound(endPos));
  
  NAArrayIterator iter = naMakeArrayAccessor(&bresenham);
  while(naIterateArray(&iter, 1)) {
    const NAPosi64* curPos = naGetArrayCurConst(&iter);
    if(large) {
      NAPosi64 largePos = *curPos;
      if(!(largePos.x % 2)) {largePos.x -= 1;}
      if(!(largePos.y % 2)) {largePos.y -= 1;}
      // Alternate solution for large symbols
//      if((largePos.x - anchorpos.x) % 2) {largePos.x -= 1;}
//      if((largePos.y - anchorpos.y) % 2) {largePos.y -= 1;}
      karoRefLayerCellData(layer, data, largePos, NA_TRUE);
    }else{
      karoRefLayerCellData(layer, data, *curPos, NA_TRUE);
    }
  }
  naClearArrayIterator(&iter);

  naClearArray(&bresenham);
}



KARO_DEF void karoPaintLayerInRect(KaroLayer* layer, NARect rect, KaroLineThickness thickness, KaroColorId colorId, NABool paintthickness) {
  NAPosi64 pos;
  NAPosi64 pos1 = naMakePosi64((int64)naFloor(rect.pos.x) + 1, (int64)naFloor(rect.pos.y) + 1);
  NAPosi64 pos2 = naMakePosi64((int64)naCeil(naGetRectEndX(rect)) - 1, (int64)naCeil(naGetRectEndY(rect)) - 1);
  if(pos1.x > pos2.x) {pos1.x = (int64)naRound((rect.pos.x + naGetRectEndX(rect)) * .5); pos2.x = pos1.x;}
  if(pos1.y > pos2.y) {pos1.y = (int64)naRound((rect.pos.y + naGetRectEndY(rect)) * .5); pos2.y = pos1.y;}
  NARecti64 rectInt = naMakeRecti64Combination(pos1, pos2);
  for(pos.y = rectInt.pos.y; pos.y < naGetRecti64EndY(rectInt); pos.y++) {
    for(pos.x = rectInt.pos.x; pos.x < naGetRecti64EndX(rectInt); pos.x++) {
      KaroCellData data = karoGetSubLayerCellData(layer->content, pos);
      data.colorId = colorId;
      karoRefLayerCellData(layer, data, pos, NA_TRUE);
    }
  }

  karoTick();
  karoPaintSubLayerObjectsInRect(layer->content, rect, thickness, colorId, layer->minus, layer->plus, paintthickness);
}



void karoInvalidateLayerAlternateObjects(KaroLayer* layer) {
  karoInvalidateSubLayerAlternateObjects(layer->content);
}



KARO_DEF NABool karoDoesLayerContainElement(const KaroLayer* layer, const KaroElement* elem) {
  NABool incon = karoDoesSubLayerContainElement(layer->content, elem);
  NABool inplus = karoDoesSubLayerContainElement(layer->plus, elem);
  NABool inminus = karoDoesSubLayerContainElement(layer->minus, elem);
  return (inplus || (incon && !inminus));
}



KARO_DEF void karoEraseLayer(KaroLayer* layer) {
  #ifndef NDEBUG
    if(!karoIsSubLayerEmpty(layer->minus))
      karoError("Layer Minus Sublayer needs to be empty.");
    if(!karoIsSubLayerEmpty(layer->plus))
      karoError("Layer Plus Sublayer should to be empty.");
  #endif
  karoRefSubLayer(layer->minus, layer->content, NA_TRUE);
}



KARO_DEF void karoEraseLayerSelected(KaroLayer* layer, KaroLayer* selection) {
  karoRefSubLayer(layer->minus, selection->content, NA_TRUE);
  karoRefSubLayerConnectedObjects(layer->minus);
}



KARO_DEF void karoEraseLayerInRect(KaroLayer* layer, NARect rect) {
  NAPosi64 pos1 = naMakePosi64(
    (int64)naFloor(rect.pos.x) + 1,
    (int64)naFloor(rect.pos.y) + 1);
  NAPosi64 pos2 = naMakePosi64(
    (int64)naCeil(naGetRectEndX(rect)) - 1,
    (int64)naCeil(naGetRectEndY(rect)) - 1);
  if(pos1.x > pos2.x) {pos1.x = (int64)naRound((rect.pos.x + naGetRectEndX(rect)) * .5); pos2.x = pos1.x;}
  if(pos1.y > pos2.y) {pos1.y = (int64)naRound((rect.pos.y + naGetRectEndY(rect)) * .5); pos2.y = pos1.y;}
  NARecti64 rectInt = naMakeRecti64Combination(pos1, pos2);
  for(int64 y = rectInt.pos.y; y < naGetRecti64EndY(rectInt); y++) {
    for(int64 x = rectInt.pos.x; x < naGetRecti64EndX(rectInt); x++) {
      NAPosi64 pos = naMakePosi64(x, y);
      KaroCellData data = karoGetSubLayerCellData(layer->content, pos);
      karoRefLayerCellData(layer, data, pos, NA_FALSE);
    }
  }

  karoEraseSubLayerObjectsInRect(layer->content, layer->plus, layer->minus, rect);
}



KARO_DEF void karoSelectLayerInRect(KaroLayer* layer, NARect rect, KaroLayer* selectionlayer, NABool add, NABool recursive) {  
  karoSelectSubLayerInRect(layer->content, rect, selectionlayer, add, recursive);
}



KARO_DEF void karoSelectLayerObject(KaroLayer* selection, KaroObject* obj, NABool plus) {
  #ifndef NDEBUG
    if(!karoIsElementObject(obj))
      karoError("element should be a real object");
  #endif
  // Get the old object
  KaroObject* oldobj = karoGetSubLayerObject(selection->content, obj);
  if(plus && !oldobj) {
    // Add the new object in plus
    karoRefSubLayerObject(selection->plus, obj, NA_TRUE);
  }else if(!plus && oldobj) {
    // Store the old object in minus
    karoRefSubLayerObject(selection->minus, oldobj, NA_TRUE);
  }
}



KARO_DEF void karoMakeLayerSelectionFloating(KaroLayer* layer, KaroLayer* selection, NABool keepOld) {
  #ifndef NDEBUG
    if(!karoIsSubLayerEmpty(layer->minus))
      karoError("Layer Minus Sublayer needs to be empty.");
    if(!karoIsSubLayerEmpty(layer->plus))
      karoError("Layer Plus Sublayer should to be empty.");
    if(!karoIsSubLayerEmpty(selection->minus))
      karoError("Selection Minus Sublayer needs to be empty.");
    if(!karoIsSubLayerEmpty(selection->plus))
      karoError("Selection Plus Sublayer should to be empty.");
  #endif

  if(!keepOld) {
    karoRefSubLayer(layer->minus, selection->content, NA_TRUE);
  }
  karoRefSubLayer(selection->minus, selection->content, NA_TRUE);
}



void karoShiftLayerFloating(KaroLayer* layer, KaroLayer* selection, NAPos shift) {
  // We expect the contents to be shifted to be in selection minus.
  
  // We create a new subLayer containing the shifted symbols.
  naRelease(selection->plus);
  selection->plus = karoCreateSubLayerShifted(selection->minus, shift);

  // Then, we set layer plus to be the same as selection plus.
  naRelease(layer->plus);
  layer->plus = karoCreateSubLayer(NA_FALSE);
  karoRefSubLayer(layer->plus, selection->plus, NA_TRUE);
}



KARO_DEF KaroElement* karoGetLayerNearestElement(const KaroLayer* layer, NAPos coords, double radius) {
  KaroElement* elem = NA_NULL;
  double dist = NA_INFINITY;

  karoDetermineSubLayerNearestElement(layer->content, coords, radius, &elem, &dist);

  // If there is absolutely nothing found, we return a fallback cell.
  if(!elem) {
    KaroCellData celldata;
    karoInitCellData(&celldata); 
    elem = (KaroElement*)karoCreateCell(karoMakePosWithSubPos(coords), celldata);
  }

  return elem;
}



KARO_DEF void karoChangeLayerEdgeArrows(KaroLayer* layer, KaroEdge* edge, NAPos pos, NAPos end, KaroArrowHead defaultArrowHead) {  
  #ifndef NDEBUG
    if(karoGetElementType((KaroElement*)edge) != KARO_ELEMENT_EDGE)
      karoError("element is not an edge");
    if(!karoDoesSubLayerContainObject(layer->content, (KaroObject*)edge))
      karoError("Edge is not part of the content");
  #endif
  
  KaroJoin* join1;
  KaroJoin* join2;
  karoGetEdgeMainJoinsMutable(edge, &join1, &join2);
  NAPos join1pos = karoGetJoinAnchorPos(join1);
  NAPos join2pos = karoGetJoinAnchorPos(join2);
  
  NAVec2d pointing = {end.x - pos.x, end.y - pos.y};
  NAVec2d linediff = {join2pos.x - join1pos.x, join2pos.y - join1pos.y};

  NAVec2d diff1 = {pos.x - join1pos.x, pos.y - join1pos.y};
  NAVec2d diff2 = {pos.x - join2pos.x, pos.y - join2pos.y};
//  naMulV2dS(diff1, 10.);
//  naMulV2dS(diff2, 10.);
  double dist1 = naLengthV2d(diff1);
  double dist2 = naLengthV2d(diff2);
  
  NABool isAtPos1 = (dist1 < dist2);
  uint32 curFlag = karoGetEdgeFlags(edge);
  
  if(isAtPos1) {
    curFlag &= ~KARO_ARROW_1_DIRECTION_IN;
  }else{
    curFlag &= ~KARO_ARROW_2_DIRECTION_IN;
  }

  KaroArrowHead arrowHead1 = KARO_ARROW_HEAD_NONE;
  KaroArrowHead arrowHead2 = KARO_ARROW_HEAD_NONE;

//  if(naAlmostZero(pointing[0]) || naAlmostZero(pointing[1]))
  NABool isOnTop = naLengthV2d(pointing) < .5;
  double cosang = 0.;
  if(!isOnTop) {
    naNormalizeV2dS(pointing);
    naNormalizeV2dS(linediff);
    cosang = naDotV2d(pointing, linediff);
  }

  if(!isOnTop && cosang > .5) {
    if(isAtPos1) {
      curFlag |= KARO_ARROW_1_DIRECTION_IN;
      arrowHead1 = defaultArrowHead;
      arrowHead2 = karoGetEdgeArrowHead2(edge);
    }else{
      arrowHead1 = karoGetEdgeArrowHead1(edge);
      arrowHead2 = defaultArrowHead;
    }
  }else if(!isOnTop && cosang < -.5) {
    if(isAtPos1) {
      arrowHead1 = defaultArrowHead;
      arrowHead2 = karoGetEdgeArrowHead2(edge);
    }else{
      arrowHead1 = karoGetEdgeArrowHead1(edge);
      arrowHead2 = defaultArrowHead;
      curFlag |= KARO_ARROW_2_DIRECTION_IN;
    }
  }else{
    if(isAtPos1) {
      arrowHead1 = KARO_ARROW_HEAD_NONE;
      arrowHead2 = karoGetEdgeArrowHead2(edge);
    }else{
      arrowHead1 = karoGetEdgeArrowHead1(edge);
      arrowHead2 = KARO_ARROW_HEAD_NONE;        
    }
  }

  karoRefSubLayerObject(layer->minus, (KaroObject*)edge, NA_TRUE);
//    karoRefSubLayerObject(layer->minus, (KaroObject*)join1, NA_TRUE);
//    karoRefSubLayerObject(layer->minus, (KaroObject*)join2, NA_TRUE);
//    KaroJoin* newjoin1 = karoCreateSubLayerJoin(layer->plus, join1pos);
//    KaroJoin* newjoin2 = karoCreateSubLayerJoin(layer->plus, join2pos);
//    karoCreateSubLayerEdge(layer->plus, newjoin1, newjoin2, karoGetEdgeColor(edge), karoGetLineThickness(edge), curflag);
  karoCreateSubLayerEdge(
    layer->plus,
    join1,
    join2,
    karoGetEdgeColor(edge),
    karoGetLineThickness(edge),
    arrowHead1,
    arrowHead2,
    curFlag);
}








void karoDrawLayerInRecti(const KaroLayer* layer, NARect* viewRect, KaroOutputContext* context, const KaroDocument* doc, NABool selection) {
  karoDrawSubLayers(layer->content, layer->plus, layer->minus, viewRect, context, doc, selection);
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
