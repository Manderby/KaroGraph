
#include "KaroChunkNode.h"

#include "NAUtility/NAMemory.h"

#include "../../Application/KaroCommon.h"
#include "KaroChunkII.h"




KARO_DEF NARecti64 karoGetChunkNodeBounds(const KaroChunkNode* node) {
//  if(naIsRectEmpty(node->objectBounds)) {
//    return node->cellBounds;
//  }else{
    return naMakeRecti64UnionE(node->objectBounds, node->cellBounds);
//  }
}



KARO_DEF void karoAddChunkNodeCellBounds(KaroChunkNode* node, NAPosi64 pos) {
  node->cellBounds = naMakeRecti64ExtensionE(node->cellBounds, pos);
}



KARO_DEF void karoAddChunkNodeObjectBounds(KaroChunkNode* node, NARecti64 rect) {
  node->objectBounds = naMakeRecti64UnionE(node->objectBounds, rect);
}



KARO_HDEF void karoInitChunkNode(KaroChunkNode* node) {
  node->objectBounds = naMakeRecti64Zero();
  node->cellBounds   = naMakeRecti64Zero();
}



// QuadTree callback
KARO_HDEF NAPtr karoAllocChunkNode(const void* key) {
  NA_UNUSED(key);
  KaroChunkNode* newChunkNode = naAlloc(KaroChunkNode);
  karoInitChunkNode(newChunkNode);
  return naMakePtrWithDataMutable(newChunkNode);
}



// QuadTree callback
KARO_HDEF void karoDeallocChunkNode(NAPtr nodedata) {
  naFree(naGetPtrMutable(nodedata));
}



// QuadTree callback
NABool karoChildChanged(NAPtr parentData, NAPtr* childDatas, size_t responsibleChildIndex, size_t childMask) {
  NA_UNUSED(responsibleChildIndex);
  NA_UNUSED(childMask);
  KaroChunkNode* parent = (KaroChunkNode*)naGetPtrMutable(parentData);

  // Recompute the bounding box.
  karoInitChunkNode(parent);
  for(int i = 0; i < 4; ++i) {
    size_t testMask = 0x01;
    if(naIsPtrValid(childDatas[i])) {
      const KaroChunkNode* chunkNode;
      if(childMask & testMask) {
        chunkNode = karoGetChunkNode(naGetPtrConst(childDatas[i]));
      }else{
        chunkNode = naGetPtrConst(childDatas[i]);
      }
      parent->objectBounds = naMakeRecti64UnionE(parent->objectBounds, chunkNode->objectBounds);
      parent->cellBounds   = naMakeRecti64UnionE(parent->cellBounds,   chunkNode->cellBounds);
    }
  }
  
  return NA_TRUE;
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
