
#include "../../Application/KaroCommon.h"

KARO_PROTOTYPE(NAWindow);
KARO_PROTOTYPE(KaroUIManager);
KARO_PROTOTYPE(KaroZone);
KARO_PROTOTYPE(KaroQuickToolsController);



typedef struct KaroToolsController KaroToolsController;

KARO_API KaroToolsController* karoAllocToolsController(const KaroUIManager* uiManager);
KARO_API void karoDeallocToolsController(KaroToolsController* con);

KARO_API void karoRebuildToolsControllerAppearance(KaroToolsController* con);
KARO_API void karoLocalizeToolsController(KaroToolsController* con);
void karoUpdateToolsController(KaroToolsController* con);
KARO_API NAWindow* karoGetToolsControllerWindow(KaroToolsController* con);

void karoPressToolsDoneButton(void);

void karoSetToolsControllerZone(KaroToolsController* con, KaroZone* zone);

KARO_API void karoSetStatusStrings(const NAUTF8Char* string1, const NAUTF8Char* string2);
KARO_API void karoFlashStatusStrings(const NAUTF8Char* string1, const NAUTF8Char* string2);
KARO_API void karoClearStatusStrings(void);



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
