
#include "NAUtility/NAMemory.h"

#include "../../Application/KaroMath.h"
#include "../KaroSubLayer.h"
#include "KaroCellData.h"
#include "KaroChunkII.h"
#include "KaroChunkNode.h"



KARO_HDEF NABool karoHasChunkCellData(const KaroChunk* chunk) {
  return (karoGetChunkCells(chunk) != karoGetChunkCells(karo_emptyChunk));
}



KARO_HDEF void karoAllocChunkCellData(KaroChunk* chunk, NASizei64 chunkSize) {
  size_t totalSize = naGetSizei64IndexCount(chunkSize) * sizeof(KaroCellData);
  karoSetChunkCellsMutable(chunk, naMalloc(totalSize));
  naZeron(karoGetChunkCellsMutable(chunk), totalSize);
}



KARO_HDEF void karoDeallocChunkCellData(KaroChunk* chunk) {
  if(karoHasChunkCellData(chunk)) {
    naFree(karoGetChunkCellsMutable(chunk));
    karoSetChunkCellsMutable(chunk, karoGetChunkCellsMutable(karo_emptyChunk));
  }
}



void karoCopyChunk(const void* dstdata, NAPos dstOrigin, const void* srcdata, NAPos srcOrigin, NASize size, NAPos totalshift) {
  NA_UNUSED(totalshift);
  KaroChunk* dstChunk = (KaroChunk*)dstdata;
  KaroChunk* srcChunk = (KaroChunk*)srcdata;

  NASizei64 intLeafSize = naMakeSizei64(KARO_CHUNKSIZE, KARO_CHUNKSIZE);

  if(karoHasChunkCellData(srcChunk)) {
    if(!karoHasChunkCellData(dstChunk)) {karoAllocChunkCellData(dstChunk, intLeafSize);}
    #ifndef NDEBUG
      // The following checks have been introduced to fulfill static code
      // analysis. 
      if(karoGetChunkCells(dstChunk) == NA_NULL)
        karoCrash("dst data is null");
    #endif
    
    NAPosi64 srcOriginInt = karoMakePosi64WithIntegerPos(srcOrigin);
    NAPosi64 dstOriginInt = karoMakePosi64WithIntegerPos(dstOrigin);
    NAi64 width = naGetDoubleInteger(size.width);
    
    for(int64 y = 0; y < size.height; y++) {
      const KaroCellData* srcPtr  = &karoGetChunkCells(srcChunk)[srcOriginInt.y * KARO_CHUNKSIZE + srcOriginInt.x];
      KaroCellData* dstPtr  = &karoGetChunkCellsMutable(dstChunk)[dstOriginInt.y * KARO_CHUNKSIZE + dstOriginInt.x];
      naCopyn(dstPtr, srcPtr, (size_t)width * sizeof(KaroCellData));
      srcOriginInt.y++;
      dstOriginInt.y++;
    }
  }
}



KARO_DEF void karoRecomputeChunkCellBounds(KaroChunk* chunk, NARecti64 chunkRect) {
  karoGetChunkNodeMutable(chunk)->cellBounds = naMakeRecti64Zero();
  #ifndef NDEBUG
    if(!karoHasChunkCellData(chunk))
      karoError("chunk has no cell data");
  #endif
  
  const KaroCellData* ptr = karoGetChunkCells(chunk);
  for(int64 y = 0; y < chunkRect.size.height; y++) {
    for(int64 x = 0; x < chunkRect.size.width; x++) {
      if(ptr->symbolId) {
        karoAddChunkNodeCellBounds(
          karoGetChunkNodeMutable(chunk),
          naMakePosi64(chunkRect.pos.x + x, chunkRect.pos.y + y));
        // Note: Do not do an optimization for breaking when the old bounds
        // have been achieved. This function is called at times where multiple
        // things get added, not only when removed.
        // if(!naIsRectiEmpty(oldcellBounds) && naEqualRecti(oldcellBounds, chunk->node.cellBounds)) {break;}
      }
      ptr++;
    }
  }

  // If we find out there is no data stored in the cells, we erase it to save
  // memory.
  if(naIsRecti64Empty(karoGetChunkNode(chunk)->cellBounds)) {
    karoDeallocChunkCellData(chunk);
  }
}



KARO_DEF KaroCellData karoGetChunkCellData(const KaroChunk* chunk, NARecti64 chunkRect, NAPosi64 pos) {
//  #ifndef NDEBUG
//    if(!karoHasChunkCellData(chunk))
//      karoError("karoGetChunkCellData", "chunk has no cell data");
//  #endif
  size_t index = naGetIndexWithOrigini64AndPosRowFirst(chunkRect.pos, pos, chunkRect.size.width);
  return karoGetChunkCells(chunk)[index];
}



