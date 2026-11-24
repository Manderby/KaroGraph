
#include "KaroColorToolsController.h"

#include "NAApp/NAApp.h"
#include "NAUtility/NANotifier.h"
#include "NAApp/NAPreferences.h"
#include "NAUtility/NAString.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroPreferences.h"
#include "../../Business/Zone/KaroZone.h"
#include "../../Business/KaroToolStatus.h"
#include "../../Data/Assets/KaroAsset.h"
#include "../../Presentation/KaroUIManager.h"
#include "../../Presentation/KaroUIMetrics.h"
#include "../KaroColor.h"
#include "../KaroColorIds.h"
#include "KaroToolsController.h"



struct KaroColorToolsController{
  KaroZone* zone;

  NASpace* space;
  
  NAButton* colorButtons[KARO_COLOR_PALETTE_COUNT];
};



KARO_HDEF void karo_UpdateColorToolsControllerWithMessage(NAMessage message) {
  karoUpdateColorToolsController(message.reciever);
}



void karoPressColorToolButton(NAReaction reaction) {
  KaroColorToolsController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroToolStatus* toolStatus = karoGetZoneToolStatus(con->zone);
  for(size_t i = 0; i < KARO_COLOR_PALETTE_COUNT; ++i) {
    if(reaction.uiElement == con->colorButtons[i]) {
      karoSetToolStatusColorId(toolStatus, (KaroColorId)i);
      break;
    }
  }
}



void karo_SetColorToolsToolTip(NAReaction reaction) {
  KaroColorToolsController* con = reaction.controller;

  if(!karoGetPrefsToolTipsVisible())
    return;

  for(size_t i = 0; i < KARO_COLOR_PALETTE_COUNT; ++i) {
    if(reaction.uiElement == con->colorButtons[i]) {
      
      NAUTF8Char* colorString = NA_NULL;
      NABool showColorValues = karoGetPrefsColorValuesVisible();
      if(showColorValues) {
        NABool useCmyk = karoGetPrefsColorValuesInCMYK();
        if(useCmyk) {
          const uint8* colorValues = karoGetColorCMYKUInt8((KaroColorId)i);
          colorString = naAllocSprintf(NA_TRUE, "(%d, %d, %d, %d)",
            colorValues[0], colorValues[1], colorValues[2], colorValues[3]);
        }else{
          const uint8* colorValues = karoGetColorRGBAUInt8((KaroColorId)i);
          colorString = naAllocSprintf(NA_TRUE, "(%d, %d, %d) #%02x%02x%02x",
            colorValues[0], colorValues[1], colorValues[2],
            colorValues[0], colorValues[1], colorValues[2]);
        }
      }
      
      karoSetStatusStrings(
        karoGetColorName((KaroColorId)i),
        colorString ? colorString : NA_NULL);
      break;
    }
  }
}

void karo_UnsetColorToolsToolTip(NAReaction reaction) {
  NA_UNUSED(reaction);
  karoClearStatusStrings();
}



KARO_DEF void karo_AddColorToolsButton(KaroColorToolsController* con, NAButton* button, NAPos pos) {
  naAddSpaceChild(
    con->space,
    button,
    pos,
    naMakeUnchangedSize());
  naAddUIReaction(button, NA_UI_COMMAND_PRESSED, karoPressColorToolButton, con);
  naAddUIReaction(button, NA_UI_COMMAND_MOUSE_ENTERED, karo_SetColorToolsToolTip, con);
  naAddUIReaction(button, NA_UI_COMMAND_MOUSE_EXITED, karo_UnsetColorToolsToolTip, con);
}



KARO_HDEF void karo_ReshapeColorToolsControllerController(
  KaroColorToolsController* con)
{
  KaroUIMetrics uiMetrics = karoGetUIMetrics(karoGetPrefsToolsSize());
  double pixelReduction = 1;

  NABorder2D padding = naMakeBorder2D(
    (double)uiMetrics.largeMargin,
    (double)uiMetrics.largeMargin - pixelReduction,
    (double)uiMetrics.largeMargin,
    (double)uiMetrics.largeMargin - pixelReduction);

  naSetSpaceLayoutDirections(con->space, NA_LAYOUT_DIRECTIONS_BTLR);

  naBeginLayout(con->space, padding);
    for(size_t x = 0; x < 5; x++) {
      naAddLayoutSection(
        NA_LAYOUT_MIN,
        naMakeBorder2D(0, 0, x ? uiMetrics.buttonMargin - pixelReduction : 0, 0));
      for(size_t y = 0; y < 10; y++) {
        size_t index = x * 10 + y;
        naAddLayoutElement(
          con->colorButtons[index],
          y ? uiMetrics.buttonMargin - pixelReduction : 0,
          NA_LAYOUT_MIN);
        naSetLayoutElementContentSize(
          (double)uiMetrics.buttonWidth,
          (double)uiMetrics.buttonWidth);
      }
    }
  naEndLayout();
}



KARO_DEF KaroColorToolsController* karoAllocColorToolsController() {
  KaroColorToolsController* con = naAlloc(KaroColorToolsController);

  con->zone = NA_NULL;

  con->space = naNewSpace();

  for(size_t y = 0; y < 10; y++) {
    for(size_t x = 0; x < 5; x++) {
      size_t index = x * 10 + y;
      con->colorButtons[index] = naNewImageStateButton(
        karoGetColorImageSet((KaroColorId)index, NA_FALSE),
        karoGetColorImageSet((KaroColorId)index, NA_TRUE));
      karo_AddColorToolsButton(con, con->colorButtons[index], naMakePos(0, 0));
    }
  }

  return con;
}



KARO_DEF void karoDeallocColorToolsController(KaroColorToolsController* con) {
  naDelete(con->space);
  naFree(con);
}



KARO_DEF void karoUpdateColorToolsController(KaroColorToolsController* con) {
  if(!con->zone || !naGetUIElementParent(con->space))
    return;

  KaroToolStatus* toolStatus = karoGetZoneToolStatus(con->zone);

  for(size_t i = 0; i < KARO_COLOR_PALETTE_COUNT; ++i) {
    naSetButtonState(con->colorButtons[i], karoGetToolStatusColorId(toolStatus) == i);
  }
}



KARO_DEF void karoRebuildColorToolsControllerAppearance(KaroColorToolsController* con) {
  karo_ReshapeColorToolsControllerController(con);

  for(size_t c = 0; c < KARO_COLOR_PALETTE_COUNT; c++) {
    naSetButtonImage(con->colorButtons[c], karoGetColorImageSet((KaroColorId)c, NA_FALSE));
    naSetButtonImage2(con->colorButtons[c], karoGetColorImageSet((KaroColorId)c, NA_TRUE));
  }
}



KARO_DEF NASpace* karoGetColorToolsControllerSpace(KaroColorToolsController* con) {
  return con->space;
}



KARO_DEF void karoSetColorToolsControllerZone(KaroColorToolsController* con, KaroZone* zone) {
  if(con->zone != zone) {
    con->zone = zone;
    
    naUnsubscribeAllOfReceyver(con);
    
    if(con->zone) {
      naSubscribe(
        karoGetZoneToolStatus(con->zone),
        karoGetToolStatusTopic(),
        colorSelectionChanged,
        con,
        karo_UpdateColorToolsControllerWithMessage);
    }

    karoUpdateColorToolsController(con);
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
