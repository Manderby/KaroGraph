
#include "KaroSubLayer.h"

#include "NAStruct/NAStack.h"
#include "NAStruct/NATree.h"

#include "../Presentation/OutputContexts/KaroOutputContext.h"
#include "../Application/KaroMath.h"
#include "Chunk/KaroCellData.h"
#include "Chunk/KaroChunk.h"
#include "Chunk/KaroChunkNode.h"
#include "Elements/KaroCurve.h"
#include "Elements/KaroEdge.h"
#include "Elements/KaroElement.h"
#include "Elements/KaroHandle.h"
#include "Elements/KaroJoin.h"
#include "Elements/KaroObject.h"
#include "Zone/KaroZone.h"



struct KaroSubLayer{
  NATree chunks;
  NABool active;
};

void karo_DestructSubLayer(KaroSubLayer* subLayer);
NA_RUNTIME_TYPE(KaroSubLayer, karo_DestructSubLayer, NA_TRUE);




KARO_DEF KaroSubLayer* karoCreateSubLayer(NABool active) {
  KaroSubLayer* subLayer = naCreate(KaroSubLayer);
  naInitTree(&subLayer->chunks, karoGetChunkTreeConfiguration());
  subLayer->active = active;
  return subLayer;
}



void karoCopyChunk(const void* dstdata, NAPos dstOrigin, const void* srcdata, NAPos srcOrigin, NASize size, NAPos totalshift);

NA_DEF void karoInitQuadTreeCopyShifted(NATree* newtree, const NATree* duptree, NAPos shift) {
  double x1bound;
  double y1bound;
  double x2bound;
  double y2bound;
  NARect rect0;
  NARect rect1;
  NARect rect2;
  NARect rect3;
  NATreeIterator newiter;
  NATreeIterator iter;

  newtree = naInitTree(newtree, karoGetChunkTreeConfiguration());
  if(naIsTreeEmpty(duptree)) {return;}

  // Create four rects which denote the rects in the new shifted tree which
  // are aligned to a leaflength.
  x1bound = naMod(shift.x, KARO_CHUNKSIZE);
  y1bound = naMod(shift.y, KARO_CHUNKSIZE);
  x2bound = KARO_CHUNKSIZE - x1bound;
  y2bound = KARO_CHUNKSIZE - y1bound;
  rect0 = naMakeRectE(naMakePos(shift.x, shift.y), naMakeSizeE(x2bound, y2bound));
  rect1 = naMakeRectE(naMakePos(shift.x + x2bound, shift.y), naMakeSizeE(x1bound, y2bound));
  rect2 = naMakeRectE(naMakePos(shift.x, shift.y + y2bound), naMakeSizeE(x2bound, y1bound));
  rect3 = naMakeRectE(naMakePos(shift.x + x2bound, shift.y + y2bound), naMakeSizeE(x1bound, y1bound));

  newiter = naMakeTreeModifier(newtree);
  iter = naMakeTreeAccessor(duptree);
  NARect rect;
  rect.size = naMakeSize(KARO_CHUNKSIZE, KARO_CHUNKSIZE);

  while(naIterateTree(&iter, NA_NULL, NA_NULL)) {
    NAPos searchpos;
    void* newdata;
    const void* dupchunk = naGetTreeCurLeafConst(&iter);
    rect.pos = *((NAPos*)naGetTreeCurLeafKey(&iter));
    

    // We have a leaf with data. Now, we create all leafes in the new tree
    // containing the shifted leaf. There are max 4 new leaves.
    if(!naIsRectEmpty(rect0)) {
      searchpos = naMakePos(rect.pos.x + rect0.pos.x, rect.pos.y + rect0.pos.y);
      NABool found = naLocateTreeKey(&newiter, &searchpos, NA_FALSE); // todo this could be NA_TRUE
      if(!found) {naAddTreeKeyMutable(&newiter, &searchpos, NA_NULL, NA_FALSE);}
      newdata = naGetTreeCurLeafMutable(&newiter);
      karoCopyChunk(newdata, naMakePos(x1bound, y1bound), dupchunk, naMakePos(0, 0), rect0.size, shift);
    }
    if(!naIsRectEmpty(rect1)) {
      searchpos = naMakePos(rect.pos.x + rect1.pos.x, rect.pos.y + rect1.pos.y);
      NABool found = naLocateTreeKey(&newiter, &searchpos, NA_FALSE);
      if(!found) {naAddTreeKeyMutable(&newiter, &searchpos, NA_NULL, NA_FALSE);}
      newdata = naGetTreeCurLeafMutable(&newiter);
      karoCopyChunk(newdata, naMakePos(0, y1bound), dupchunk, naMakePos(x2bound, 0), rect1.size, shift);
    }
    if(!naIsRectEmpty(rect2)) {
      searchpos = naMakePos(rect.pos.x + rect2.pos.x, rect.pos.y + rect2.pos.y);
      NABool found = naLocateTreeKey(&newiter, &searchpos, NA_FALSE);
      if(!found) {naAddTreeKeyMutable(&newiter, &searchpos, NA_NULL, NA_FALSE);}
      newdata = naGetTreeCurLeafMutable(&newiter);
      karoCopyChunk(newdata, naMakePos(x1bound, 0), dupchunk, naMakePos(0, y2bound), rect2.size, shift);
    }
    if(!naIsRectEmpty(rect3)) {
      searchpos = naMakePos(rect.pos.x + rect3.pos.x, rect.pos.y + rect3.pos.y);
      NABool found = naLocateTreeKey(&newiter, &searchpos, NA_FALSE);
      if(!found) {naAddTreeKeyMutable(&newiter, &searchpos, NA_NULL, NA_FALSE);}
      newdata = naGetTreeCurLeafMutable(&newiter);
      karoCopyChunk(newdata, naMakePos(0, 0), dupchunk, naMakePos(x2bound, y2bound), rect3.size, shift);
    }
  }
  naClearTreeIterator(&iter);
  naClearTreeIterator(&newiter);

  // Now, all the data has been copied. Update the whole tree.
  naUpdateTree(newtree);
}