KARO_DEF void karoRefChunkCellData(KaroChunk* dstChunk, NAPosi64 pos, NARecti64 chunkRect, KaroCellData data, NABool add) {
  #ifndef NDEBUG
    if(!add && !karoHasChunkCellData(dstChunk))
      karoError("trying to sub something which is not there.");
    if(!naContainsRecti64Point(chunkRect, pos))
      karoError("pos not within rect.");
    if(chunkRect.size.width != KARO_CHUNKSIZE || chunkRect.size.height != KARO_CHUNKSIZE)
      karoError("chunk size is bad.");
  #endif
  if(add && !karoHasChunkCellData(dstChunk)) {
    karoAllocChunkCellData(dstChunk, chunkRect.size);
  }
  KaroCellData* dataPtr = &karoGetChunkCellsMutable(dstChunk)[(pos.y - chunkRect.pos.y) * chunkRect.size.width + (pos.x - chunkRect.pos.x)];
  if(add) {
    *dataPtr = data;
  }else{
//    #ifndef NDEBUG
//      if(!karoHasChunkCellData(dstChunk) || !karoEqualCellData(*dataPtr, data))
//        karoError("karoRefChunkCellData", "sub reference cell data is not equal.");
//    #endif
    karoInitCellData(dataPtr);
  }
}



KARO_DEF void karoRefChunkAllCellDatas(KaroChunk* dstChunk, const KaroChunk* srcChunk, NARecti64 chunkRect, NABool add) {

  if(karoHasChunkCellData(srcChunk)) {
    #ifndef NDEBUG
//      if(!add && !karoHasChunkCellData(dstChunk))
//        karoError("karoRefChunkAllCellDatas", "trying to sub something which is not there.");
      if(chunkRect.size.width != KARO_CHUNKSIZE || chunkRect.size.height != KARO_CHUNKSIZE)
        karoError("chunk size is bad.");
    #endif
    if(!karoHasChunkCellData(dstChunk)) {
      karoAllocChunkCellData(dstChunk, chunkRect.size);
    }

    const KaroCellData* srcdataPtr = karoGetChunkCells(srcChunk);
    KaroCellData* dstdataPtr = karoGetChunkCellsMutable(dstChunk);
    for(int64 y = 0; y < chunkRect.size.height; y++) {
      for(int64 x = 0; x < chunkRect.size.width; x++) {
        if(srcdataPtr->symbolId) {
          karoRefChunkCellData(
            dstChunk,
            naMakePosi64(x + chunkRect.pos.x, y + chunkRect.pos.y),
            chunkRect,
            *srcdataPtr,
            add);
        }
        srcdataPtr++;
        dstdataPtr++;
      }
    }
    karoRecomputeChunkCellBounds(dstChunk, chunkRect);
  }
}



KARO_DEF void karoFillChunkCellDataWhereContentReplaced(KaroSubLayer* minusSubLayer, const KaroChunk* plusChunk, const KaroChunk* contentchunk, NARecti64 chunkRect) {
  #ifndef NDEBUG
    if(chunkRect.size.width != KARO_CHUNKSIZE || chunkRect.size.height != KARO_CHUNKSIZE)
      karoError("chunk size is bad.");
  #endif
  const KaroCellData* plusdataPtr = karoGetChunkCells(plusChunk);
  const KaroCellData* contentdataPtr = karoGetChunkCells(contentchunk);
  for(int64 y = 0; y < chunkRect.size.height; y++) {
    for(int64 x = 0; x < chunkRect.size.width; x++) {
      if(plusdataPtr->symbolId && contentdataPtr->symbolId) {
        NAPosi64 pos = naMakePosi64(chunkRect.pos.x + x, chunkRect.pos.y + y);
        karoRefSubLayerCellData(minusSubLayer, *contentdataPtr, pos, NA_TRUE);
      }
      plusdataPtr++;
      contentdataPtr++;
    }
  }
}



KARO_DEF NABool karoDoesChunkContainCell(const KaroChunk* chunk, NARecti64 chunkRect, NAPos cellpos, KaroSymbolId symbolId) {
  #ifndef NDEBUG
    if(chunkRect.size.width != KARO_CHUNKSIZE || chunkRect.size.height != KARO_CHUNKSIZE)
      karoError("chunk size is bad.");
  #endif
  NAPosi64 cellPosInt = karoMakePosi64WithPosRound(cellpos);
  if(karoHasChunkCellData(chunk)) {
    cellPosInt.x -= chunkRect.pos.x;
    cellPosInt.y -= chunkRect.pos.y;
    if(karoGetChunkCells(chunk)[cellPosInt.y * chunkRect.size.width + cellPosInt.x].symbolId == symbolId) {
      return NA_TRUE;
    }
  }
  return NA_FALSE;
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
