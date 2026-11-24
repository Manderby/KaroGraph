
#include "KaroChunk.h"

KARO_PROTOTYPE(NAPtr);
KARO_PROTOTYPE(KaroChunkNode);


extern KaroChunk* karo_emptyChunk;


// Used to allocate and deallocate the cell data
KARO_HAPI void karoAllocChunkCellData(KaroChunk* chunk, NASizei64 chunkSize);
KARO_HAPI void karoDeallocChunkCellData(KaroChunk* chunk);
// Used for Chunks to init their base node.
KARO_HAPI void karoInitChunkNode(KaroChunkNode* node);
// Find out if the cell data struct is created.
KARO_HAPI NABool karoHasChunkCellData(const KaroChunk* chunk);

// Quadtree callbacks:
KARO_HAPI NAPtr karoAllocChunk(const void* key, NAPtr content);
KARO_HAPI void karoDeallocChunk(NAPtr leafData);
NAPtr karoCopyChunkData(NAPtr leafData);
void karoCopyChunk(const void* dstdata, NAPos dstOrigin, const void* srcdata, NAPos srcOrigin, NASize size, NAPos totalshift);
KARO_HAPI NAPtr karoAllocChunkNode(const void* key);
KARO_HAPI void karoDeallocChunkNode(NAPtr nodedata);
NABool karoChildChanged(NAPtr parentData, NAPtr* childDatas, size_t childindex, size_t childMask);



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
