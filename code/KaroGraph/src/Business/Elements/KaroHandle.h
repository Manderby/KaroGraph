
#ifndef KARO_HANDLE_INCLUDED
#define KARO_HANDLE_INCLUDED

#include "../../Application/KaroCommon.h"
#include "KaroObject.h"

KARO_PROTOTYPE(KaroOutputContext);



typedef struct KaroHandle KaroHandle;

// Creating and referencing handles
KARO_API KaroHandle* karoCreateHandle(NAPos pos);
KARO_API void karoFillHandleChunkStack(KaroHandle* handle, NAStack* chunkStack, int64 leafExponent);

// Getting position and distance information of handles
KARO_API NAPos karoGetHandleAnchorPos(const KaroHandle* handle);
KARO_API double karoGetHandleDistance(KaroHandle* handle, NAPos coord);
KARO_API NARecti64 karoGetHandleBounds(const KaroHandle* handle);
KARO_API NABool karoIsHandleContainedInRect(const KaroHandle* handle, NARect rect);

// Listening to the handles
KARO_API void karoListenHandle(KaroHandle* handle, KaroObject* obj);
KARO_API void karoUnlistenHandle(KaroHandle* handle, KaroObject* obj);

// Starting and stopping listeing
KARO_API void karoStartHandleListening(KaroHandle* handle);
KARO_API void karoStopHandleListening(KaroHandle* handle);

// Selecting the handle
KARO_API void karoSelectHandle(KaroHandle* handle, KaroLayer* selection, NABool add);

// Drawing the handle
KARO_API void karoDrawHandle(const KaroHandle* handle, KaroOutputContext* context);
KARO_API void karoDrawHandleSurrounding(const KaroHandle* handle, KaroOutputContext* context);



#endif // KARO_HANDLE_INCLUDED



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
