
#ifndef KARO_CHUNK_INCLUDED
#define KARO_CHUNK_INCLUDED

#include "../../Application/KaroCommon.h"

#include "NAMath/NACoord.h"

#include "../../Presentation/KaroColorIds.h"
#include "../Elements/KaroObject.h"

KARO_PROTOTYPE(NAList);
KARO_PROTOTYPE(NAString);
KARO_PROTOTYPE(NATreeConfiguration);
KARO_PROTOTYPE(KaroCellData);
KARO_PROTOTYPE(KaroChunk);
KARO_PROTOTYPE(KaroChunkNode);
KARO_PROTOTYPE(KaroDocument);
KARO_PROTOTYPE(KaroOutputContext);
KARO_PROTOTYPE(KaroElement);
KARO_PROTOTYPE(KaroLayer);
KARO_PROTOTYPE(KaroSubLayer);



typedef struct KaroChunk KaroChunk;

const KaroChunkNode* karoGetChunkNode(const KaroChunk* chunk);
const KaroCellData* karoGetChunkCells(const KaroChunk* chunk);
const NAList* karoGetChunkObjects(const KaroChunk* chunk);

KaroChunkNode* karoGetChunkNodeMutable(KaroChunk* chunk);
KaroCellData* karoGetChunkCellsMutable(KaroChunk* chunk);
void karoSetChunkCellsMutable(KaroChunk* chunk, KaroCellData* cellData);
NAList* karoGetChunkObjectsMutable(KaroChunk* chunk);

// Startup and shutdown of the chunk helper struct
KARO_API void karoStartupChunk(int64 chunkSize);
KARO_API void karoShutdownChunk(void);

// Returns a struct with all necessary callbacks for the quad tree.
KARO_API NATreeConfiguration* karoGetChunkTreeConfiguration(void);

// Returns true if the chunk is not storing anything.
KARO_API NABool karoIsChunkEmpty(const KaroChunk* chunk);

// Gets or sets cell data
KARO_API KaroCellData karoGetChunkCellData(const KaroChunk* chunk, NARecti64 chunkRect, NAPosi64 pos);
KARO_API KaroObject* karoGetChunkObject(const KaroChunk* chunk, KaroObject* obj);

// Adds or subtracts element(s) to/from the chunk.
// Always requires an update on the QuadTree element afterwards.
KARO_API void karoRefChunkCellData(KaroChunk* dstChunk, NAPosi64 pos, NARecti64 chunkRect, KaroCellData data, NABool add);
KARO_API void karoRefChunkAllCellDatas(KaroChunk* dstChunk, const KaroChunk* srcChunk, NARecti64 chunkRect, NABool add);
KARO_API void karoRefChunkObject(KaroChunk* chunk, KaroObject* obj, NABool add);
KARO_API void karoRefChunkAllObjects(KaroChunk* dstChunk, const KaroChunk* srcChunk, NABool add);
KARO_API void karoRefChunkConnectedObjects(KaroChunk* chunk, KaroSubLayer* subLayer, NABool add);

KARO_API void karoChangeChunkListening(KaroChunk* chunk, NABool start);

KARO_API void karoFillChunkCellDataWhereContentReplaced(KaroSubLayer* minusSubLayer, const KaroChunk* plusChunk, const KaroChunk* contentchunk, NARecti64 chunkRect);

KARO_API NABool karoDoesChunkContainElement(const KaroChunk* chunk, NARecti64 chunkRect, const KaroObject* elem);
KARO_API NABool karoDoesChunkContainObject(const KaroChunk* chunk, const KaroObject* obj);
KARO_API NABool karoDoesChunkContainCell(const KaroChunk* chunk, NARecti64 chunkRect, NAPos cellpos, KaroSymbolId symbolId);

KARO_API void karoRecomputeChunkCellBounds(KaroChunk* chunk, NARecti64 chunkRect);


// Selects or deselects all elements in chunk which are within rect. Flips the
// select switch flag on all objects and adds them to the given list.
KARO_API void karoSelectChunkObjectsInRect(KaroChunk* chunk, NARect selectrect, KaroLayer* selection, NABool add, NABool recursive);
KARO_API void karoSelectChunkCellsInRect(KaroChunk* chunk, NARecti64 chunkRect, NARecti64 coverRect, KaroLayer* selectlayer, NABool add);
void karoEraseChunkObjectsInRect(KaroChunk* chunk, NARect rect, KaroSubLayer* plus, KaroSubLayer* removedPlus, KaroSubLayer* minus);
void karoPaintChunkObjectsInRect(KaroChunk* chunk, NARect rect, KaroLineThickness thickness, KaroColorId colorId, KaroSubLayer* minus, KaroSubLayer* plus, NABool paintthickness);

// Returns the nearest object to coords. Returns it in obj and the according
// distance in dist.
KARO_API void karoDetermineChunkNearestElement(KaroChunk* chunk, NARecti64 chunkRect, NAPos coords, double radius, KaroElement** elem, double* dist);

KARO_API void karoCreateChunkShiftedJoins(KaroChunk* chunk, KaroSubLayer* subLayer, NAPos shift);
KARO_API void karoCreateChunkShiftedEdges(KaroChunk* chunk, KaroSubLayer* subLayer);
KARO_API void karoInvalidateChunkAlternateObjects(KaroChunk* chunk);

NAString* naGetChunkDataBase64(const KaroChunk* chunk, int64 chunkSize);
NAString* naGetChunkColorBase64(const KaroChunk* chunk, int64 chunkSize);

// Draws all elements in this chunk.
void karoDrawChunkContent (const KaroChunk* conChunk, const KaroChunk* addChunk, const KaroChunk* subChunk, KaroOutputContext* context, const KaroDocument* doc, NARecti64 chunkRect, NABool selection);
void karoDrawChunkSelection(const KaroChunk* conChunk, const KaroChunk* subChunk, KaroOutputContext* context, const KaroDocument* doc, NARecti64 chunkRect, NABool selection);
void karoDrawChunkAdd (const KaroChunk* addChunk, KaroOutputContext* context, const KaroDocument* doc, NARecti64 chunkRect, NABool selection);



#endif // KARO_CHUNK_INCLUDED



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
