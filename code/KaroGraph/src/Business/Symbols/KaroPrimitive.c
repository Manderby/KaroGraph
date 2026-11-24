
#include "KaroPrimitive.h"

#include "NAStruct/NABuffer.h"
#include "NAUtility/NAString.h"

#include "KaroPrimitiveCircle.h"
#include "KaroPrimitiveLine.h"
#include "KaroPrimitiveRect.h"
#include "KaroPrimitiveTriangle.h"



KARO_DEF void karoInitPrimitive(KaroPrimitive* prim, KaroPrimitiveType type) {
  prim->type = type;
}



KARO_DEF KaroPrimitiveType karoGetPrimitiveType(const KaroPrimitive* prim) {
  return prim->type;
}



KARO_DEF void karoDrawPrimitive(const KaroPrimitive* prim, KaroOutputContext* context) {
  switch(prim->type) {
  case KARO_PRIMITIVE_LINE:     karoDrawLinePrimitive     ((KaroPrimitiveLine*)    prim, context); break;
  case KARO_PRIMITIVE_CIRCLE:   karoDrawCirclePrimitive   ((KaroPrimitiveCircle*)  prim, context); break;
  case KARO_PRIMITIVE_RECT:     karoDrawRectPrimitive     ((KaroPrimitiveRect*)    prim, context); break;
  case KARO_PRIMITIVE_TRIANGLE: karoDrawTrianglePrimitive ((KaroPrimitiveTriangle*)prim, context); break;
  }
}



KARO_DEF KaroPrimitive* karoParsePrimitive(NAString* line) {
  KaroPrimitive* retPrim = NA_NULL;
  NABufferIterator lineIter = naMakeBufferAccessor(naGetStringBufferMutable(line));
  naLocateBufferAtStart(&lineIter, 0);
  NAString* ident = naParseBufferToken(&lineIter);
  if     (naEqualStringToUTF8CString(ident, "Line",     NA_TRUE)) {retPrim = (KaroPrimitive*)karoParseLinePrimitive     (&lineIter);}
  else if(naEqualStringToUTF8CString(ident, "Circle",   NA_TRUE)) {retPrim = (KaroPrimitive*)karoParseCirclePrimitive   (&lineIter);}
  else if(naEqualStringToUTF8CString(ident, "Rect",     NA_TRUE)) {retPrim = (KaroPrimitive*)karoParseRectPrimitive     (&lineIter);}
  else if(naEqualStringToUTF8CString(ident, "Triangle", NA_TRUE)) {retPrim = (KaroPrimitive*)karoParseTrianglePrimitive (&lineIter);}
  else{
    // Do not emit a warning as this happends frequently and is not a bad thing.
//    #ifndef NDEBUG
//      karoError("karoParsePrimitive", "Primitive type could not be parsed");
//    #endif
  }
  naClearBufferIterator(&lineIter);
  naDelete(ident);
  return retPrim;
}



KARO_DEF NAUTF8Char* karoNewStringWithDouble(double value) {
  NAUTF8Char* retString = NA_NULL;
  for(int digit = 0; digit < 6; digit++) {
    double testvalue = value * naPow(10, digit);
    if(naAlmost(naRound(testvalue), testvalue)) {
      NAUTF8Char* formatString = naAllocSprintf(NA_TRUE, "%%.%df", digit);
      retString = naAllocSprintf(NA_TRUE, formatString, value);
      break;
    }
  }
  if(!retString) {
    retString = naAllocSprintf(NA_TRUE, "%f", value);
  }
  return retString;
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
