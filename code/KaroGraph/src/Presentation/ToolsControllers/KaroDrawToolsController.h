
#include "../../Application/KaroCommon.h"

KARO_PROTOTYPE(KaroZone);
KARO_PROTOTYPE(NASpace);



typedef struct KaroDrawToolsController KaroDrawToolsController;

KARO_API KaroDrawToolsController* karoAllocDrawToolsController(void);
KARO_API void karoDeallocDrawToolsController(KaroDrawToolsController* con);

KARO_API void karoLocalizeDrawToolsController(KaroDrawToolsController* con);
KARO_API void karoRebuildDrawToolsControllerAppearance(KaroDrawToolsController* con);

KARO_API void karoUpdateDrawToolsController(KaroDrawToolsController* con);
KARO_API void karoSetDrawToolsControllerZone(KaroDrawToolsController* con, KaroZone* zone);
KARO_API NASpace* karoGetDrawToolsControllerSpace(KaroDrawToolsController* con);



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
