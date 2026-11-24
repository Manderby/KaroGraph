
#include "KaroElement.h"

#include "KaroCell.h"
#include "KaroCurve.h"
#include "KaroEdge.h"
#include "KaroHandle.h"
#include "KaroJoin.h"


KARO_DEF void karoInitElement(KaroElement* elem, KaroElementType type) {
  elem->type = type;
  elem->tick = 0;
  elem->altElem = NA_NULL;
  #ifndef NDEBUG
    elem->listenCount = 0;
  #endif
}



KARO_DEF KaroElementType karoGetElementType(const KaroElement* elem) {
  #ifndef NDEBUG
    if(elem == NA_NULL)
      karoCrash("Given element is null");
  #endif
  return elem->type;
}



KARO_DEF NABool karoIsElementObject(const KaroElement* elem) {
  return !(elem->type == KARO_ELEMENT_CELL);
}



KARO_DEF NABool karoIsElementUseful(const KaroElement* elem) {
  return !((elem->type == KARO_ELEMENT_CELL) && (karoGetCellSymbolId((const KaroCell*)elem) == 0));
}



KARO_DEF NABool karoTickElement(const KaroElement* elem) {
  size_t globaltick = karoGetGlobalTick();
  if(elem->tick < globaltick) {
    ((KaroElement*)elem)->tick = globaltick; // boo! const safe! NOT! But fuck it.
    return NA_TRUE;
  }else{
    return NA_FALSE;
  } 
}



KARO_DEF KaroElement* karoGetElementAlternative(KaroElement* elem) {
  return elem->altElem;
}



KARO_DEF void karoSetElementAlternative(KaroElement* elem, KaroElement* altElem) {
  #ifndef NDEBUG
    if(elem->altElem && (elem->altElem->altElem != elem))
      karoError("Alternate set inconsistent");
  #endif
  if(altElem) {
    #ifndef NDEBUG
      if(elem->altElem != NA_NULL)
        karoError("Duplicate alternate set");
    #endif
    elem->altElem = altElem;
    altElem->altElem = elem;
  }else{
    if(elem->altElem) {elem->altElem->altElem = NA_NULL;}
    elem->altElem = NA_NULL;
  }
}



KARO_DEF NAPos karoGetElementAnchorPos(const KaroElement* elem) {
  #ifndef NDEBUG
    if(!elem)
      karoCrash("Elem is Null");
  #endif
  NAPos retPos;
  switch(elem->type) {
  case KARO_ELEMENT_CELL:   retPos = karoGetCellAnchorPos  ((KaroCell*)  elem); break;
  case KARO_ELEMENT_JOIN:   retPos = karoGetJoinAnchorPos  ((KaroJoin*)  elem); break;
  case KARO_ELEMENT_HANDLE: retPos = karoGetHandleAnchorPos((KaroHandle*)elem); break;
  case KARO_ELEMENT_EDGE:   retPos = karoGetEdgeAnchorPos  ((KaroEdge*)  elem); break;
//  case KARO_ELEMENT_CURVE:  retPos = karoGetCurveAnchorPos ((KaroCurve*) elem); break;
  default:
    #ifndef NDEBUG
      karoCrash("Invalid type");
    #endif
    break;
  }
  return retPos;
}



KARO_DEF void karoDrawElement(const KaroElement* elem, KaroOutputContext* context, NABool surrounding) {
  if(surrounding) {
    switch(elem->type) {
    case KARO_ELEMENT_CELL:   karoDrawCellSurrounding  ((KaroCell*)  elem, context); break;
    case KARO_ELEMENT_JOIN:   karoDrawJoinSurrounding  ((KaroJoin*)  elem, context); break;
    case KARO_ELEMENT_HANDLE: karoDrawHandleSurrounding((KaroHandle*)elem, context); break;
    case KARO_ELEMENT_EDGE:   karoDrawEdgeSurrounding  ((KaroEdge*)  elem, context); break;
//    case KARO_ELEMENT_CURVE:  karoDrawCurveSurrounding ((KaroCurve*) elem, context); break;
    default:
      #ifndef NDEBUG
        karoCrash("Invalid type");
      #endif
      break;
    }
  }else{
    switch(elem->type) {
    case KARO_ELEMENT_CELL:   karoDrawCell  ((KaroCell*)  elem, context); break;
    case KARO_ELEMENT_JOIN:   karoDrawJoin  ((KaroJoin*)  elem, context); break;
    case KARO_ELEMENT_HANDLE: karoDrawHandle((KaroHandle*)elem, context); break;
    case KARO_ELEMENT_EDGE:   karoDrawEdge  ((KaroEdge*)  elem, context); break;
//    case KARO_ELEMENT_CURVE:  karoDrawCurve ((KaroCurve*) elem, context); break;
    default:
      #ifndef NDEBUG
        karoCrash("Invalid type");
      #endif
      break;
    }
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