KaroSubLayer* karoCreateSubLayerShifted(KaroSubLayer* originalSubLayer, NAPos shift) {
  KaroSubLayer* subLayer = karoCreateSubLayer(NA_FALSE);
  
  shift = karoMakePosWithSubPos(shift);
  
  // First, copy all symbols to a shifted tree.
  karoInitQuadTreeCopyShifted(&subLayer->chunks, &originalSubLayer->chunks, shift);

  // Then, go through the original tree and create shifted copies of all joins.
  karoTick();
  NATreeIterator originalIter = naMakeTreeMutator(&originalSubLayer->chunks);
  while(naIterateTree(&originalIter, NA_NULL, NA_NULL)) {
    KaroChunk* originalchunk = naGetTreeCurLeafMutable(&originalIter);

    karoCreateChunkShiftedJoins(originalchunk, subLayer, shift);
  }
  naClearTreeIterator(&originalIter);

  // Then, go through the original tree and create shifted copies of all edges.
  karoTick();
  NATreeIterator originalIter2 = naMakeTreeMutator(&originalSubLayer->chunks);
  while(naIterateTree(&originalIter2, NA_NULL, NA_NULL)) {
    KaroChunk* originalchunk = naGetTreeCurLeafMutable(&originalIter2);

    karoCreateChunkShiftedEdges(originalchunk, subLayer);
  }
  naClearTreeIterator(&originalIter2);

  // Then, go through the new tree and invalidate all alternate objects.
  karoInvalidateSubLayerAlternateObjects(subLayer);
  
  return subLayer;
}



KARO_HDEF void karoChangeSubLayerListening(KaroSubLayer* subLayer, NABool start) {
  karoTick();
  NATreeIterator iter = naMakeTreeMutator(&subLayer->chunks);
  while(naIterateTree(&iter, NA_NULL, NA_NULL)) {
    KaroChunk* chunk = naGetTreeCurLeafMutable(&iter);

    karoChangeChunkListening(chunk, start);
  }
  naClearTreeIterator(&iter);
}



KARO_DEF NABool karoIsSubLayerActive(const KaroSubLayer* subLayer) {
  return subLayer->active;
}



KARO_HDEF void karoInvalidateSubLayerAlternateObjects(KaroSubLayer* subLayer) {
  karoTick();
  NATreeIterator iter = naMakeTreeMutator(&subLayer->chunks);
  while(naIterateTree(&iter, NA_NULL, NA_NULL)) {
    KaroChunk* chunk = naGetTreeCurLeafMutable(&iter);

    karoInvalidateChunkAlternateObjects(chunk);
  }
  naClearTreeIterator(&iter);
}



