
#include "KaroChunkII.h"

#include "NAStruct/NAList.h"
#include "NAMath/NAVectorAlgebra.h"

#include "../Elements/KaroCell.h"
#include "../Elements/KaroEdge.h"
#include "../Elements/KaroElement.h"
#include "../Elements/KaroJoin.h"
#include "KaroChunkNode.h"
#include "../../Presentation/OutputContexts/KaroOutputContext.h"
#include "../KaroSubLayer.h"



KARO_HDEF void karoRecomputeChunkObjectBounds(KaroChunk* chunk) {
  karoGetChunkNodeMutable(chunk)->objectBounds = naMakeRecti64Zero();
  
  NAListIterator iter = naMakeListAccessor(karoGetChunkObjects(chunk));
  while(naIterateList(&iter)) {
    const KaroObject* obj = naGetListCurConst(&iter);

    karoAddChunkNodeObjectBounds(karoGetChunkNodeMutable(chunk), karoGetObjectBounds(obj));
    // Note: Do not do an optimization for breaking when the old bounds
    // have been achieved. This function is called at times where multiple
    // things get added, not only when removed.
  }
  naClearListIterator(&iter);
}



KARO_DEF KaroObject* karoGetChunkObject(const KaroChunk* chunk, KaroObject* obj) {
  NAListIterator iter = naMakeListAccessor(karoGetChunkObjects(chunk));
  NABool found = naLocateListData(&iter, obj);
  naClearListIterator(&iter);
  return (found ? obj : NA_NULL);
}



KARO_DEF void karoRefChunkObject(KaroChunk* chunk, KaroObject* obj, NABool add) {
  if(add) {
    naAddListLastMutable(karoGetChunkObjectsMutable(chunk), naRetain(obj));
    karoAddChunkNodeObjectBounds(karoGetChunkNodeMutable(chunk), karoGetObjectBounds(obj));
  }else{
    NAListIterator iter = naMakeListModifier(karoGetChunkObjectsMutable(chunk));
    NABool found = naLocateListData(&iter, obj);
    if(found) {
      naRemoveListCurMutable(&iter, NA_FALSE);
      naRelease(obj);
      karoRecomputeChunkObjectBounds(chunk);
    }else{
      #ifndef NDEBUG
        karoError("Object not found");
      #endif
    }
    naClearListIterator(&iter);
  }
}



KARO_DEF void karoRefChunkAllObjects(KaroChunk* dstChunk, const KaroChunk* srcChunk, NABool add) {
  NAListIterator iter = naMakeListMutator(karoGetChunkObjects(srcChunk));
  while(naIterateList(&iter)) {
    KaroObject* obj = naGetListCurMutable(&iter);
    karoRefChunkObject(dstChunk, obj, add);
  }
  naClearListIterator(&iter);
  karoRecomputeChunkObjectBounds(dstChunk);
}



KARO_DEF void karoChangeChunkListening(KaroChunk* chunk, NABool start) {
  NAListIterator iter = naMakeListMutator(karoGetChunkObjects(chunk));
  while(naIterateList(&iter)) {
    KaroObject* obj = naGetListCurMutable(&iter);

    if(karoTickElement(obj)) {
      if(start) {karoStartObjectListening(obj);}else{karoStopObjectListening(obj);}
    }
  }
  naClearListIterator(&iter);
}



KARO_DEF void karoRefChunkConnectedObjects(KaroChunk* chunk, KaroSubLayer* subLayer, NABool add) {
  NAListIterator iter = naMakeListMutator(karoGetChunkObjects(chunk));
  while(naIterateList(&iter)) {
    KaroObject* obj = naGetListCurMutable(&iter);

    if(karoTickElement(obj) && karoGetElementType(obj) == KARO_ELEMENT_EDGE) {
      KaroJoin* join1;
      KaroJoin* join2;
      karoGetEdgeMainJoinsMutable((KaroEdge*)obj, &join1, &join2);
      if(karoDoesSubLayerContainObject(subLayer, (KaroObject*)join1) != add) {
        karoRefSubLayerObject(subLayer, (KaroObject*)join1, NA_TRUE);
      }
      if(karoDoesSubLayerContainObject(subLayer, (KaroObject*)join2) != add) {
        karoRefSubLayerObject(subLayer, (KaroObject*)join2, NA_TRUE);
      }
    }
  }
  naClearListIterator(&iter);
  karoRecomputeChunkObjectBounds(chunk);
}



