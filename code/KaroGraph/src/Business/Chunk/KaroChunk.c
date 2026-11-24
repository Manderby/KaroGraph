
#include "KaroChunkII.h"

#include "NAStruct/NABuffer.h"
#include "NAMath/NACoord.h"
#include "NAStruct/NAList.h"
#include "NAUtility/NAString.h"
#include "NAStruct/NATree.h"
#include "NAMath/NAVectorAlgebra.h"

#include "../../Data/Assets/KaroAsset.h"
#include "../../Presentation/OutputContexts/KaroOutputContext.h"
#include "../../Presentation/KaroUIManager.h"
#include "../Elements/KaroCell.h"
#include "../Elements/KaroEdge.h"
#include "../Elements/KaroElement.h"
#include "../Elements/KaroJoin.h"
#include "../Elements/KaroObject.h"
#include "../KaroCanvas.h"
#include "../KaroDocument.h"
#include "../KaroLayer.h"
#include "../KaroSubLayer.h"
#include "../KaroSymbolData.h"
#include "KaroCellData.h"
#include "KaroChunkNode.h"



KaroChunk* karo_emptyChunk;
NATreeConfiguration* karo_chunkTreeConfiguration;

struct KaroChunk{
  KaroChunkNode node;
  KaroCellData* cells;
  NAList objects;
  #ifndef NDEBUG
    NARecti64 chunkRect;
  #endif
};


const KaroChunkNode* karoGetChunkNode(const KaroChunk* chunk) {
  return &chunk->node;
}
const KaroCellData* karoGetChunkCells(const KaroChunk* chunk) {
  return chunk->cells;
}
const NAList* karoGetChunkObjects(const KaroChunk* chunk) {
  return &chunk->objects;
}

KaroChunkNode* karoGetChunkNodeMutable(KaroChunk* chunk) {
  return &chunk->node;
}
KaroCellData* karoGetChunkCellsMutable(KaroChunk* chunk) {
  return chunk->cells;
}
void karoSetChunkCellsMutable(KaroChunk* chunk, KaroCellData* cellData) {
  chunk->cells = cellData;
}
NAList* karoGetChunkObjectsMutable(KaroChunk* chunk) {
  return &chunk->objects;
}


// /////////////////////////
// Common methods
// /////////////////////////

KARO_DEF void karoStartupChunk(int64 chunkSize) {
  karo_emptyChunk = naAlloc(KaroChunk);
  karoInitChunkNode(&karo_emptyChunk->node);
  naInitList(&karo_emptyChunk->objects);
  karoAllocChunkCellData(karo_emptyChunk, naMakeSizei64(chunkSize, chunkSize));
  
  karo_chunkTreeConfiguration = naCreateTreeConfiguration(NA_TREE_QUADTREE | NA_TREE_KEY_DOUBLE | NA_TREE_ROOT_NO_LEAF);
  naSetTreeConfigurationLeafCallbacks(karo_chunkTreeConfiguration, karoAllocChunk, karoDeallocChunk/*, karoCopyChunkData*/);
  naSetTreeConfigurationNodeCallbacks(karo_chunkTreeConfiguration, karoAllocChunkNode, karoDeallocChunkNode, karoChildChanged);
  naSetTreeConfigurationBaseLeafExponent(karo_chunkTreeConfiguration, KARO_CHUNKEXPONENT);
}



KARO_DEF void karoShutdownChunk() {
  #ifndef NDEBUG
    if(!naIsListEmpty(&karo_emptyChunk->objects))
      karoError("Object list not empty");
  #endif
  naClearList(&karo_emptyChunk->objects, NA_NULL);
  naFree(karo_emptyChunk->cells);
  naFree(karo_emptyChunk);

  naRelease(karo_chunkTreeConfiguration);
}



KARO_DEF NATreeConfiguration* karoGetChunkTreeConfiguration() {
  return karo_chunkTreeConfiguration;
}




// /////////////////////////
// Chunk
// /////////////////////////