KARO_HDEF void karo_DestructSubLayer(KaroSubLayer* subLayer) {
  if(karoIsSubLayerActive(subLayer)) {
    karoChangeSubLayerListening(subLayer, NA_FALSE);
  }
  naClearTree(&subLayer->chunks);
}



KARO_DEF NABool karoIsSubLayerEmpty(const KaroSubLayer* subLayer) {
  return naIsTreeEmpty(&subLayer->chunks);
}



KARO_DEF const NATree* karoGetSubLayerChunksConst(const KaroSubLayer* subLayer) {
  return &subLayer->chunks;
}
KARO_DEF NATree* karoGetSubLayerChunksMutable(KaroSubLayer* subLayer) {
  return &subLayer->chunks;
}

KARO_DEF void karoRefSubLayer(KaroSubLayer* dstSubLayer, KaroSubLayer* srcSubLayer, NABool add) {
  #ifndef NDEBUG
    if(dstSubLayer == srcSubLayer)
      karoError("Do not use this function with the same subLayer!");
  #endif
  if(karoIsSubLayerActive(dstSubLayer)) {
    karoChangeSubLayerListening(srcSubLayer, add);
  }

  karoTick();
  NATreeIterator dstIiter = naMakeTreeModifier(&dstSubLayer->chunks);

  NATreeIterator srcIter = naMakeTreeAccessor(&srcSubLayer->chunks);
  while(naIterateTree(&srcIter, NA_NULL, NA_NULL)) {
    const KaroChunk* srcChunk = naGetTreeCurLeafConst(&srcIter);

    NAPos origin = *(NAPos*)naGetTreeCurLeafKey(&srcIter);
    NARecti64 chunkRecti = naMakeRecti64SE((int64)naRound(origin.x), (int64)naRound(origin.y), KARO_CHUNKSIZE, KARO_CHUNKSIZE);
    naAddTreeKeyMutable(&dstIiter, &origin, NA_NULL, NA_FALSE);
    KaroChunk* dstChunk = naGetTreeCurLeafMutable(&dstIiter);
    if(dstChunk) {
      karoRefChunkAllCellDatas(dstChunk, srcChunk, chunkRecti, add);
      karoRefChunkAllObjects(dstChunk, srcChunk, add);
      if(!add && karoIsChunkEmpty(dstChunk)) {naRemoveTreeCurLeaf(&dstIiter);}
      naUpdateTreeLeaf(&dstIiter);
    }
  }
  naClearTreeIterator(&srcIter);
//  // Update the whole tree.
//  naUpdateTree(&dstSubLayer->chunks);
  naClearTreeIterator(&dstIiter);
}



KARO_DEF void karoRefSubLayerConnectedObjects(KaroSubLayer* subLayer) {
  #ifndef NDEBUG
    if(karoIsSubLayerActive(subLayer))
      karoError("This function should not be used with active subLayers");
  #endif
  karoTick();
  NATreeIterator iter = naMakeTreeMutator(&subLayer->chunks);
  while(naIterateTree(&iter, NA_NULL, NA_NULL)) {
    KaroChunk* chunk = naGetTreeCurLeafMutable(&iter);

    karoRefChunkConnectedObjects(chunk, subLayer, NA_TRUE);
  }
  naClearTreeIterator(&iter);
  naUpdateTree(&subLayer->chunks);
}



KARO_DEF NARecti64 karoGetSubLayerContentRect(KaroSubLayer* subLayer) {
  if(!naIsTreeRootLeaf(&subLayer->chunks)) {
    const KaroChunkNode* rootnode = naGetPtrConst(naGetRootNodeContent(&subLayer->chunks));
    if(rootnode) {
      return karoGetChunkNodeBounds(rootnode);
    }
  }
  return naMakeRecti64Zero();
}



