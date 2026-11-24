
#ifndef KARO_ELEMENT_INCLUDED
#define KARO_ELEMENT_INCLUDED

#include "NAMath/NACoord.h"

#include "../../Application/KaroCommon.h"

KARO_PROTOTYPE(KaroOutputContext);



typedef struct KaroElement KaroElement;

typedef enum{
  KARO_ELEMENT_CELL,  // non-object
  KARO_ELEMENT_JOIN,
  KARO_ELEMENT_HANDLE,
  KARO_ELEMENT_EDGE,
//  KARO_ELEMENT_CURVE,
} KaroElementType;

struct KaroElement{
  KaroElementType type;
  size_t tick;
  KaroElement* altElem;
  #ifndef NDEBUG
    int64 listenCount;
  #endif
};

// Initialize an element.
KARO_API void karoInitElement(KaroElement* elem, KaroElementType type);

// Get basic information about an element
KARO_API KaroElementType karoGetElementType(const KaroElement* elem);
KARO_API NABool karoIsElementObject(const KaroElement* elem);
KARO_API NABool karoIsElementUseful(const KaroElement* elem);

// Testing if the object has been ticked in this frame.
KARO_API NABool karoTickElement(const KaroElement* elem);

// Getting and Setting the alternate element
KARO_API KaroElement* karoGetElementAlternative(KaroElement* elem);
KARO_API void karoSetElementAlternative(KaroElement* elem, KaroElement* altElem);

// Getting position information from an element
KARO_API NAPos karoGetElementAnchorPos(const KaroElement* elem);

// Drawing the element
KARO_API void karoDrawElement(const KaroElement* elem, KaroOutputContext* context, NABool surrounding);



#endif // KARO_ELEMENT_INCLUDED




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