KARO_DEF NABool karoDoesChunkContainElement(const KaroChunk* chunk, NARecti64 chunkRect, const KaroObject* elem) {
  if(karoGetElementType(elem) == KARO_ELEMENT_CELL) {
    return karoDoesChunkContainCell(chunk, chunkRect, karoGetCellAnchorPos((KaroCell*)elem), karoGetCellSymbolId((KaroCell*)elem));
  }else{
    return karoDoesChunkContainObject(chunk, elem);
  }
}



KARO_DEF NABool karoDoesChunkContainObject(const KaroChunk* chunk, const KaroObject* obj) {
  #ifndef NDEBUG
    if((karoGetElementType(obj) == KARO_ELEMENT_CELL) || (karoGetElementType(obj) == KARO_ELEMENT_CELL))
      karoError("You should use karoDoesChunkContainElement for non-objects");
  #endif
  NAListIterator iter = naMakeListAccessor(karoGetChunkObjects(chunk));
  NABool found = naLocateListData(&iter, obj);
  naClearListIterator(&iter);
  return found;
}



void karoEraseChunkObjectsInRect(KaroChunk* chunk, NARect rect, KaroSubLayer* addedObjects, KaroSubLayer* removedObjects, KaroSubLayer* minus) {  
//  NAList edgeList;
//  naInitList(&edgeList);
  
  // We store all edges which overlap with rect into a separate list. This, so
  // we can manipulate the true edge list of this chunk undisturbed later.
//  NAListIterator iter = naMakeListMutator(karoGetChunkObjects(chunk));
//  while(naIterateList(&iter)) {
//    KaroObject* obj = naGetListCurMutable(&iter);
//
//    if(karoGetElementType(obj) == KARO_ELEMENT_EDGE && karoIsObjectContainedInRect(obj, rect)) {
//      naRetain(obj);
//      naAddListLastMutable(&edgeList, obj);
//    }
//  }
//  naClearListIterator(&iter);
  
  NAListIterator iter = naMakeListMutator(karoGetChunkObjects(chunk));
  while(naIterateList(&iter)) {
    KaroObject* obj = naGetListCurMutable(&iter);

    if(karoTickElement((KaroElement*)obj)) {
      NABool create1 = NA_TRUE;
      NABool create2 = NA_TRUE;

      if((karoGetElementType(obj) == KARO_ELEMENT_EDGE) &&
        (karoIsObjectContainedInRect(obj, rect)) &&
        (!minus || !karoDoesSubLayerContainObject(minus, obj))) {
        KaroEdge* edge = (KaroEdge*)obj;
      
        #ifndef NDEBUG
          if(karoDoesSubLayerContainObject(removedObjects, (KaroObject*)edge))
            karoError("Edge should not be removed twice.");
        #endif
        
        // Find out the original join positions of the edge.
        KaroJoin* join1;
        KaroJoin* join2;
        karoGetEdgeMainJoinsMutable(edge, &join1, &join2);
        NAPos join1pos = karoGetJoinAnchorPos(join1);
        NAPos join2pos = karoGetJoinAnchorPos(join2);
        NAVec2d diff = {join2pos.x - join1pos.x, join2pos.y - join1pos.y};
        double length = naLengthV2d(diff);

        karoRefSubLayerObject(removedObjects, (KaroObject*)edge, NA_TRUE);
        karoRefSubLayerObject(removedObjects, (KaroObject*)join1, NA_TRUE);
        karoRefSubLayerObject(removedObjects, (KaroObject*)join2, NA_TRUE);
        
        // Find out the start and end of the line which depicts the erased part
        // of the edge
        NAPos startPos = join1pos;
        NAPos endPos = join2pos;
        double clipLength1;
        double clipLength2;
        karoClipLine(&startPos, &endPos, &rect, &clipLength1, &clipLength2);
        
        // We extend the clipped part such that the remaining lines have a
        // length divisible by the haka size.
        clipLength1 = naFloor(clipLength1);
        clipLength2 = naFloor(clipLength2);
        
        // if an endpoint was not clipped by rect, it means, it is fully contained
        // in the erase segment and hence, no new line must be created at that
        // side.
        if(clipLength1 == 0.) {create1 = NA_FALSE;}
        if(clipLength2 == 0.) {create2 = NA_FALSE;}
        
        if(create1) {
          NAPos join1endPos = naMakePos(join1pos.x + (clipLength1 / length) * diff[0], join1pos.y + (clipLength1 / length) * diff[1]);
          KaroJoin* join1end = karoCreateSubLayerJoin(addedObjects, join1endPos);
          karoRefSubLayerObject(addedObjects, (KaroObject*)join1, NA_TRUE);
          karoCreateSubLayerEdge(
            addedObjects,
            join1,
            join1end,
            karoGetEdgeColor(edge),
            karoGetLineThickness(edge),
            karoGetEdgeArrowHead1(edge),
            KARO_ARROW_HEAD_NONE,
            karoGetEdgeFlags(edge) & KARO_ARROW_1_DIRECTION_IN);
        }
        
        if(create2) {
          NAPos join2startPos = naMakePos(join2pos.x - (clipLength2 / length) * diff[0], join2pos.y - (clipLength2 / length) * diff[1]);
          KaroJoin* join2start = karoCreateSubLayerJoin(addedObjects, join2startPos);
          karoRefSubLayerObject(addedObjects, (KaroObject*)join2, NA_TRUE);
          karoCreateSubLayerEdge(
            addedObjects,
            join2start,
            join2,
            karoGetEdgeColor(edge),
            karoGetLineThickness(edge),
            KARO_ARROW_HEAD_NONE,
            karoGetEdgeArrowHead2(edge),
            karoGetEdgeFlags(edge) & KARO_ARROW_2_DIRECTION_IN);
        }
      }
    }
//    naRelease(edge);
  }
  naClearListIterator(&iter);
  
//  naClearList(&edgeList, (NAMutator)naRelease;
  }


