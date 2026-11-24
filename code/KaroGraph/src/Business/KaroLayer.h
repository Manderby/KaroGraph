
#ifndef KARO_LAYER_INCLUDED
#define KARO_LAYER_INCLUDED

#include "../Application/KaroCommon.h"

#include "NAMath/NACoord.h"

#include "../Presentation/KaroColorIds.h"
#include "Elements/KaroObject.h"

KARO_PROTOTYPE(KaroCellData);
KARO_PROTOTYPE(KaroDocument);
KARO_PROTOTYPE(KaroOutputContext);
KARO_PROTOTYPE(KaroEdge);
KARO_PROTOTYPE(KaroElement);
KARO_PROTOTYPE(KaroSubLayer);



typedef struct KaroLayer KaroLayer;

// Creates, clears and empties a layer
KARO_API KaroLayer* karoCreateLayer(KaroSubLayer* content);

// Returns information about the layer.
KARO_API NABool karoIsLayerEmpty(KaroLayer* layer);
KARO_API NARecti64 karoGetLayerBounds(KaroLayer* layer);

// Working with the changes of this layer.
KARO_API NABool karoHasLayerChanges(KaroLayer* layer);
KARO_API void karoDiscardLayerChanges(KaroLayer* layer);
KARO_API void karoDiscardLayerPlusChanges(KaroLayer* layer);
KARO_API void karoCombineLayerChanges(KaroLayer* layer);
KARO_API void karoCommitLayerChanges(KaroLayer* layer);

// Getting and setting basic contents of this layer
KARO_API KaroSubLayer* karoGetLayerContent(KaroLayer* layer);
KARO_API KaroSubLayer* karoGetLayerMinus(KaroLayer* layer);
KARO_API KaroSubLayer* karoGetLayerPlus(KaroLayer* layer);
KARO_API void karoSetLayerMinus(KaroLayer* layer, KaroSubLayer* minus);
KARO_API void karoSetLayerPlus(KaroLayer* layer, KaroSubLayer* plus, NAPos shift);

// Gets or sets the cell data
KARO_API void karoRefLayerCellData(KaroLayer* layer, KaroCellData data, NAPosi64 pos, NABool add);
KARO_API void karoRefLayerCellDataLine(KaroLayer* layer, KaroCellData data, NAPos startPos, NAPos endPos, NAPos anchorpos, NABool large, NABool add);
KARO_API void karoPaintLayerInRect(KaroLayer* layer, NARect rect, KaroLineThickness thickness, KaroColorId colorId, NABool paintthickness);

void karoInvalidateLayerAlternateObjects(KaroLayer* layer);

// Gets or sets informations about elements
KARO_API NABool karoDoesLayerContainElement(const KaroLayer* layer, const KaroElement* elem);

// Mark the content as erased
KARO_API void karoEraseLayer(KaroLayer* layer);
KARO_API void karoEraseLayerSelected(KaroLayer* layer, KaroLayer* selection);
KARO_API void karoEraseLayerInRect(KaroLayer* layer, NARect rect);

// Adds or subs elements of the layer in the given rect to/from the selection 
KARO_API void karoSelectLayerInRect(KaroLayer* layer, NARect rect, KaroLayer* selectionlayer, NABool add, NABool recursive);
KARO_API void karoSelectLayerObject(KaroLayer* layer, KaroObject* obj, NABool add);

KARO_API void karoMakeLayerSelectionFloating(KaroLayer* layer, KaroLayer* selection, NABool keepOld);
void karoShiftLayerFloating(KaroLayer* layer, KaroLayer* selection, NAPos shift);

// Returns the object closest to the given coords.
KARO_API KaroElement* karoGetLayerNearestElement(const KaroLayer* layer, NAPos coords, double radius);

// Adds or removes arrows to a given edge
KARO_API void karoChangeLayerEdgeArrows(KaroLayer* layer, KaroEdge* edge, NAPos pos, NAPos end, KaroArrowHead defaultArrowHead);

// Draws all elements of the given layer
void karoDrawLayerInRecti(const KaroLayer* layer, NARect* viewRect, KaroOutputContext* context, const KaroDocument* doc, NABool selection);



#endif // KARO_LAYER_INCLUDED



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
