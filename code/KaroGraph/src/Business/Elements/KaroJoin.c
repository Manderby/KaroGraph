
#include "KaroJoin.h"

#include "NAStruct/NAStack.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroMath.h"
#include "../../Presentation/OutputContexts/KaroOutputContext.h"
#include "../Chunk/KaroChunk.h"
#include "../KaroLayer.h"
#include "KaroElement.h"



struct KaroJoin{
  KaroElement elem;
  NAPos pos;
  NAList listeners;
};

void karo_DestructJoin(KaroJoin* join);
NA_RUNTIME_TYPE(KaroJoin, karo_DestructJoin, NA_TRUE);




KARO_DEF KaroJoin* karoCreateJoin(NAPos pos) {
  KaroJoin* join = naCreate(KaroJoin);
  karoInitElement(&join->elem, KARO_ELEMENT_JOIN);

  join->pos = pos;
  naInitList(&join->listeners);

  return join;
}



KARO_HDEF void karo_DestructJoin(KaroJoin* join) {
  #ifndef NDEBUG
    if(!naIsListEmpty(&join->listeners))
      karoError("Join still has listeners.");
  #endif
  naClearList(&join->listeners, NA_NULL);
}



KARO_DEF void karoFillJoinChunkStack(KaroJoin* join, NAStack* chunkStack, int64 leafExponent) {
  NA_UNUSED(leafExponent);
  *(NAPosi64*)naPushStack(chunkStack) = karoMakePosi64WithPosRound(karoGetJoinAnchorPos(join));
}



NA_DEF NAPos karoGetJoinAnchorPos(const KaroJoin* join) {
  return join->pos;
}



NA_DEF double karoGetJoinDistance(KaroJoin* join, NAPos coord) {
  return karoDistancePosPos(coord, join->pos);
}



NA_DEF NARecti64 karoGetJoinBounds(const KaroJoin* join) {
  NAPos anchorpos = karoGetJoinAnchorPos(join);
  return naMakeRecti64(karoMakePosi64WithPosRound(anchorpos), naMakeSizei64(1, 1));
}



NA_DEF NABool karoIsJoinContainedInRect(const KaroJoin* join, NARect rect) {
  return naContainsRectPoint(rect, join->pos);
}



NA_DEF void karoListenJoin(KaroJoin* join, KaroObject* obj) {
  #ifndef NDEBUG
    NAListIterator iter = naMakeListAccessor(&join->listeners);
    if(naLocateListData(&iter, obj))
      karoError("object already listens");
    naClearListIterator(&iter);
  #endif
  naAddListLastMutable(&join->listeners, obj);
}



NA_DEF void karoUnlistenJoin(KaroJoin* join, KaroObject* obj) {
  #ifndef NDEBUG
    if(!join)
      karoCrash("obj is null pointer");
    NAListIterator iter = naMakeListAccessor(&join->listeners);
    if(!naLocateListData(&iter, obj))
      karoError("object does not listen to this join");
    naClearListIterator(&iter);
  #endif
  naRemoveListData(&join->listeners, obj); // todo slow.
}



NA_DEF void karoStartJoinListening(KaroJoin* join) {
  NA_UNUSED(join);
  // nothing to do here.
}
NA_DEF void karoStopJoinListening(KaroJoin* join) {
  NA_UNUSED(join);
  // nothing to do here.
}



NA_DEF void karoSelectJoin(KaroJoin* join, KaroLayer* selection, NABool add) {
  karoSelectLayerObject(selection, (KaroObject*)join, add);
}



NA_DEF void karoDrawJoin(const KaroJoin* join, KaroOutputContext* context) {
  NA_UNUSED(join);
  NA_UNUSED(context);
}



#define KARO_JOIN_HOVER_RADIUS 4.
NA_DEF void karoDrawJoinSurrounding(const KaroJoin* join, KaroOutputContext* context) {
  double hakaScale = karoGetOutputContextHakaScale(context);
  karoSetOutputContextLineWidth(context, 0.);
  karoDrawHakaCircle(context, join->pos, KARO_JOIN_HOVER_RADIUS * hakaScale, 0., 0.);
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
