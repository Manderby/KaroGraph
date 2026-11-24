
#ifndef KARO_CHUNK_NODE_INCLUDED
#define KARO_CHUNK_NODE_INCLUDED

#include "NAMath/NACoord.h"

#include "../../Application/KaroCommon.h"



typedef struct KaroChunkNode KaroChunkNode;
struct KaroChunkNode{
  NARecti64 objectBounds;
  NARecti64 cellBounds;
};

// Returns the bounds of all objects and cells within the given node.
KARO_API NARecti64 karoGetChunkNodeBounds(const KaroChunkNode* node);

// Adds a given pos or rect to the existing bounds by combining them.
KARO_API void karoAddChunkNodeCellBounds(KaroChunkNode* node, NAPosi64 pos);
KARO_API void karoAddChunkNodeObjectBounds(KaroChunkNode* node, NARecti64 rect);



#endif // KARO_CHUNK_NODE_INCLUDED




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
