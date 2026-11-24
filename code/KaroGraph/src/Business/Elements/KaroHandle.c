
#include "KaroHandle.h"

#include "NAStruct/NAStack.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroMath.h"
#include "../../Presentation/OutputContexts/KaroOutputContext.h"
#include "../Chunk/KaroChunk.h"
#include "../KaroLayer.h"
#include "KaroElement.h"



struct KaroHandle{
  KaroElement elem;
  NAPos pos;
  NAList listeners;
};

void karo_DestructHandle(KaroHandle* handle);
NA_RUNTIME_TYPE(KaroHandle, karo_DestructHandle, NA_TRUE);




KARO_DEF KaroHandle* karoCreateHandle(NAPos pos) {
  KaroHandle* handle = naCreate(KaroHandle);
  karoInitElement(&handle->elem, KARO_ELEMENT_HANDLE);

  handle->pos = pos;
  naInitList(&handle->listeners);

  return handle;
}



KARO_HDEF void karo_DestructHandle(KaroHandle* handle) {
  #ifndef NDEBUG
    if(!naIsListEmpty(&handle->listeners))
      karoError("Handle still has listeners.");
  #endif
  naClearList(&handle->listeners, NA_NULL);
}



KARO_DEF void karoFillHandleChunkStack(KaroHandle* handle, NAStack* chunkStack, int64 leafExponent) {
  NA_UNUSED(leafExponent);
  *(NAPosi64*)naPushStack(chunkStack) = karoMakePosi64WithPosRound(karoGetHandleAnchorPos(handle));
}



NA_DEF NAPos karoGetHandleAnchorPos(const KaroHandle* handle) {
  return handle->pos;
}



NA_DEF double karoGetHandleDistance(KaroHandle* handle, NAPos coord) {
  return karoDistancePosPos(coord, handle->pos);
}



NA_DEF NARecti64 karoGetHandleBounds(const KaroHandle* handle) {
  NAPos anchorpos = karoGetHandleAnchorPos(handle);
  return naMakeRecti64(karoMakePosi64WithPosRound(anchorpos), naMakeSizei64(1, 1));
}



NA_DEF NABool karoIsHandleContainedInRect(const KaroHandle* handle, NARect rect) {
  return naContainsRectPoint(rect, handle->pos);
}



NA_DEF void karoListenHandle(KaroHandle* handle, KaroObject* obj) {
  #ifndef NDEBUG
    NAListIterator iter = naMakeListAccessor(&handle->listeners);
    if(naLocateListData(&iter, obj))
      karoError("object already listens");
    naClearListIterator(&iter);
  #endif
  naAddListLastMutable(&handle->listeners, obj);
}



NA_DEF void karoUnlistenHandle(KaroHandle* handle, KaroObject* obj) {
  #ifndef NDEBUG
    if(!handle)
      karoCrash("obj is null pointer");
    NAListIterator iter = naMakeListAccessor(&handle->listeners);
    if(!naLocateListData(&iter, obj))
      karoError("object does not listen to this handle");
    naClearListIterator(&iter);
  #endif
  naRemoveListData(&handle->listeners, obj); // todo slow.
}



NA_DEF void karoStartHandleListening(KaroHandle* handle) {
  NA_UNUSED(handle);
  // nothing to do here.
}
NA_DEF void karoStopHandleListening(KaroHandle* handle) {
  NA_UNUSED(handle);
  // nothing to do here.
}



NA_DEF void karoSelectHandle(KaroHandle* handle, KaroLayer* selection, NABool add) {
  karoSelectLayerObject(selection, (KaroObject*)handle, add);
}



NA_DEF void karoDrawHandle(const KaroHandle* handle, KaroOutputContext* context) {
  NA_UNUSED(handle);
  NA_UNUSED(context);
  karoSetOutputContextLineWidth(context, 1.);
  karoDrawHakaCircle(context, handle->pos, 10, 0., 0.);
}



#define KARO_HANDLE_HOVER_RADIUS 4.
NA_DEF void karoDrawHandleSurrounding(const KaroHandle* handle, KaroOutputContext* context) {
  karoSetOutputContextLineWidth(context, 1.);
  karoDrawHakaCircle(context, handle->pos, 10 + KARO_HANDLE_HOVER_RADIUS, 0., 0.);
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
