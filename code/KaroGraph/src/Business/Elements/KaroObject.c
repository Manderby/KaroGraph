
#include "KaroObject.h"

#include "KaroCurve.h"
#include "KaroEdge.h"
#include "KaroElement.h"
#include "KaroHandle.h"
#include "KaroJoin.h"



KARO_DEF void karoFillObjectChunkStack(const KaroObject* obj, NAStack* chunkStack, int16 leafExponent) {
  #ifndef NDEBUG
    if(!karoIsElementObject(obj))
      karoError("Object is not a true object");
  #endif
  switch(obj->type) {
  case KARO_ELEMENT_CELL:
    #ifndef NDEBUG
      karoError("Cells should not be referenced");
    #endif
    break;
  case KARO_ELEMENT_JOIN:   karoFillJoinChunkStack  ((KaroJoin*)  obj, chunkStack, leafExponent); break;
  case KARO_ELEMENT_HANDLE: karoFillHandleChunkStack((KaroHandle*)obj, chunkStack, leafExponent); break;
  case KARO_ELEMENT_EDGE:   karoFillEdgeChunkStack  ((KaroEdge*)  obj, chunkStack, leafExponent); break;
//  case KARO_ELEMENT_CURVE:  karoFillCurveChunkStack ((KaroCurve*) obj, chunkStack, leafExponent); break;
  default:
    #ifndef NDEBUG
      karoCrash("Invalid type");
    #endif
    break;
  }
}



KARO_DEF double karoGetObjectDistance(KaroObject* obj, NAPos coord) {
  #ifndef NDEBUG
    if(!karoIsElementObject(obj))
      karoError("Object is not a true object");
  #endif
  double retval;
  switch(obj->type) {
  case KARO_ELEMENT_CELL:
    #ifndef NDEBUG
      karoError("Cells should not be called here");
    #endif
    retval = 999.;
    break;
  case KARO_ELEMENT_JOIN:   retval = karoGetJoinDistance  ((KaroJoin*)  obj, coord); break;
  case KARO_ELEMENT_HANDLE: retval = karoGetHandleDistance((KaroHandle*)obj, coord); break;
  case KARO_ELEMENT_EDGE:   retval = karoGetEdgeDistance  ((KaroEdge*)  obj, coord); break;
//  case KARO_ELEMENT_CURVE:  retval = karoGetCurveDistance ((KaroCurve*) obj, coord); break;
  default:
    #ifndef NDEBUG
      karoCrash("Invalid type");
    #endif
    break;
  }
  return retval;
}



KARO_DEF NARecti64 karoGetObjectBounds(const KaroObject* obj) {
  #ifndef NDEBUG
    if(!karoIsElementObject(obj))
      karoError("Object is not a true object");
  #endif
  NARecti64 rect;
  switch(obj->type) {
  case KARO_ELEMENT_CELL:
    #ifndef NDEBUG
      karoError("Cells should not be called here");
    #endif
    rect = naMakeRecti64Zero();
    break;
  case KARO_ELEMENT_JOIN:   rect = karoGetJoinBounds  ((const KaroJoin*)  obj); break;
  case KARO_ELEMENT_HANDLE: rect = karoGetHandleBounds((const KaroHandle*)obj); break;
  case KARO_ELEMENT_EDGE:   rect = karoGetEdgeBounds  ((const KaroEdge*)  obj); break;
//  case KARO_ELEMENT_CURVE:  rect = karoGetCurveBounds ((const KaroCurve*) obj); break;
  default:
    #ifndef NDEBUG
      karoCrash("Invalid type");
    #endif
    break;
  }
  return rect;
}



