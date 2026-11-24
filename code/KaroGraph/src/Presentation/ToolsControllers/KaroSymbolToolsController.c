
#include "KaroSymbolToolsController.h"

#include "NAApp/NAApp.h"
#include "NAUtility/NANotifier.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroPreferences.h"
#include "../../Business/Zone/KaroZone.h"
#include "../../Business/KaroDocument.h"
#include "../../Business/KaroSymbolData.h"
#include "../../Business/KaroToolStatus.h"
#include "../../Business/KaroWork.h"
#include "../../Data/Assets/KaroAsset.h"
#include "../KaroUIMetrics.h"
#include "KaroToolsController.h"



struct KaroSymbolToolsController{
  KaroZone* zone;

  NASpace* space;
  
  NAButton* symbolButtons[KARO_DOCUMENT_SYMBOL_COUNT];
};



KARO_HDEF void karo_UpdateSymbolToolsControllerSelectionWithMessage(NAMessage message) {
  karoUpdateSymbolToolsController(message.reciever, NA_FALSE);
}
KARO_HDEF void karo_UpdateSymbolToolsControllerImagesWithMessage(NAMessage message) {
  karoUpdateSymbolToolsController(message.reciever, NA_TRUE);
}



static void karo_PressSymbolToolButton(NAReaction reaction) {
  KaroSymbolToolsController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroToolStatus* toolStatus = karoGetZoneToolStatus(con->zone);
  for(size_t i = 0; i < KARO_DOCUMENT_SYMBOL_COUNT; ++i) {
    if(reaction.uiElement == con->symbolButtons[i]) {
      karoSetToolStatusSymbolId(toolStatus, (KaroSymbolId)i);
      karoSetToolStatusTool(toolStatus, KARO_TOOL_DRAW);
      break;
    }
  }
}



void karo_SetSymbolToolsToolTip(NAReaction reaction) {
  KaroSymbolToolsController* con = reaction.controller;

  if(!con->zone)
    return;
  if(!karoGetPrefsToolTipsVisible())
    return;

  const KaroWork* work = karoGetZoneWorkConst(con->zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(work
  );

  for(size_t i = 0; i < KARO_DOCUMENT_SYMBOL_COUNT; ++i) {
    if(reaction.uiElement == con->symbolButtons[i]) {
      const KaroSymbolData* symbolData = karoGetDocumentSymbolDataConst(doc, (KaroSymbolId)i);
      karoSetStatusStrings(karoGetSymbolDataName(symbolData), NA_NULL);
      break;
    }
  }
}



void karo_UnsetSymbolToolsToolTip(NAReaction reaction) {
  NA_UNUSED(reaction);
  karoClearStatusStrings();
}



KARO_HDEF void karo_ReshapeSymbolToolsControllerController(
  KaroSymbolToolsController* con)
{
  KaroUIMetrics uiMetrics = karoGetUIMetrics(karoGetPrefsToolsSize());
  double pixelReduction = 1;

  NABorder2D padding = naMakeBorder2D(
    (double)uiMetrics.largeMargin,
    (double)uiMetrics.largeMargin - pixelReduction,
    (double)uiMetrics.largeMargin,
    (double)uiMetrics.largeMargin - pixelReduction);

  naSetSpaceLayoutDirections(con->space, NA_LAYOUT_DIRECTIONS_LRBT);

  naBeginLayout(con->space, padding);
    for(size_t y = 0; y < 10; y++) {
      naAddLayoutSection(
        NA_LAYOUT_MIN,
        naMakeBorder2D(0, 0, y ? uiMetrics.buttonMargin - pixelReduction : 0, 0));
      for(size_t x = 0; x < 5; x++) {
        size_t index = y * 5 + x;
        naAddLayoutElement(
          con->symbolButtons[index],
          x ? uiMetrics.buttonMargin - pixelReduction : 0,
          NA_LAYOUT_MIN);
        naSetLayoutElementContentSize(
          (double)uiMetrics.buttonWidth,
          (double)uiMetrics.buttonWidth);
      }
    }
  naEndLayout();
}



KARO_DEF KaroSymbolToolsController* karoAllocSymbolToolsController() {
  KaroSymbolToolsController* con = naAlloc(KaroSymbolToolsController);

  con->zone = NA_NULL;
  con->space = naNewSpace();

  for(size_t y = 0; y < 10; y++) {
    for(size_t x = 0; x < 5; x++) {
      size_t index = y * 5 + x;
      con->symbolButtons[index] = naNewImageStateButton(NA_NULL, NA_NULL);
      naAddUIReaction(con->symbolButtons[index], NA_UI_COMMAND_PRESSED, karo_PressSymbolToolButton, con);
      naAddUIReaction(con->symbolButtons[index], NA_UI_COMMAND_MOUSE_ENTERED, karo_SetSymbolToolsToolTip, con);
      naAddUIReaction(con->symbolButtons[index], NA_UI_COMMAND_MOUSE_EXITED, karo_UnsetSymbolToolsToolTip, con);
    }
  }

  return con;
}



KARO_DEF void karoDeallocSymbolToolsController(KaroSymbolToolsController* con) {
  naDelete(con->space);
  naFree(con);
}



KARO_DEF void karoUpdateSymbolToolsController(KaroSymbolToolsController* con, NABool updateImages) {
  if(!con->zone)
    return;

  if(updateImages) {
    karoRebuildSymbolToolsControllerAppearance(con);
  }
  
  KaroToolStatus* toolStatus = karoGetZoneToolStatus(con->zone);
  for(size_t i = 0; i < KARO_DOCUMENT_SYMBOL_COUNT; ++i) {
    naSetButtonState(
      con->symbolButtons[i],
      karoGetToolStatusSymbolId(toolStatus) == i);
  }
}



KARO_DEF void karoRebuildSymbolToolsControllerAppearance(KaroSymbolToolsController* con) {
  if(!con->zone)
    return;

  karo_ReshapeSymbolToolsControllerController(con);

  const KaroWork* work = karoGetZoneWorkConst(con->zone);

  for(size_t i = 0; i < KARO_DOCUMENT_SYMBOL_COUNT; ++i) {
    naSetButtonImage(
      con->symbolButtons[i],
      karoGetWorkSymbolImageSetConst(work, (KaroSymbolId)i));
    naSetButtonImage2(
      con->symbolButtons[i],
      karoGetWorkSymbolImageSetSelectedConst(work, (KaroSymbolId)i));
  }
}



KARO_DEF NASpace* karoGetSymbolToolsControllerSpace(KaroSymbolToolsController* con) {
  return con->space;
}



KARO_DEF void karoSetSymbolToolsControllerZone(KaroSymbolToolsController* con, KaroZone* zone) {
  if(con->zone != zone) {
    con->zone = zone;
    
    naUnsubscribeAllOfReceyver(con);
    
    if(con->zone) {
      naSubscribe(
        karoGetZoneToolStatus(con->zone),
        karoGetToolStatusTopic(),
        symbolSelectionChanged,
        con,
        karo_UpdateSymbolToolsControllerSelectionWithMessage);

      naSubscribe(
        karoGetWorkDocumentConst(karoGetZoneWorkConst(con->zone)),
        karoGetDocumentTopic(),
        symbolChanged,
        con,
        karo_UpdateSymbolToolsControllerImagesWithMessage);
    }

    karoUpdateSymbolToolsController(con, NA_TRUE);
  }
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
