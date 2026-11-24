
#include "../../Application/KaroCommon.h"

KARO_PROTOTYPE(NASpace);
KARO_PROTOTYPE(KaroZone);



typedef struct KaroDocumentHeaderController KaroDocumentHeaderController;

KARO_API KaroDocumentHeaderController* karoAllocDocumentHeaderController(void);
KARO_API void karoDeallocDocumentHeaderController(KaroDocumentHeaderController* con);

KARO_API void karoLocalizeDocumentHeaderController(KaroDocumentHeaderController* con);
KARO_API void karoUpdateDocumentHeaderController(KaroDocumentHeaderController* con);
KARO_API void karoRebuildDocumentHeaderControllerAppearance(KaroDocumentHeaderController* con);
KARO_API NASpace* karoGetDocumentHeaderControllerSpace(KaroDocumentHeaderController* con);

KARO_API void karoSetDocumentHeaderControllerZone(KaroDocumentHeaderController* con, KaroZone* zone);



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
