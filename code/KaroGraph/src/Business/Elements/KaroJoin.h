
#ifndef KARO_JOIN_INCLUDED
#define KARO_JOIN_INCLUDED

#include "../../Application/KaroCommon.h"
#include "KaroObject.h"

KARO_PROTOTYPE(KaroOutputContext);



typedef struct KaroJoin KaroJoin;

// Creating and referencing joins
KARO_API KaroJoin* karoCreateJoin(NAPos pos);
KARO_API void karoFillJoinChunkStack(KaroJoin* join, NAStack* chunkStack, int64 leafExponent);

// Getting position and distance information of joins
KARO_API NAPos karoGetJoinAnchorPos(const KaroJoin* join);
KARO_API double karoGetJoinDistance(KaroJoin* join, NAPos coord);
KARO_API NARecti64 karoGetJoinBounds(const KaroJoin* join);
KARO_API NABool karoIsJoinContainedInRect(const KaroJoin* join, NARect rect);

// Listening to the joins
KARO_API void karoListenJoin(KaroJoin* join, KaroObject* obj);
KARO_API void karoUnlistenJoin(KaroJoin* join, KaroObject* obj);

// Starting and stopping listeing
KARO_API void karoStartJoinListening(KaroJoin* join);
KARO_API void karoStopJoinListening(KaroJoin* join);

// Selecting the join
KARO_API void karoSelectJoin(KaroJoin* join, KaroLayer* selection, NABool add);

// Drawing the join
KARO_API void karoDrawJoin(const KaroJoin* join, KaroOutputContext* context);
KARO_API void karoDrawJoinSurrounding(const KaroJoin* join, KaroOutputContext* context);



#endif // KARO_JOIN_INCLUDED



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
