
#ifndef KARO_SYMBOL_PRIMITIVE_INCLUDED
#define KARO_SYMBOL_PRIMITIVE_INCLUDED

#include "../../Application/KaroCommon.h"

KARO_PROTOTYPE(NAString);
KARO_PROTOTYPE(KaroOutputContext);



typedef enum{
  KARO_PRIMITIVE_LINE,
  KARO_PRIMITIVE_CIRCLE,
  KARO_PRIMITIVE_RECT,
  KARO_PRIMITIVE_TRIANGLE,
} KaroPrimitiveType;

typedef struct KaroPrimitive KaroPrimitive;
struct KaroPrimitive{
  KaroPrimitiveType type;
};

KARO_API void karoInitPrimitive(KaroPrimitive* prim, KaroPrimitiveType type);
KARO_API KaroPrimitiveType karoGetPrimitiveType(const KaroPrimitive* prim);
KARO_API void karoDrawPrimitive(const KaroPrimitive* prim, KaroOutputContext* context);
KARO_API KaroPrimitive* karoParsePrimitive(NAString* line);

KARO_API NAUTF8Char* karoNewStringWithDouble(double value);



#endif // KARO_SYMBOL_PRIMITIVE_INCLUDED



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
