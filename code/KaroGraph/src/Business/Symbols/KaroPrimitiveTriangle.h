
#ifndef KARO_TRIANGLE_PRIMITIVE_INCLUDED
#define KARO_TRIANGLE_PRIMITIVE_INCLUDED

#include "../../Application/KaroCommon.h"

#include "NAMath/NACoord.h"

#include "../../Presentation/KaroColorIds.h"

KARO_PROTOTYPE(NABufferIterator);
KARO_PROTOTYPE(NAString);
KARO_PROTOTYPE(KaroOutputContext);



typedef struct KaroPrimitiveTriangle KaroPrimitiveTriangle;

KARO_API KaroPrimitiveTriangle* karoNewTrianglePrimitive(
  NAPos pos1,
  NAPos pos2,
  NAPos pos3,
  double lineWidth,
  KaroColorId strokeColor,
  KaroColorId fillColor,
  NABool aa1,
  NABool aa2,
  NABool aa3);

KARO_API void karoDrawTrianglePrimitive(const KaroPrimitiveTriangle* triangle, KaroOutputContext* context);
KARO_API NAString* karoNewStringWithTrianglePrimitive(KaroPrimitiveTriangle* triangle);
KARO_API KaroPrimitiveTriangle* karoParseTrianglePrimitive(NABufferIterator* iter);



#endif // KARO_TRIANGLE_PRIMITIVE_INCLUDED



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