KARO_DEF void karoEraseSubLayerObjectsInRect(KaroSubLayer* content, KaroSubLayer* plus, KaroSubLayer* minus, NARect rect) {
  NAPos lowerLimit = rect.pos;
  NAPos upperLimit = naGetRectEnd(rect);
  
  KaroSubLayer* removedObjects = karoCreateSubLayer(NA_FALSE);
  KaroSubLayer* removedAddObjects = karoCreateSubLayer(NA_FALSE);
  KaroSubLayer* addedObjects = karoCreateSubLayer(NA_FALSE);

  karoTick();
  NATreeIterator iter = naMakeTreeMutator(&content->chunks);
  while(naIterateTree(&iter, &lowerLimit, &upperLimit)) {
    KaroChunk* chunk = naGetTreeCurLeafMutable(&iter);

    karoEraseChunkObjectsInRect(chunk, rect, addedObjects, removedObjects, minus);
  }
  naClearTreeIterator(&iter);

  NATreeIterator iter2 = naMakeTreeMutator(&plus->chunks);
  while(naIterateTree(&iter2, &lowerLimit, &upperLimit)) {
    KaroChunk* chunk = naGetTreeCurLeafMutable(&iter2);

    karoEraseChunkObjectsInRect(chunk, rect, addedObjects, removedAddObjects, NA_NULL);
  }
  naClearTreeIterator(&iter2);

  karoRefSubLayer(minus, removedObjects, NA_TRUE);
  karoRefSubLayer(plus, removedAddObjects, NA_FALSE);
  karoRefSubLayer(plus, addedObjects, NA_TRUE);
  naRelease(removedObjects);
  naRelease(removedAddObjects);
  naRelease(addedObjects);
}



// Adds or subs all elements within rect in the given subLayer to/from the
// selection subLayer.
KARO_DEF void karoSelectSubLayerInRect(KaroSubLayer* subLayer, NARect rect, KaroLayer* selectionlayer, NABool add, NABool recursive) {  

  NARecti64 rectInt = naMakeRecti64Combination(
    karoMakePosi64WithPosRound(rect.pos),
    karoMakePosi64WithPos(naMakePos(rect.pos.x + rect.size.width, rect.pos.y + rect.size.height)));

  NARect rectReal = karoMakeRectWithRecti64(rectInt);
  NAPos lowerLimit = karoMakePosWithPosi64(rectInt.pos);
  NAPos upperLimit = karoMakePosWithPosi64(naGetRecti64End(rectInt));
  
  NATreeIterator iter = naMakeTreeMutator(&subLayer->chunks);
  while(naIterateTree(&iter, &lowerLimit, &upperLimit)) {
    KaroChunk* chunk = naGetTreeCurLeafMutable(&iter);

    NAPos origin = *(NAPos*)naGetTreeCurLeafKey(&iter);
    NARecti64 chunkRecti = naMakeRecti64SE((int64)naRound(origin.x), (int64)naRound(origin.y), KARO_CHUNKSIZE, KARO_CHUNKSIZE);
    if(naIsRecti64Useful(rectInt)) {
      NARecti64 coverRectInt = naMakeRecti64Intersection(rectInt, chunkRecti);
      
      if(naIsRecti64Useful(coverRectInt)) {
        karoSelectChunkCellsInRect(chunk, chunkRecti, coverRectInt, selectionlayer, add);
      }
    }
  
    karoSelectChunkObjectsInRect(chunk, rectReal, selectionlayer, add, recursive);
  }
  naClearTreeIterator(&iter);
}



void karoPaintSubLayerObjectsInRect(KaroSubLayer* subLayer, NARect rect, KaroLineThickness thickness, KaroColorId colorId, KaroSubLayer* minusSubLayer, KaroSubLayer* plussubLayer, NABool paintthickness) {
  NAPos lowerLimit = rect.pos;
  NAPos upperLimit = naGetRectEnd(rect);

  karoTick();
  NATreeIterator iter = naMakeTreeMutator(&subLayer->chunks);
  while(naIterateTree(&iter, &lowerLimit, &upperLimit)) {
    KaroChunk* chunk = naGetTreeCurLeafMutable(&iter);

    NAPos origin = *(NAPos*)naGetTreeCurLeafKey(&iter);
    NARecti64 chunkRecti = naMakeRecti64SE(
      (int64)naRound(origin.x),
      (int64)naRound(origin.y),
      KARO_CHUNKSIZE,
      KARO_CHUNKSIZE);
    NARecti64 rectInt = karoMakeRecti64WithRect(rect);
    if(naIsRecti64Useful(rectInt)) {
      NARecti64 coverRectInt = naMakeRecti64Intersection(rectInt, chunkRecti);
      
      if(naIsRecti64Useful(coverRectInt)) {
        karoPaintChunkObjectsInRect(chunk, rect, thickness, colorId, minusSubLayer, plussubLayer, paintthickness);
      }
    }
  }
  naClearTreeIterator(&iter);
}