KARO_DEF NABool karoIsObjectContainedInRect(const KaroObject* obj, NARect rect) {
  #ifndef NDEBUG
    if(!karoIsElementObject(obj))
      karoError("Object is not a true object");
  #endif
  NABool inside = NA_FALSE;
  switch(obj->type) {
  case KARO_ELEMENT_CELL:
    #ifndef NDEBUG
      karoError("Cells should not be called here");
    #endif
    break;
  case KARO_ELEMENT_JOIN:   inside = karoIsJoinContainedInRect  ((const KaroJoin*)  obj, rect); break;
  case KARO_ELEMENT_HANDLE: inside = karoIsHandleContainedInRect((const KaroHandle*)obj, rect); break;
  case KARO_ELEMENT_EDGE:   inside = karoIsEdgeContainedInRect  ((const KaroEdge*)  obj, rect); break;
//  case KARO_ELEMENT_CURVE:  inside = karoIsCurveContainedInRect ((const KaroCurve*) obj, rect); break;
  default:
    #ifndef NDEBUG
      karoCrash("Invalid type");
    #endif
    break;
  }
  return inside;
}



KARO_DEF void karoSelectObject(KaroObject* obj, KaroLayer* selection, NARect coverRect, NABool add, NABool recursive) {
  #ifndef NDEBUG
    if(!karoIsElementObject(obj))
      karoError("Object is not a true object");
  #endif
  if(karoTickElement(obj)) {
    switch(obj->type) {
    case KARO_ELEMENT_CELL:
      #ifndef NDEBUG
        karoError("Element type cell should not be called here");
      #endif
      break;
    case KARO_ELEMENT_JOIN:   karoSelectJoin  ((KaroJoin*)  obj, selection, add); break;
    case KARO_ELEMENT_HANDLE: karoSelectHandle((KaroHandle*)obj, selection, add); break;
    case KARO_ELEMENT_EDGE:   karoSelectEdge  ((KaroEdge*)  obj, selection, coverRect, add, recursive); break;
//    case KARO_ELEMENT_CURVE:  karoSelectCurve ((KaroCurve*) obj, selection, coverRect, add, recursive); break;
    default:
      #ifndef NDEBUG
        karoCrash("Invalid type");
      #endif
      break;
    }
  }
}



KARO_DEF void karoStartObjectListening(const KaroObject* obj) {
  #ifndef NDEBUG
    ((KaroElement*)obj)->listenCount++;
    if(!karoIsElementObject(obj))
      karoError("Object is not a true object");
  #endif
  switch(obj->type) {
  case KARO_ELEMENT_CELL:
    #ifndef NDEBUG
      karoError("Element type cell should not be called here");
    #endif
    break;
  case KARO_ELEMENT_JOIN:   karoStartJoinListening  ((KaroJoin*)  obj); break;
  case KARO_ELEMENT_HANDLE: karoStartHandleListening((KaroHandle*)obj); break;
  case KARO_ELEMENT_EDGE:   karoStartEdgeListening  ((KaroEdge*)  obj); break;
//  case KARO_ELEMENT_CURVE:  karoStartCurveListening ((KaroCurve*) obj); break;
  default:
    #ifndef NDEBUG
      karoCrash("Invalid type");
    #endif
    break;
  }
}



KARO_DEF void karoStopObjectListening(const KaroObject* obj) {
  #ifndef NDEBUG
    if(((KaroElement*)obj)->listenCount == 0)
      karoError("Not listening");
    ((KaroElement*)obj)->listenCount--;
    if(!karoIsElementObject(obj))
      karoError("Object is not a true object");
#endif // !NDEBUG
  switch(obj->type) {
  case KARO_ELEMENT_CELL:
    #ifndef NDEBUG
      karoError("Element type cell should not be called here");
    #endif
    break;
  case KARO_ELEMENT_JOIN:   karoStopJoinListening  ((KaroJoin*)  obj); break;
  case KARO_ELEMENT_HANDLE: karoStopHandleListening((KaroHandle*)obj); break;
  case KARO_ELEMENT_EDGE:   karoStopEdgeListening  ((KaroEdge*)  obj); break;
//  case KARO_ELEMENT_CURVE:  karoStopCurveListening ((KaroCurve*) obj); break;
  default:
    #ifndef NDEBUG
      karoCrash("Invalid type");
    #endif
    break;
  }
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