void karoPaintChunkObjectsInRect(KaroChunk* chunk, NARect rect, KaroLineThickness thickness, KaroColorId colorId, KaroSubLayer* minus, KaroSubLayer* plus, NABool paintthickness) {
  NAListIterator iter = naMakeListMutator(karoGetChunkObjects(chunk));
  while(naIterateList(&iter)) {
    KaroObject* obj = naGetListCurMutable(&iter);

    if(karoGetElementType(obj) == KARO_ELEMENT_EDGE && karoIsObjectContainedInRect(obj, rect)) {
      KaroEdge* edge = (KaroEdge*)obj;
      KaroJoin* join1;
      KaroJoin* join2;
      karoGetEdgeMainJoinsMutable(edge, &join1, &join2);
      
      KaroElement* altElem = karoGetElementAlternative(obj);
      if(altElem) {
        KaroEdge* altedge = (KaroEdge*)altElem;
        karoSetElementAlternative((KaroElement*)edge, NA_NULL);
        karoRefSubLayerObject(plus, (KaroObject*)altedge, NA_FALSE);
      }else{
        karoRefSubLayerObject(minus, (KaroObject*)edge, NA_TRUE);
      }

      KaroLineThickness newthickness;
      if(paintthickness) {
        newthickness = thickness;
      }else{
        newthickness = karoGetLineThickness(edge);
      }
      KaroEdge* newedge = karoCreateSubLayerEdge(plus, join1, join2, colorId, newthickness, karoGetEdgeArrowHead1(edge), karoGetEdgeArrowHead2(edge), karoGetEdgeFlags(edge));
      karoSetElementAlternative((KaroElement*)edge, (KaroElement*)newedge);
    }
  }
  naClearListIterator(&iter);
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