// QuadTree callback
KARO_HDEF NAPtr karoAllocChunk(const void* key, NAPtr content) {
  NA_UNUSED(content);
  
  KaroChunk* chunk = naAlloc(KaroChunk);

  chunk->cells = karo_emptyChunk->cells;
  karoInitChunkNode(&chunk->node);
  naInitList(&chunk->objects);
  #ifndef NDEBUG
    chunk->chunkRect.pos = karoMakePosi64WithPos(*(NAPos*)key);
    chunk->chunkRect.size = naMakeSizei64(KARO_CHUNKSIZE, KARO_CHUNKSIZE);
  #else
    NA_UNUSED(key);
  #endif
  
  return naMakePtrWithDataMutable(chunk);
}



// QuadTree callback
KARO_HDEF void karoDeallocChunk(NAPtr leafData) {
  KaroChunk* chunk = (KaroChunk*)naGetPtrMutable(leafData);

  karoDeallocChunkCellData(chunk);
  naClearList(&chunk->objects, (NAMutator)naRelease);

  naFree(chunk);
}



KARO_DEF NABool karoIsChunkEmpty(const KaroChunk* chunk) {
  return (!karoHasChunkCellData(chunk) && naIsListEmpty(&chunk->objects));
}



KARO_DEF void karoSelectChunkCellsInRect(KaroChunk* chunk, NARecti64 chunkRect, NARecti64 coverRect, KaroLayer* selectlayer, NABool add) {
  #ifndef NDEBUG
    if(!naEqualRecti64(chunkRect, chunk->chunkRect))
      karoError("chunk rect does not match");
    if(!naEqualRecti64(chunkRect, chunk->chunkRect))
      karoError("chunk rect does not match");
    if(chunkRect.size.width != KARO_CHUNKSIZE || chunkRect.size.height != KARO_CHUNKSIZE)
      karoError("chunk size is bad.");
    if(!naIsRecti64Useful(coverRect))
      karoError("cover rect is not useful.");
    if(!naContainsRecti64Rect(chunkRect, coverRect))
      karoError("cover rect not contained in chunk.");
  #endif
  
  // Go through the array of symbols
  if(karoHasChunkCellData(chunk)) {
    coverRect.pos.x -= chunkRect.pos.x;
    coverRect.pos.y -= chunkRect.pos.y;
    for(int64 y = coverRect.pos.y; y < naGetRecti64EndY(coverRect); y++) {
      for(int64 x = coverRect.pos.x; x < naGetRecti64EndX(coverRect); x++) {
        NAPosi64 pos = naMakePosi64(chunkRect.pos.x + x, chunkRect.pos.y + y);
        // todo speedup
        KaroCellData data = karoGetChunkCellData(chunk, chunkRect, pos);
        if(data.symbolId) {
          karoRefLayerCellData(selectlayer, data, pos, add);
        }
      }
    }
  }
}



KARO_DEF void karoSelectChunkObjectsInRect(KaroChunk* chunk, NARect selectrect, KaroLayer* selection, NABool add, NABool recursive) {
  NAListIterator iter = naMakeListMutator(&chunk->objects);
  while(naIterateList(&iter)) {
    KaroElement* elem = naGetListCurMutable(&iter);

    if(karoGetElementType(elem) == KARO_ELEMENT_EDGE && karoIsObjectContainedInRect(elem, selectrect)) {
      karoSelectObject(elem, selection, selectrect, add, recursive);
    }
  }
  naClearListIterator(&iter);
}



