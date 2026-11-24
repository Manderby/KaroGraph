
#ifndef KARO_EDGE_DEFINED
#define KARO_EDGE_DEFINED

#include "../../Application/KaroCommon.h"
#include "../../Presentation/KaroColorIds.h"
#include "KaroObject.h"

KARO_PROTOTYPE(KaroOutputContext);
KARO_PROTOTYPE(KaroJoin);



typedef struct KaroEdge KaroEdge;

// Creating and referencing edges
KARO_API KaroEdge* karoCreateEdge(KaroJoin* join1, KaroJoin* join2, KaroColorId color, KaroLineThickness thickness, KaroArrowHead arrowHead1, KaroArrowHead arrowHead2, uint32 flags);
KARO_API void karoFillEdgeChunkStack(KaroEdge* edge, NAStack* chunkStack, int16 leafExponent);

// Getting position and distance information of edges
KARO_API NAPos karoGetEdgeAnchorPos(const KaroEdge* edge);
KARO_API double karoGetEdgeDistance(KaroEdge* edge, NAPos coord);
KARO_API NARecti64 karoGetEdgeBounds(const KaroEdge* edge);
KARO_API NABool karoIsEdgeContainedInRect(const KaroEdge* edge, NARect rect);

// Getting Information about the edge
KARO_API void karoGetEdgeMainJoinsConst(const KaroEdge* edge, const KaroJoin** join1, const KaroJoin** join2);
KARO_API void karoGetEdgeMainJoinsMutable(const KaroEdge* edge, KaroJoin** join1, KaroJoin** join2);
KARO_API KaroColorId karoGetEdgeColor(const KaroEdge* edge);
KARO_API KaroLineThickness karoGetLineThickness(const KaroEdge* edge);

KARO_API KaroArrowHead karoGetEdgeArrowHead1(const KaroEdge* edge);
KARO_API KaroArrowHead karoGetEdgeArrowHead2(const KaroEdge* edge);
KARO_API uint32 karoGetEdgeFlags(const KaroEdge* edge);

// Selecting the edge
KARO_API void karoSelectEdge(KaroEdge* edge, KaroLayer* selection, NARect coverRect, NABool add, NABool recursive);

// Starting and stopping listeing
KARO_API void karoStartEdgeListening(KaroEdge* edge);
KARO_API void karoStopEdgeListening(KaroEdge* edge);

// Drawing the edge
KARO_API void karoDrawEdge(const KaroEdge* edge, KaroOutputContext* context);
KARO_API void karoDrawEdgeSurrounding(const KaroEdge* edge, KaroOutputContext* context);



#endif // KARO_EDGE_DEFINED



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