KARO_DEF KaroJoin* karoCreateSubLayerJoin(KaroSubLayer* subLayer, NAPos pos) {
  KaroJoin* join = karoCreateJoin(pos);

  // Add the new object
  karoRefSubLayerObject(subLayer, (KaroObject*)join, NA_TRUE);

  // After it has been referenced, we do not need to retain it anymore.
  naRelease(join);
  return join;
}



KARO_DEF KaroHandle* karoCreateSubLayerHandle(KaroSubLayer* subLayer, NAPos pos) {
  KaroHandle* handle = karoCreateHandle(pos);

  // Add the new object
  karoRefSubLayerObject(subLayer, (KaroObject*)handle, NA_TRUE);

  // After it has been referenced, we do not need to retain it anymore.
  naRelease(handle);
  return handle;
}



KARO_DEF KaroEdge* karoCreateSubLayerEdge(KaroSubLayer* subLayer, KaroJoin* join1, KaroJoin* join2, KaroColorId color, KaroLineThickness thickness, KaroArrowHead arrowHead1, KaroArrowHead arrowHead2, uint32 flags) {
  KaroEdge* edge = karoCreateEdge(join1, join2, color, thickness, arrowHead1, arrowHead2, flags);

  // Add the new object
  karoRefSubLayerObject(subLayer, (KaroObject*)edge, NA_TRUE);

  // After it has been referenced, we do not need to retain it anymore.
  naRelease(edge);
  return edge;
}



//KARO_DEF KaroCurve* karoCreateSubLayerCurve(KaroSubLayer* subLayer, KaroJoin* p1, KaroHandle* q1, KaroHandle* q2, KaroJoin* p2, KaroColorId color, KaroLineThickness thickness, int64 flags) {
//  KaroCurve* curve = karoCreateCurve(p1, q1, q2, p2, color, thickness, flags);
//
//  // Add the new object
//  karoRefSubLayerObject(subLayer, (KaroObject*)curve, NA_TRUE);
//
//  // After it has been referenced, we do not need to retain it anymore.
//  naRelease(curve);
//  return curve;
//}



KARO_DEF void karoDetermineSubLayerNearestElement(KaroSubLayer* subLayer, NAPos coords, double radius, KaroElement** elem, double* dist) {
  NAPos lowerLimit = naMakePos(coords.x - radius, coords.y - radius);
  NAPos upperLimit = naMakePos(coords.x + radius, coords.y + radius);

  NATreeIterator iter = naMakeTreeMutator(&subLayer->chunks);
  while(naIterateTree(&iter, &lowerLimit, &upperLimit)) {
    KaroChunk* chunk = naGetTreeCurLeafMutable(&iter);

    NAPos origin = *(NAPos*)naGetTreeCurLeafKey(&iter);
    NARecti64 chunkRecti = naMakeRecti64SE(
      (int64)naRound(origin.x),
      (int64)naRound(origin.y),
      KARO_CHUNKSIZE,
      KARO_CHUNKSIZE);
    karoDetermineChunkNearestElement(chunk, chunkRecti, coords, radius, elem, dist);
  }
  naClearTreeIterator(&iter);
}