KARO_DEF void karoDetermineChunkNearestElement(KaroChunk* chunk, NARecti64 chunkRect, NAPos coords, double radius, KaroElement** elem, double* dist) {
  #ifndef NDEBUG
    if(!naEqualRecti64(chunkRect, chunk->chunkRect))
      karoError("chunk rect does not match");
  #endif

  NAListIterator iter = naMakeListMutator(&chunk->objects);
  while(naIterateList(&iter)) {
    KaroObject* obj = naGetListCurMutable(&iter);

    if(*elem && karoGetElementType(*elem) == KARO_ELEMENT_JOIN && karoGetElementType(obj) != KARO_ELEMENT_JOIN) {continue;}
    double curdist = karoGetObjectDistance(obj, coords);
    if((curdist < radius) && (curdist < *dist)) {
      *dist = curdist;
      if(*elem) {naRelease(*elem);}
      *elem = naRetain(obj);
    }
  }
  naClearListIterator(&iter);
  
  // If we haven't found an object, we return a cell if we find one which is
  // not empty.
  NAPosi64 coordsint = karoMakePosi64WithPosRound(coords);
  if(!(*elem) && karoHasChunkCellData(chunk) && naContainsRecti64Point(chunkRect, coordsint)) {
    coordsint.x -= (chunkRect.pos.x);
    coordsint.y -= (chunkRect.pos.y);
    KaroSymbolId symbolId = chunk->cells[coordsint.y * chunkRect.size.height + coordsint.x].symbolId;
    if(symbolId) {
      KaroColorId  colorId = chunk->cells[coordsint.y * chunkRect.size.height + coordsint.x].colorId;
      NASize posdist = naSubPosPos(coords, karoMakePosWithPosi64(coordsint));
      *dist = naSqrt(posdist.width * posdist.width + posdist.height * posdist.height);
      KaroCellData data = {symbolId, colorId};
      *elem = (KaroElement*)karoCreateCell(naMakePos((double)(coordsint.x + chunkRect.pos.x), (double)(coordsint.y + chunkRect.pos.y)), data);
    }
  }
}



KARO_DEF void karoCreateChunkShiftedJoins(KaroChunk* chunk, KaroSubLayer* subLayer, NAPos shift) {
  NAListIterator iter = naMakeListMutator(&chunk->objects);
  while(naIterateList(&iter)) {
    KaroObject* obj = naGetListCurMutable(&iter);

    if((karoGetElementType(obj) == KARO_ELEMENT_JOIN) && karoTickElement(obj)) {
      #ifndef NDEBUG
        if(karoGetElementAlternative(obj))
          karoError("Join has already an alternative set.");
      #endif
      NAPos joinpos = karoGetJoinAnchorPos((KaroJoin*)obj);

      joinpos = naMakePos(naRound(joinpos.x) + shift.x, naRound(joinpos.y) + shift.y);
      if(NA_TRUE) {
        joinpos = karoMakePosWithSubPos(joinpos);
      }

      KaroJoin* newjoin = karoCreateSubLayerJoin(subLayer, joinpos);

      karoSetElementAlternative(obj, (KaroObject*)newjoin);
    }
  }
  naClearListIterator(&iter);
}



KARO_DEF void karoCreateChunkShiftedEdges(KaroChunk* chunk, KaroSubLayer* subLayer) {
  NAListIterator iter = naMakeListMutator(&chunk->objects);
  while(naIterateList(&iter)) {
    KaroObject* obj = naGetListCurMutable(&iter);

    if((karoGetElementType(obj) == KARO_ELEMENT_EDGE) && karoTickElement(obj)) {
      #ifndef NDEBUG
        if(karoGetElementAlternative(obj))
          karoError("Edge has already an alternative set.");
      #endif
      KaroEdge* edge = (KaroEdge*)obj;
      KaroJoin* edgejoin1;
      KaroJoin* edgejoin2;
      karoGetEdgeMainJoinsMutable(edge, &edgejoin1, &edgejoin2);
      
      KaroJoin* newedgejoin1 = (KaroJoin*)karoGetElementAlternative((KaroObject*)edgejoin1);
      if(!newedgejoin1) {
        newedgejoin1 = edgejoin1;
//        newedgejoin1 = karoCreateSubLayerJoin(subLayer, karoGetJoinAnchorPos(edgejoin1));
//        karoSetElementAlternative((KaroObject*)edgejoin1, (KaroObject*)newedgejoin1);
      }
      KaroJoin* newedgejoin2 = (KaroJoin*)karoGetElementAlternative((KaroObject*)edgejoin2);
      if(!newedgejoin2) {
        newedgejoin2 = edgejoin2;
//        newedgejoin2 = karoCreateSubLayerJoin(subLayer, karoGetJoinAnchorPos(edgejoin2));
//        karoSetElementAlternative((KaroObject*)edgejoin2, (KaroObject*)newedgejoin2);
      }
      
      KaroEdge* newedge = karoCreateSubLayerEdge(subLayer, newedgejoin1, newedgejoin2, karoGetEdgeColor(edge), karoGetLineThickness(edge), karoGetEdgeArrowHead1(edge), karoGetEdgeArrowHead2(edge), karoGetEdgeFlags(edge));

      karoSetElementAlternative(obj, (KaroObject*)newedge);
    }
  }
  naClearListIterator(&iter);
}



