
#include "KaroDocumentController.h"
#include "NAApp/NAApp.h"
#include "NAUtility/NAMemory.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroPreferences.h"
#include "../../Application/KaroTranslator.h"
#include "../KaroUIMetrics.h"



struct KaroDocumentController{
  NASpace* space;
  
  NAButton* newButton;
};



KARO_DEF KaroDocumentController* karoAllocDocumentController() {
  KaroDocumentController* con = naAlloc(KaroDocumentController);

  KaroUIMetrics uiMetrics = karoGetUIMetrics(karoGetPrefsToolsSize());

  con->space = naNewSpace();
  naSetUIElementRect(con->space, naMakeRectS(0., 0., (double)uiMetrics.toolsWidth, (double)uiMetrics.barHeight));

  con->newButton = naNewTextPushButton(NA_NULL);
  naAddSpaceChild(
    con->space,
    con->newButton,
    naMakePos((double)(uiMetrics.toolsWidth / 2 - 100), 10),
    naMakeInlineSize(200.));
  naAddUIReaction(con->newButton, NA_UI_COMMAND_PRESSED, karoPerformApplicationNew, con);

  karoLocalizeDocumentController(con);

  return con;
}



KARO_DEF void karoLocalizeDocumentController(KaroDocumentController* con) {
  naSetButtonText(con->newButton, karoTranslate(KaroNewDocumentButton));
}



KARO_DEF void karoDeallocDocumentController(KaroDocumentController* con) {
  naDelete(con->space);
  naFree(con);
}



KARO_DEF void karoUpdateDocumentController(KaroDocumentController* con) {
  NA_UNUSED(con);
}



KARO_DEF NASpace* karoGetDocumentControllerSpace(KaroDocumentController* con) {
  return con->space;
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