KARO_DEF void karoRefSubLayerCellData(KaroSubLayer* subLayer, KaroCellData data, NAPosi64 pos, NABool add) {
  NA_UNUSED(add);
  
  #ifndef NDEBUG
    if(!add)
      karoError("Not add is not implemented");
  #endif
  
  // We find the correct chunk to put the cell data in.
  NATreeIterator iter = naMakeTreeModifier(&subLayer->chunks);

  NAPos searchpos = karoMakePosWithPosi64(pos);
  naAddTreeKeyConst(&iter, &searchpos, NA_NULL, NA_FALSE);
  KaroChunk* chunk = naGetTreeCurLeafMutable(&iter);
  
  NAPos origin = *(NAPos*)naGetTreeCurLeafKey(&iter);
  NARecti64 chunkRecti = naMakeRecti64SE(
    (int64)naRound(origin.x),
    (int64)naRound(origin.y),
    KARO_CHUNKSIZE,
    KARO_CHUNKSIZE);

  if(chunk) {
    // We have the chunk. Let's reference the object within.
    karoRefChunkCellData(chunk, pos, chunkRecti, data, NA_TRUE);
    karoRecomputeChunkCellBounds(chunk, chunkRecti);
    if(karoIsChunkEmpty(chunk)) {naRemoveTreeCurLeaf(&iter);}
    naUpdateTreeLeaf(&iter);
  } else {
    #ifndef NDEBUG
      karoError("Chunk not found");
    #endif
  }

  naClearTreeIterator(&iter);
}



KARO_DEF void karoRefSubLayerObject(KaroSubLayer* subLayer, KaroObject* obj, NABool add) {
  if(karoIsSubLayerActive(subLayer)) {
    if(add) {karoStartObjectListening(obj);}else{karoStopObjectListening(obj);}
  }
  
  NAStack chunkStack;
  naInitStack(&chunkStack, sizeof(NAPosi64), 0, 0);
  
  // We fill the stack with all chunk coords which the given object covers.
  karoFillObjectChunkStack(obj, &chunkStack, KARO_CHUNKEXPONENT);

  // We iterate through all coords and search for the chunk in the tree
  NATreeIterator iter = naMakeTreeModifier(&subLayer->chunks);
  NAStackIterator stackiter = naMakeStackAccessor(&chunkStack);
  while(naIterateStack(&stackiter)) {
    NAPosi64 coord = *(NAPosi64*)naGetStackCurConst(&stackiter);

    NAPos searchpos = karoMakePosWithPosi64(coord);
    naAddTreeKeyConst(&iter, &searchpos, NA_NULL, NA_FALSE);
    KaroChunk* chunk = naGetTreeCurLeafMutable(&iter);
    
    // We have the chunk. Let's reference the object within.
    karoRefChunkObject(chunk, obj, add);
    if(karoIsChunkEmpty(chunk)) {naRemoveTreeCurLeaf(&iter);}
    naUpdateTreeLeaf(&iter);
  }
  naClearTreeIterator(&iter);
  naClearStackIterator(&stackiter);

  naClearStack(&chunkStack);
}



KARO_DEF KaroObject* karoGetSubLayerObject(KaroSubLayer* subLayer, KaroObject* obj) {
  KaroObject* retobj = NA_NULL;
  NAPos pos = karoMakePosWithSubPos(karoGetElementAnchorPos(obj));
  NATreeIterator iter = naMakeTreeModifier(&subLayer->chunks);
  NABool chunkfound = naLocateTreeKey(&iter, &pos, NA_FALSE);
  if(chunkfound) {
    KaroChunk* chunk = naGetTreeCurLeafMutable(&iter);
    retobj = karoGetChunkObject(chunk, obj);
  }
  naClearTreeIterator(&iter);
  return retobj;
}



KARO_DEF NABool karoDoesSubLayerContainElement(KaroSubLayer* subLayer, const KaroObject* elem) {
  NABool retValue = NA_FALSE;
  NAPos elempos = karoMakePosWithSubPos(karoGetElementAnchorPos(elem));
  NATreeIterator iter = naMakeTreeMutator(&subLayer->chunks);
    NABool found = naLocateTreeKey(&iter, &elempos, NA_FALSE);
    if(found) {
      KaroChunk* chunk = naGetTreeCurLeafMutable(&iter);
      NAPos origin = *(NAPos*)naGetTreeCurLeafKey(&iter);
      NARecti64 chunkRecti = naMakeRecti64SE(
        (int64)naRound(origin.x),
        (int64)naRound(origin.y),
        KARO_CHUNKSIZE,
        KARO_CHUNKSIZE);
      retValue = karoDoesChunkContainElement(chunk, chunkRecti, elem);  
    }
  naClearTreeIterator(&iter);
  return retValue;
}