KARO_DEF void karoInvalidateChunkAlternateObjects(KaroChunk* chunk) {
  NAListIterator iter = naMakeListMutator(&chunk->objects);
  while(naIterateList(&iter)) {
    KaroObject* obj = naGetListCurMutable(&iter);

    if(karoTickElement(obj)) {
//      #ifndef NDEBUG
//        if(!karoGetElementAlternative(obj))
//          karoError("karoInvalidateChunkAlternateObjects", "Object has no alternative set.");
//      #endif
      karoSetElementAlternative(obj, NA_NULL);
    }
  }
  naClearListIterator(&iter);
}



NAString* naGetChunkDataBase64(const KaroChunk* chunk, int64 chunkLength) {
  #ifndef NDEBUG
    if(chunk->chunkRect.size.width != chunkLength)
      karoError("chunk size does not match");
  #endif

  if(karoHasChunkCellData(chunk)) {
    NABuffer* buffer = naCreateBuffer(NA_FALSE);
    NABufferIterator iter = naMakeBufferModifier(buffer);
    for(int64 i = 0; i < chunkLength * chunkLength; ++i) {
      naWriteBufferu8(&iter, chunk->cells[i].symbolId);
    }
    naClearBufferIterator(&iter);
    
    naFixBufferRange(buffer);
    NAString* retString = naNewStringWithBufferBase64Encoded(buffer, NA_FALSE);
    naRelease(buffer);
    return retString;
  }else{
    return naNewString();
  }
}



NAString* naGetChunkColorBase64(const KaroChunk* chunk, int64 chunkLength) {
  #ifndef NDEBUG
    if(chunk->chunkRect.size.width != chunkLength)
      karoError("chunk size does not match");
  #endif

  if(karoHasChunkCellData(chunk)) {
    NABuffer* buffer = naCreateBuffer(NA_FALSE);
    NABufferIterator iter = naMakeBufferModifier(buffer);
    for(int64 i = 0; i < chunkLength * chunkLength; ++i) {
      naWriteBufferu8(&iter, (uint8)chunk->cells[i].colorId);
    }
    naClearBufferIterator(&iter);
    naFixBufferRange(buffer);

    NAString* retString = naNewStringWithBufferBase64Encoded(buffer, NA_FALSE);
    naRelease(buffer);
    return retString;
  }else{
    return naNewString();
  }
}







