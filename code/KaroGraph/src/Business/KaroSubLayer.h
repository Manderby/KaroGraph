
#ifndef KARO_SUBLAYER_INCLUDED
#define KARO_SUBLAYER_INCLUDED

#include "../Application/KaroCommon.h"

#include "NAMath/NACoord.h"

#include "../Presentation/KaroColorIds.h"
#include "Elements/KaroObject.h"

KARO_PROTOTYPE(NATree);
KARO_PROTOTYPE(KaroCellData);
KARO_PROTOTYPE(KaroCurve);
KARO_PROTOTYPE(KaroDocument);
KARO_PROTOTYPE(KaroOutputContext);
KARO_PROTOTYPE(KaroEdge);
KARO_PROTOTYPE(KaroElement);
KARO_PROTOTYPE(KaroHandle);
KARO_PROTOTYPE(KaroJoin);
KARO_PROTOTYPE(KaroLayer);
KARO_PROTOTYPE(KaroSubLayer);



typedef struct KaroSubLayer KaroSubLayer;

// Creates and releases a subLayer.
KARO_API KaroSubLayer* karoCreateSubLayer(NABool active);
KaroSubLayer* karoCreateSubLayerShifted(KaroSubLayer* originalSubLayer, NAPos shift);

KARO_API NABool karoIsSubLayerActive(const KaroSubLayer* subLayer);

KARO_API void karoInvalidateSubLayerAlternateObjects(KaroSubLayer* subLayer);

// Returns true if the subLayer has no content
KARO_API NABool karoIsSubLayerEmpty(const KaroSubLayer* subLayer);

// Working with cells.
KARO_API void karoRefSubLayerCellData(KaroSubLayer* subLayer, KaroCellData data, NAPosi64 pos, NABool add);

// Working with objects
KARO_API KaroObject* karoGetSubLayerObject(KaroSubLayer* subLayer, KaroObject* obj);
KARO_API void karoRefSubLayerObject(KaroSubLayer* subLayer, KaroObject* obj, NABool add);
KARO_API NABool karoDoesSubLayerContainElement(KaroSubLayer* subLayer, const KaroObject* elem);
KARO_API NABool karoDoesSubLayerContainObject(KaroSubLayer* subLayer, const KaroObject* obj);

// Adds or subtracts a reference in dst to all content stored in src.
KARO_API void karoRefSubLayer(KaroSubLayer* dstSubLayer, KaroSubLayer* srcSubLayer, NABool add);
KARO_API void karoRefSubLayerConnectedObjects(KaroSubLayer* subLayer);

// Returns the rect the elements of this subLayer are contained in.
KARO_API NARecti64 karoGetSubLayerContentRect(KaroSubLayer* subLayer);

// Marks all objects in the given rect as erased.
KARO_API void karoEraseSubLayerObjectsInRect(KaroSubLayer* content, KaroSubLayer* plus, KaroSubLayer* minus, NARect rect);

// Adds or subs all elements within rect in the given subLayer to/from the
// selection subLayer.
KARO_API void karoSelectSubLayerInRect(KaroSubLayer* subLayer, NARect rect, KaroLayer* selectionlayer, NABool add, NABool recursive);

void karoPaintSubLayerObjectsInRect(KaroSubLayer* subLayer, NARect rect, KaroLineThickness thickness, KaroColorId colorId, KaroSubLayer* minusSubLayer, KaroSubLayer* plussubLayer, NABool paintthickness);

KARO_API const NATree* karoGetSubLayerChunksConst(const KaroSubLayer* subLayer);
KARO_API NATree* karoGetSubLayerChunksMutable(KaroSubLayer* subLayer);


KARO_API KaroJoin* karoCreateSubLayerJoin(KaroSubLayer* subLayer, NAPos pos);
KARO_API KaroHandle* karoCreateSubLayerHandle(KaroSubLayer* subLayer, NAPos pos);
KARO_API KaroEdge* karoCreateSubLayerEdge(KaroSubLayer* subLayer, KaroJoin* join1, KaroJoin* join2, KaroColorId color, KaroLineThickness thickness, KaroArrowHead arrowHead1, KaroArrowHead arrowHead2, uint32 flags);
//KARO_DEF KaroCurve* karoCreateSubLayerCurve(KaroSubLayer* subLayer, KaroJoin* p1, KaroHandle* q1, KaroHandle* q2, KaroJoin* p2, KaroColorId color, KaroLineThickness thickness, int64 flags);

KaroCellData karoGetSubLayerCellData(const KaroSubLayer* subLayer, NAPosi64 pos);

KARO_API void karoDetermineSubLayerNearestElement(KaroSubLayer* subLayer, NAPos coords, double radius, KaroElement** elem, double* dist);

void karoDrawSubLayers(const KaroSubLayer* content, const KaroSubLayer* plus, const KaroSubLayer* minus, NARect* viewRect, KaroOutputContext* context, const KaroDocument* doc, NABool selection);

// Go through all plus cellcontent and add them to minus when there is content.
KARO_API void karoCombineSubLayers(KaroSubLayer* minus, const KaroSubLayer* plus, const KaroSubLayer* content);



#endif // KARO_SUBLAYER_INCLUDED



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