KARO_DEF NABool karoDoesSubLayerContainObject(KaroSubLayer* subLayer, const KaroObject* obj) {
  NABool retValue = NA_FALSE;
  #ifndef NDEBUG
    if(!karoIsElementObject(obj))
      karoError("You should not use this method with non-objects");
  #endif
  NAPos objpos = karoMakePosWithSubPos(karoGetElementAnchorPos(obj));
  KaroChunk* chunk = NA_NULL;
  
  NATreeIterator iter = naMakeTreeMutator(&subLayer->chunks);
    if(naLocateTreeKey(&iter, &objpos, NA_FALSE)) {
      chunk = naGetTreeCurLeafMutable(&iter);
    }
  naClearTreeIterator(&iter);

  if(chunk) {retValue = karoDoesChunkContainObject(chunk, obj);}
  return retValue;
}



KaroCellData karoGetSubLayerCellData(const KaroSubLayer* subLayer, NAPosi64 pos) {
  KaroCellData data;
  
  NATreeIterator iter = naMakeTreeAccessor(&subLayer->chunks);
    NAPos searchpos = karoMakePosWithPosi64(pos);
    if(naLocateTreeKey(&iter, &searchpos, NA_FALSE)) {
      const KaroChunk* chunk = naGetTreeCurLeafConst(&iter);
    
      if(chunk) {
        NAPos origin = *(NAPos*)naGetTreeCurLeafKey(&iter);
        NARecti64 chunkRecti = naMakeRecti64SE(
          (int64)naRound(origin.x),
          (int64)naRound(origin.y),
          KARO_CHUNKSIZE,
          KARO_CHUNKSIZE);
        data = karoGetChunkCellData(chunk, chunkRecti, pos);
      }else{
        karoInitCellData(&data);
      }
    }else{
      karoInitCellData(&data);
    }
  naClearTreeIterator(&iter);

  return data;
}