void karoDrawChunkContent(const KaroChunk* conChunk, const KaroChunk* addChunk, const KaroChunk* subChunk, KaroOutputContext* context, const KaroDocument* doc, NARecti64 chunkRect, NABool selection) {  

  #ifndef NDEBUG
    if(!conChunk)
      karoCrash("Content is Null");
    if(conChunk && !naEqualRecti64(chunkRect, conChunk->chunkRect))
      karoError("content chunk rect does not match");
    if(addChunk && !naEqualRecti64(chunkRect, addChunk->chunkRect))
      karoError("add chunk rect does not match");
    if(subChunk && !naEqualRecti64(chunkRect, subChunk->chunkRect))
      karoError("sub chunk rect does not match");
  #endif

  NASize hakaSize = karoGetOutputContextHakaSize(context);

//  if(!karoIsChunkEmpty(conChunk)) {
//    karoSetOutputContextFillColorId(context, KARO_COLOR_START);
//    karoDrawHakaRect(context, naMakeBounds4(naGetRectiEndY(chunkRect), naGetRectiEndX(chunkRect), chunkRect.pos.y, chunkRect.pos.x));
//  }

  karoSetOutputContextSilhouette(context, selection ? 3. : 0.);

  if(!addChunk) {addChunk = karo_emptyChunk;}
  if(!subChunk) {subChunk = karo_emptyChunk;}

  NAListIterator iter = naMakeListAccessor(&conChunk->objects);
  while(naIterateList(&iter)) {
    const KaroObject* obj = naGetListCurConst(&iter);

    if(karoTickElement(obj)) {
      if(karoDoesChunkContainObject(addChunk, obj) || karoDoesChunkContainObject(subChunk, obj)) {
        karoSetOutputContextMaskColorId(context, KARO_COLOR_SUB_MASK);
      }else{
        karoSetOutputContextMaskColorId(context, KARO_COLOR_TRANSPARENT);
      }
      karoDrawElement(obj, context, selection);
    }
  }
  naClearListIterator(&iter);

  KaroCellData* dataPtr = conChunk->cells;
  KaroCellData* addPtr = addChunk->cells;
  KaroCellData* subPtr = subChunk->cells;

  for(int64 y = 0; y < chunkRect.size.height; ++y) {
    for(int64 x = 0; x < chunkRect.size.width; ++x) {
      if(dataPtr->symbolId) {
        const KaroSymbolData* symbolData;
        NAPos shift;
        if(dataPtr->symbolId < 128) {
          symbolData = karoGetFontSymbolData((NAUTF8Char)dataPtr->symbolId);
//          if((karoGetOutputContextDrawTarget(context) == KARO_DRAW_TARGET_OPENGL) || (karoGetOutputContextDrawTarget(context) == KARO_DRAW_TARGET_METAL)) {
//            shift.x = -(1./18);
//            shift.y = -(1./18);
//          }else{
//            shift.x = -.5;
//            shift.y = -.5;
//          }
          shift.x = 0;
          shift.y = 0;
        }else{
          symbolData = karoGetDocumentSymbolDataConst(doc, dataPtr->symbolId - 128);
          shift.x = 0;
          shift.y = 0;
        }
        NAPos translatePos = karoConvertHakaToPointPos(hakaSize, naMakePos(chunkRect.pos.x + x + (shift.x), chunkRect.pos.y + y + (shift.y)));
        if(addPtr->symbolId || subPtr->symbolId) {
          karoSetOutputContextMaskColorId(context, KARO_COLOR_SUB_MASK);
        }else{
          karoSetOutputContextMaskColorId(context, KARO_COLOR_TRANSPARENT);
        }
        karoStartOutputContextGroup(context, translatePos, 0., naMakeSizeE(1., 1.));
          karoSetOutputContextForegroundColorId(context, dataPtr->colorId);
          if(dataPtr->symbolId < 128) {
            karoSetOutputContextStrokeColorId(context, karoGetOutputContextComputedForegroundColor(context,dataPtr->colorId));
            karoSetOutputContextFillColorId(context, karoGetOutputContextComputedForegroundColor(context, dataPtr->colorId));
            karoDrawSymbolData(symbolData, context, NA_TRUE);
          }else{
            karoDrawSymbolData(symbolData, context, NA_FALSE);
          }

        karoEndOutputContextGroup(context);
      }
      dataPtr++;
      addPtr++;
      subPtr++;
    }
  }
}



