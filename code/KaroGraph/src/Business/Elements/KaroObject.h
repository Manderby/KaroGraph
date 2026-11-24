
#ifndef KARO_OBJECT_INCLUDED
#define KARO_OBJECT_INCLUDED

#include "NAMath/NACoord.h"

#include "../../Application/KaroCommon.h"

KARO_PROTOTYPE(NAStack);
KARO_PROTOTYPE(KaroElement);
KARO_PROTOTYPE(KaroLayer);



// This is syntactic sugar so that we can use KaroObject where needed.
typedef struct KaroElement KaroObject;

// Fills the given chunklist with all chunks which the given object covers.
KARO_API void karoFillObjectChunkStack(const KaroObject* obj, NAStack* chunkStack, int16 leafExponent);

// Getting position and distance information of objects
KARO_API double karoGetObjectDistance(KaroObject* obj, NAPos coord);
KARO_API NARecti64 karoGetObjectBounds(const KaroObject* obj);
KARO_API NABool karoIsObjectContainedInRect(const KaroObject* obj, NARect rect);

// Selecting the object
KARO_API void karoSelectObject(KaroObject* obj, KaroLayer* selection, NARect coverRect, NABool add, NABool recursive);

// Start and stop listeing
KARO_API void karoStartObjectListening(const KaroObject* obj);
KARO_API void karoStopObjectListening(const KaroObject* obj);



#endif // KARO_OBJECT_INCLUDED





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