void karoDrawSubLayers(const KaroSubLayer* content, const KaroSubLayer* plus, const KaroSubLayer* minus, NARect* viewRect, KaroOutputContext* context, const KaroDocument* doc, NABool selection) {

  
  NAPos lowerLimit;
  NAPos upperLimit;
  NAPos* lowerLimitPtr = NA_NULL;
  NAPos* upperLimitPtr = NA_NULL;
  if(viewRect) {
    lowerLimit = viewRect->pos;
    upperLimit = naGetRectEnd(*viewRect);
    lowerLimitPtr = &lowerLimit;
    upperLimitPtr = &upperLimit;
  }

  if(selection) {
    NATreeIterator minusiter = naMakeTreeAccessor(&minus->chunks);
    karoSetOutputContextMaskColorId(context, KARO_COLOR_TRANSPARENT);
    karoSetOutputContextStrokeColorId(context, KARO_COLOR_SELECT_STROKE);
    karoSetOutputContextFillColorId(context, KARO_COLOR_SELECT_STROKE);
    
    // Go through the content and draw it masked by minus.
    NATreeIterator conIter = naMakeTreeAccessor(&content->chunks);
    while(naIterateTree(&conIter, lowerLimitPtr, upperLimitPtr)) {
      const KaroChunk* conChunk = naGetTreeCurLeafConst(&conIter);

      NAPos origin = *(NAPos*)naGetTreeCurLeafKey(&conIter);
      NARecti64 chunkRecti = naMakeRecti64SE(
        (int64)naRound(origin.x),
        (int64)naRound(origin.y),
        KARO_CHUNKSIZE,
        KARO_CHUNKSIZE);
      NAPos searchpos = *(NAPos*)naGetTreeCurLeafKey(&conIter);
      NABool minusfound = naLocateTreeKey(&minusiter, &searchpos, NA_FALSE);
      const KaroChunk* minusChunk = minusfound ? naGetTreeCurLeafConst(&minusiter) : NA_NULL;
      karoDrawChunkSelection(conChunk, minusChunk, context, doc, chunkRecti, selection);
    }
    naClearTreeIterator(&conIter);
    naClearTreeIterator(&minusiter); 
    
    // Go through the plus and draw it unrestricted.
    NATreeIterator plusIter = naMakeTreeAccessor(&plus->chunks);
    while(naIterateTree(&plusIter, lowerLimitPtr, upperLimitPtr)) {
      const KaroChunk* plusChunk = naGetTreeCurLeafConst(&plusIter);

      NAPos origin = *(NAPos*)naGetTreeCurLeafKey(&plusIter);
      NARecti64 chunkRecti = naMakeRecti64SE(
        (int64)naRound(origin.x),
        (int64)naRound(origin.y),
        KARO_CHUNKSIZE,
        KARO_CHUNKSIZE);
      karoDrawChunkAdd(plusChunk, context, doc, chunkRecti, selection);
    }
    naClearTreeIterator(&plusIter);
  }else{
    NATreeIterator plusIter = naMakeTreeAccessor(&plus->chunks);
    NATreeIterator minusiter = naMakeTreeAccessor(&minus->chunks);

    // Go through the content and draw it masked by minus and plus.
    NATreeIterator conIter = naMakeTreeAccessor(&content->chunks);
    while(naIterateTree(&conIter, lowerLimitPtr, upperLimitPtr)) {
      const KaroChunk* conChunk = naGetTreeCurLeafConst(&conIter);

      NAPos origin = *(NAPos*)naGetTreeCurLeafKey(&conIter);
      NARecti64 chunkRecti = naMakeRecti64SE(
        (int64)naRound(origin.x),
        (int64)naRound(origin.y),
        KARO_CHUNKSIZE,
        KARO_CHUNKSIZE);
      NAPos searchpos = *(NAPos*)naGetTreeCurLeafKey(&conIter);
      NABool plusfound = naLocateTreeKey(&plusIter, &searchpos, NA_FALSE);
      NABool minusfound = naLocateTreeKey(&minusiter, &searchpos, NA_FALSE);
      const KaroChunk* plusChunk = plusfound ? naGetTreeCurLeafConst(&plusIter) : NA_NULL;
      const KaroChunk* minusChunk = minusfound ? naGetTreeCurLeafConst(&minusiter) : NA_NULL;
      karoDrawChunkContent(conChunk, plusChunk, minusChunk, context, doc, chunkRecti, selection);
    }
    naClearTreeIterator(&conIter);
    naClearTreeIterator(&minusiter);
    naClearTreeIterator(&plusIter);

    // Go through the plus and draw it unrestricted.
    karoSetOutputContextMaskColorId(context, KARO_COLOR_ADD_MASK);    
    NATreeIterator plusIter2 = naMakeTreeAccessor(&plus->chunks);
    while(naIterateTree(&plusIter2, lowerLimitPtr, upperLimitPtr)) {
      const KaroChunk* plusChunk = naGetTreeCurLeafConst(&plusIter2);

      NAPos origin = *(NAPos*)naGetTreeCurLeafKey(&plusIter2);
      NARecti64 chunkRecti = naMakeRecti64SE(
        (int64)naRound(origin.x),
        (int64)naRound(origin.y),
        KARO_CHUNKSIZE,
        KARO_CHUNKSIZE);
      karoDrawChunkAdd(plusChunk, context, doc, chunkRecti, selection);
    }
    naClearTreeIterator(&plusIter2);
  }
}



KARO_DEF void karoCombineSubLayers(KaroSubLayer* minus, const KaroSubLayer* plus, const KaroSubLayer* content) {
  NATreeIterator conIter  = naMakeTreeAccessor(&content->chunks);
  NATreeIterator plusIter = naMakeTreeAccessor(&plus->chunks);
  while(naIterateTree(&plusIter, NA_NULL, NA_NULL)) {
    const KaroChunk* plusChunk = naGetTreeCurLeafConst(&plusIter);

    NAPos origin = *(NAPos*)naGetTreeCurLeafKey(&plusIter);
    NARecti64 chunkRecti = naMakeRecti64SE(
      (int64)naRound(origin.x),
      (int64)naRound(origin.y),
      KARO_CHUNKSIZE,
      KARO_CHUNKSIZE);
    NAPos searchpos = *(NAPos*)naGetTreeCurLeafKey(&plusIter);
    if(naLocateTreeKey(&conIter, &searchpos, NA_FALSE)) {
      const KaroChunk* contentchunk = naGetTreeCurLeafConst(&conIter);
      if(contentchunk) {
        karoFillChunkCellDataWhereContentReplaced(minus, plusChunk, contentchunk, chunkRecti);
      }
    }
  }
  naClearTreeIterator(&plusIter);
  naClearTreeIterator(&conIter); 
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
