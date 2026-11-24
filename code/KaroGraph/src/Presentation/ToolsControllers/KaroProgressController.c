
#include "KaroProgressController.h"

#include "NAApp/NAApp.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroModalInfo.h"
#include "../../Application/KaroPreferences.h"
#include "../../Business/Zone/KaroZone.h"
#include "../KaroUIManager.h"
#include "../KaroUIMetrics.h"



struct KaroProgressController{
  NASpace* space;
  
  NALabel* stringLabel;
  // There should be a progress bar here. Not implemented yet.
};



KARO_DEF KaroProgressController* karoAllocProgressController() {
  KaroProgressController* con = naAlloc(KaroProgressController);
  
  KaroUIMetrics uiMetrics = karoGetUIMetrics(karoGetPrefsToolsSize());

  con->space = naNewSpace();
  naSetUIElementRect(con->space, naMakeRectS(0., 0., (double)uiMetrics.toolsWidth, (double)uiMetrics.barHeight));

  con->stringLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->stringLabel, NA_ALIGNMENT_CENTER);
  naSetLabelSelectable(con->stringLabel, NA_FALSE);

  naAddSpaceChild(
    con->space,
    con->stringLabel,
    naMakePos((double)(uiMetrics.toolsWidth / 2 - 200), 8.),
    naMakeInlineSize(400.));

  return con;
}



KARO_DEF void karoDeallocProgressController(KaroProgressController* con) {
  naDelete(con->space);
  naFree(con);
}



KARO_DEF void karoUpdateProgressController(KaroProgressController* con) {
  NA_UNUSED(con);
  const KaroZone* zone = karoGetActiveZoneConst();
  if(!zone) {return;}

  const KaroModalInfo* modalInfo = karoGetZoneModalInfo(zone);
  
  const NAString* text = karoGetModalInfoText(modalInfo);
  if(text) {
    naSetLabelText(con->stringLabel, naGetStringUTF8Pointer(text));
    naSetLabelVisible(con->stringLabel, NA_TRUE);
  }else{
    naSetLabelVisible(con->stringLabel, NA_FALSE);
  }
}



KARO_DEF NASpace* karoGetProgressControllerSpace(KaroProgressController* con) {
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