void karoDrawChunkSelection(const KaroChunk* conChunk, const KaroChunk* subChunk, KaroOutputContext* context, const KaroDocument* doc, NARecti64 chunkRect, NABool selection) {  

  #ifndef NDEBUG
    if(!conChunk)
      karoCrash("conChunk is Null");
    if(conChunk && !naEqualRecti64(chunkRect, conChunk->chunkRect))
      karoError("content chunk rect does not match");
    if(subChunk && !naEqualRecti64(chunkRect, subChunk->chunkRect))
      karoError("sub chunk rect does not match");
  #endif

  NASize hakaSize = karoGetOutputContextHakaSize(context);

  karoSetOutputContextSilhouette(context, selection ? 3. : 0.);

  if(!subChunk) {subChunk = karo_emptyChunk;}

  NAListIterator iter = naMakeListAccessor(&conChunk->objects);
  while(naIterateList(&iter)) {
    const KaroObject* obj = naGetListCurConst(&iter);

    if(karoTickElement(obj)) {
      if(!karoDoesChunkContainObject(subChunk, obj)) {
        karoDrawElement(obj, context, selection);
      }
    }
  }
  naClearListIterator(&iter);
  
  KaroCellData* dataPtr = conChunk->cells;
  KaroCellData* subPtr = subChunk->cells;

  for(int64 y = 0; y < chunkRect.size.height; y++) {
    for(int64 x = 0; x < chunkRect.size.width; x++) {
      if(dataPtr->symbolId) {
        const KaroSymbolData* symbolData;
        NAPos shift;
        NABool isASCII;
        if(dataPtr->symbolId < 128) {
          symbolData = karoGetFontSymbolData((NAUTF8Char)dataPtr->symbolId);
//          shift.x = -(1./18);
//          shift.y = -(1./18);
          shift.x = 0;
          shift.y = 0;
          isASCII = NA_TRUE;
        }else{
          symbolData = karoGetDocumentSymbolDataConst(doc, dataPtr->symbolId - 128);
          shift.x = 0;
          shift.y = 0;
          isASCII = NA_FALSE;
        }
        NAPos translatePos = karoConvertHakaToPointPos(hakaSize, naMakePos(chunkRect.pos.x + x + (shift.x), chunkRect.pos.y + y + (shift.y)));
        if(!subPtr->symbolId) {
          karoStartOutputContextGroup(context, translatePos, 0., naMakeSizeE(1., 1.));
            karoSetOutputContextForegroundColorId(context, (KaroColorId)dataPtr->colorId);
            karoDrawSymbolData(symbolData, context, isASCII);
          karoEndOutputContextGroup(context);
        }
      }
      dataPtr++;
      subPtr++;
    }
  }
}



void karoDrawChunkAdd(const KaroChunk* addChunk, KaroOutputContext* context, const KaroDocument* doc, NARecti64 chunkRect, NABool selection) {  

  #ifndef NDEBUG
    if(!addChunk)
      karoCrash("add chunk is null");
    if(!naEqualRecti64(chunkRect, addChunk->chunkRect))
      karoError("add chunk rect does not match");
  #endif

  NASize hakaSize = karoGetOutputContextHakaSize(context);

//  if(!karoIsChunkEmpty(addChunk)) {
//    karoSetOutputContextFillColorId(context, KARO_COLOR_START);
//    karoDrawRect(context, naMakeBounds4(chunkRect.pos.y, naGetRectiEndX(chunkRect), naGetRectiEndY(chunkRect), chunkRect.pos.x));
//  }

  karoSetOutputContextSilhouette(context, selection ? 3. : 0.);

  NAListIterator iter = naMakeListAccessor(&addChunk->objects);
  while(naIterateList(&iter)) {
    const KaroObject* obj = naGetListCurConst(&iter);

    if(karoTickElement(obj)) {
      karoDrawElement(obj, context, selection);
    }
  }
  naClearListIterator(&iter);

  KaroCellData* dataPtr = addChunk->cells;

  for(int64 y = 0; y < chunkRect.size.height; y++) {
    for(int64 x = 0; x < chunkRect.size.width; x++) {
      if(dataPtr->symbolId) {
        const KaroSymbolData* symbolData;
        NAPos shift;
        NABool isASCII;
        if(dataPtr->symbolId < 128) {
          symbolData = karoGetFontSymbolData((NAUTF8Char)dataPtr->symbolId);
//          shift.x = -(1./18);
//          shift.y = -(1./18);
          shift.x = 0;
          shift.y = 0;
          isASCII = NA_TRUE;
        }else{
          symbolData = karoGetDocumentSymbolDataConst(doc, dataPtr->symbolId - 128);
          shift.x = 0;
          shift.y = 0;
          isASCII = NA_FALSE;
        }
        NAPos translatePos = karoConvertHakaToPointPos(hakaSize, naMakePos(chunkRect.pos.x + x + (shift.x), chunkRect.pos.y + y + (shift.y)));
        karoStartOutputContextGroup(context, translatePos, 0., naMakeSizeE(1., 1.));
          karoSetOutputContextForegroundColorId(context, dataPtr->colorId);
          karoDrawSymbolData(symbolData, context, isASCII);
        karoEndOutputContextGroup(context);
      }
      dataPtr++;
    }
  }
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
