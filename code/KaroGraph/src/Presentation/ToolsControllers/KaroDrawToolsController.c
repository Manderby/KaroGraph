
#include "KaroDrawToolsController.h"

#include "NAApp/NAApp.h"
#include "NAApp/NAKeyboard.h"
#include "NAApp/NAPreferences.h"
#include "NAUtility/NANotifier.h"
#include "NAUtility/NAString.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroPreferences.h"
#include "../../Application/KaroTranslator.h"
#include "../../Business/KaroToolStatus.h"
#include "../../Business/Zone/KaroZone.h"
#include "../../Data/Assets/KaroAsset.h"
#include "../KaroUIManager.h"
#include "../KaroUIMetrics.h"
#include "KaroToolsController.h"



struct KaroDrawToolsController{
  KaroZone* zone;

  NASpace* space;
 
  NAButton* selectButton;
  NAButton* handButton;
  NAButton* textButton;
  NAButton* drawButton;
  NAButton* eraseButton;
  NAButton* paintButton;

  NAButton* lineButton;
  NAButton* arrowButton;
  NAButton* hexagonButton;
  NAButton* diamondButton;
  NAButton* rectangleButton;
  
  NAButton* zoomOutButton;
  NAButton* centerCanvasButton;
  NAButton* zoomInButton;
  NAButton* gridButton;
  NAButton* crosshairButton;
  NAButton* rulerButton;
};



static KARO_HDEF void karo_UpdateDrawToolsControllerWithMessage(
  NAMessage message)
{
  karoUpdateDrawToolsController(message.reciever);
}



static KARO_HDEF void karo_PressDrawToolsButton(
  NAReaction reaction)
{
  KaroDrawToolsController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroToolStatus* toolStatus = karoGetZoneToolStatus(con->zone);

  if(reaction.uiElement == con->arrowButton) {
    karoSetZoneTool(con->zone, KARO_TOOL_ARROW);
  }else if(reaction.uiElement == con->centerCanvasButton) {
    karoCenterZone(con->zone);
  }else if(reaction.uiElement == con->crosshairButton) {
    NABool switchBit = karoToggleToolStatusCrosshairVisible(toolStatus);
    karoSetPrefsToolsCrosshairVisible(switchBit);
  }else if(reaction.uiElement == con->diamondButton) {
    karoSetZoneTool(con->zone, KARO_TOOL_DIAMOND);
  }else if(reaction.uiElement == con->drawButton) {
    karoSetZoneTool(con->zone, KARO_TOOL_DRAW);
  }else if(reaction.uiElement == con->eraseButton) {
    karoSetZoneTool(con->zone, KARO_TOOL_ERASER);
  }else if(reaction.uiElement == con->gridButton) {
    NABool switchBit = karoToggleToolStatusGridVisible(toolStatus);
    karoSetPrefsToolsGridVisible(switchBit);
  }else if(reaction.uiElement == con->hexagonButton) {
    karoSetZoneTool(con->zone, KARO_TOOL_HEXAGON);
  }else if(reaction.uiElement == con->lineButton) {
    karoSetZoneTool(con->zone, KARO_TOOL_LINE);
  }else if(reaction.uiElement == con->handButton) {
    karoSetZoneTool(con->zone, KARO_TOOL_HAND);
  }else if(reaction.uiElement == con->paintButton) {
    karoSetZoneTool(con->zone, KARO_TOOL_PAINT);
  }else if(reaction.uiElement == con->rectangleButton) {
    karoSetZoneTool(con->zone, KARO_TOOL_RECTANGLE);
  }else if(reaction.uiElement == con->rulerButton) {
    NABool switchBit = karoToggleToolStatusRulerVisible(toolStatus);
    karoSetPrefsToolsRulerVisible(switchBit);
  }else if(reaction.uiElement == con->selectButton) {
    karoSetZoneTool(con->zone, KARO_TOOL_SELECTION);
  }else if(reaction.uiElement == con->textButton) {
    karoSetZoneTool(con->zone, KARO_TOOL_TEXT);
  }else if(reaction.uiElement == con->zoomInButton) {
    karoZoomZoneIn(con->zone);
  }else if(reaction.uiElement == con->zoomOutButton) {
    karoZoomZoneOut(con->zone);
  }
}



static KARO_HDEF const NAUTF8Char* karo_getDrawToolsHint(
  KaroDrawToolsController* con,
  const void* button)
{
  if(button == con->arrowButton) {
    return karoTranslate(KaroButtonArrowToolTip);
  }else if(button == con->centerCanvasButton) {
    return karoTranslate(KaroButtonCenterToolTip);
  }else if(button == con->crosshairButton) {
    return karoTranslate(KaroButtonCrosshairToolTip);
  }else if(button == con->diamondButton) {
    return karoTranslate(KaroButtonDiamondsToolTip);
  }else if(button == con->drawButton) {
    return karoTranslate(KaroButtonDrawToolTip);
  }else if(button == con->eraseButton) {
    return karoTranslate(KaroButtonEraseToolTip);
  }else if(button == con->gridButton) {
    return karoTranslate(KaroButtonGridToolTip);
  }else if(button == con->handButton) {
    return karoTranslate(KaroButtonHandToolTip);
  }else if(button == con->hexagonButton) {
    return karoTranslate(KaroButtonHexagonsToolTip);
  }else if(button == con->lineButton) {
    return karoTranslate(KaroButtonLinesToolTip);
  }else if(button == con->paintButton) {
    return karoTranslate(KaroButtonPaintToolTip);
  }else if(button == con->rectangleButton) {
    return karoTranslate(KaroButtonRectanglesToolTip);
  }else if(button == con->rulerButton) {
    return karoTranslate(KaroButtonRulerToolTip);
  }else if(button == con->selectButton) {
    return karoTranslate(KaroButtonSelectToolTip);
  }else if(button == con->textButton) {
    return karoTranslate(KaroButtonTextToolTip);
  }else if(button == con->zoomInButton) {
    return karoTranslate(KaroButtonZoomInToolTip);
  }else if(button == con->zoomOutButton) {
    return karoTranslate(KaroButtonZoomOutToolTip);
  }
  return NA_NULL;
}



static KARO_HDEF void karo_SetDrawToolsToolTip(
  NAReaction reaction)
{
  KaroDrawToolsController* con = reaction.controller;
  
  if(!karoGetPrefsToolTipsVisible())
    return;

  NAKeyCode shortCutKeyCode = NA_KEYCODE_UNDEFINED;
  const NAUTF8Char* toolTipText = karo_getDrawToolsHint(con, reaction.uiElement);
  
  if      (reaction.uiElement == con->arrowButton) {
    shortCutKeyCode = NA_KEYCODE_A;
  }else if(reaction.uiElement == con->centerCanvasButton) {
    shortCutKeyCode = NA_KEYCODE_NUMPAD_0;
  }else if(reaction.uiElement == con->crosshairButton) {
    shortCutKeyCode = NA_KEYCODE_H;
  }else if(reaction.uiElement == con->diamondButton) {
    shortCutKeyCode = NA_KEYCODE_Q;
  }else if(reaction.uiElement == con->drawButton) {
    shortCutKeyCode = NA_KEYCODE_D;
  }else if(reaction.uiElement == con->eraseButton) {
    shortCutKeyCode = NA_KEYCODE_E;
  }else if(reaction.uiElement == con->gridButton) {
    shortCutKeyCode = NA_KEYCODE_G;
  }else if(reaction.uiElement == con->handButton) {
    shortCutKeyCode = NA_KEYCODE_SPACE;
  }else if(reaction.uiElement == con->hexagonButton) {
    shortCutKeyCode = NA_KEYCODE_W;
  }else if(reaction.uiElement == con->lineButton) {
    shortCutKeyCode = NA_KEYCODE_F;
  }else if(reaction.uiElement == con->paintButton) {
    shortCutKeyCode = NA_KEYCODE_S;
  }else if(reaction.uiElement == con->rectangleButton) {
    shortCutKeyCode = NA_KEYCODE_R;
  }else if(reaction.uiElement == con->rulerButton) {
    shortCutKeyCode = NA_KEYCODE_B;
  }else if(reaction.uiElement == con->selectButton) {
    shortCutKeyCode = NA_KEYCODE_ESCAPE;
  }else if(reaction.uiElement == con->textButton) {
    shortCutKeyCode = NA_KEYCODE_T;
  }else if(reaction.uiElement == con->zoomInButton) {
    shortCutKeyCode = NA_KEYCODE_NUMPAD_PLUS;
  }else if(reaction.uiElement == con->zoomOutButton) {
    shortCutKeyCode = NA_KEYCODE_NUMPAD_MINUS;
  }
  
  if(shortCutKeyCode == 0xff) {
    karoSetStatusStrings(toolTipText, NA_NULL);
  }else{
    NAString* letterString;
    
    switch(shortCutKeyCode) {
    case NA_KEYCODE_SPACE: letterString = naNewStringWithFormat("%s", karoTranslate(KaroSpaceKey)); break;
    case NA_KEYCODE_ESCAPE: letterString = naNewStringWithFormat("%s", karoTranslate(KaroEscKey)); break;
    case NA_KEYCODE_NUMPAD_MINUS: letterString = naNewStringWithFormat("%s-", karoTranslate(KaroCommandSymbol)); break;
    case NA_KEYCODE_NUMPAD_PLUS: letterString = naNewStringWithFormat("%s+", karoTranslate(KaroCommandSymbol)); break;
    case NA_KEYCODE_NUMPAD_0: letterString = naNewStringWithFormat("%s0", karoTranslate(KaroCommandSymbol)); break;
    default:
      {
        NAKeyStroke* stroke = naNewKeyStroke(shortCutKeyCode, NA_KEY_MODIFIER_NONE);
        NAString* keyStrokeString = naNewStringWithKeyStroke(stroke);
        letterString = naNewStringWithFormat(
          "%s",
          naConvertUTF8CharToUppercase(naGetStringUTF8Pointer(keyStrokeString)));
        naDelete(keyStrokeString);
        naDelete(stroke);
        break;
      }
    }
    
    NAString* toolTipString = naNewStringWithFormat(
      "%s (%s)",
      toolTipText,
      naGetStringUTF8Pointer(letterString));
      
    karoSetStatusStrings(naGetStringUTF8Pointer(toolTipString), NA_NULL);
    naDelete(toolTipString);
    naDelete(letterString);
  }
}



static KARO_HDEF void karo_UnsetDrawToolsToolTip(
  NAReaction reaction)
{
  NA_UNUSED(reaction);
  karoClearStatusStrings();
}



static KARO_HDEF KARO_HDEF void karo_AddDrawToolsButton(
  KaroDrawToolsController* con,
  NAButton* button)
{
  naAddSpaceChild(
    con->space,
    button,
    naMakePos(0, 0),
    naMakeUnchangedSize());
  naAddUIReaction(button, NA_UI_COMMAND_PRESSED, karo_PressDrawToolsButton, con);
  naAddUIReaction(button, NA_UI_COMMAND_MOUSE_ENTERED, karo_SetDrawToolsToolTip, con);
  naAddUIReaction(button, NA_UI_COMMAND_MOUSE_EXITED, karo_UnsetDrawToolsToolTip, con);
}



KARO_DEF KaroDrawToolsController* karoAllocDrawToolsController() {
  KaroDrawToolsController* con = naAlloc(KaroDrawToolsController);

  con->zone = NA_NULL;
  con->space = naNewSpace();

  con->arrowButton        = naNewImageStateButton(NA_NULL, NA_NULL);
  con->centerCanvasButton = naNewImageStateButton(NA_NULL, NA_NULL);
  con->crosshairButton    = naNewImageStateButton(NA_NULL, NA_NULL);
  con->diamondButton      = naNewImageStateButton(NA_NULL, NA_NULL);
  con->drawButton         = naNewImageStateButton(NA_NULL, NA_NULL);
  con->eraseButton        = naNewImageStateButton(NA_NULL, NA_NULL);
  con->gridButton         = naNewImageStateButton(NA_NULL, NA_NULL);
  con->handButton         = naNewImageStateButton(NA_NULL, NA_NULL);
  con->hexagonButton      = naNewImageStateButton(NA_NULL, NA_NULL);
  con->lineButton         = naNewImageStateButton(NA_NULL, NA_NULL);
  con->paintButton        = naNewImageStateButton(NA_NULL, NA_NULL);
  con->rectangleButton    = naNewImageStateButton(NA_NULL, NA_NULL);
  con->rulerButton        = naNewImageStateButton(NA_NULL, NA_NULL);
  con->selectButton       = naNewImageStateButton(NA_NULL, NA_NULL);
  con->textButton         = naNewImageStateButton(NA_NULL, NA_NULL);
  con->zoomInButton       = naNewImageStateButton(NA_NULL, NA_NULL);
  con->zoomOutButton      = naNewImageStateButton(NA_NULL, NA_NULL);

  karo_AddDrawToolsButton(con, con->arrowButton);
  karo_AddDrawToolsButton(con, con->centerCanvasButton);
  karo_AddDrawToolsButton(con, con->crosshairButton);
  karo_AddDrawToolsButton(con, con->diamondButton);
  karo_AddDrawToolsButton(con, con->drawButton);
  karo_AddDrawToolsButton(con, con->eraseButton);
  karo_AddDrawToolsButton(con, con->gridButton);
  karo_AddDrawToolsButton(con, con->handButton);
  karo_AddDrawToolsButton(con, con->hexagonButton);
  karo_AddDrawToolsButton(con, con->lineButton);
  karo_AddDrawToolsButton(con, con->paintButton);
  karo_AddDrawToolsButton(con, con->rectangleButton);
  karo_AddDrawToolsButton(con, con->rulerButton);
  karo_AddDrawToolsButton(con, con->selectButton);
  karo_AddDrawToolsButton(con, con->textButton);
  karo_AddDrawToolsButton(con, con->zoomInButton);
  karo_AddDrawToolsButton(con, con->zoomOutButton);

  karoLocalizeDrawToolsController(con);

  return con;
}



KARO_DEF void karoDeallocDrawToolsController(
  KaroDrawToolsController* con)
{
  naDelete(con->space);
  naFree(con);
}



static KARO_HDEF void karo_LocalizeDrawToolsButton(
  KaroDrawToolsController* con,
  NAButton* button)
{
  naSetButtonHint(button, karo_getDrawToolsHint(con, button));
}



KARO_DEF void karoLocalizeDrawToolsController(
  KaroDrawToolsController* con)
{
  karo_LocalizeDrawToolsButton(con, con->arrowButton);
  karo_LocalizeDrawToolsButton(con, con->centerCanvasButton);
  karo_LocalizeDrawToolsButton(con, con->crosshairButton);
  karo_LocalizeDrawToolsButton(con, con->diamondButton);
  karo_LocalizeDrawToolsButton(con, con->drawButton);
  karo_LocalizeDrawToolsButton(con, con->eraseButton);
  karo_LocalizeDrawToolsButton(con, con->gridButton);
  karo_LocalizeDrawToolsButton(con, con->handButton);
  karo_LocalizeDrawToolsButton(con, con->hexagonButton);
  karo_LocalizeDrawToolsButton(con, con->lineButton);
  karo_LocalizeDrawToolsButton(con, con->paintButton);
  karo_LocalizeDrawToolsButton(con, con->rectangleButton);
  karo_LocalizeDrawToolsButton(con, con->rulerButton);
  karo_LocalizeDrawToolsButton(con, con->selectButton);
  karo_LocalizeDrawToolsButton(con, con->textButton);
  karo_LocalizeDrawToolsButton(con, con->zoomInButton);
  karo_LocalizeDrawToolsButton(con, con->zoomOutButton);
}



static KARO_HDEF void karo_ReshapeDrawToolsController(
  KaroDrawToolsController* con)
{
  KaroUIMetrics uiMetrics = karoGetUIMetrics(karoGetPrefsToolsSize());
 
  double left = (double)((uiMetrics.middleWidth - 5 * uiMetrics.buttonVisualWidth - 4 * uiMetrics.buttonMargin) / 2);
  double buttonSpacing = (double)(uiMetrics.buttonVisualWidth + uiMetrics.buttonMargin);

  naSetUIElementRect(con->space, naMakeRect(
    naMakePos(0, 0),
    naMakeSize((double)uiMetrics.middleWidth, (double)uiMetrics.detailHeight)));

  NARect buttonRect;
  buttonRect.size = uiMetrics.buttonSize;
  buttonRect.pos.y = uiMetrics.detailHeight - uiMetrics.largeMargin - uiMetrics.buttonVisualWidth - buttonSpacing;

  buttonRect.pos.x = left + 1 * buttonSpacing;
  naSetUIElementRect(con->selectButton, buttonRect);
  buttonRect.pos.x = left + 2 * buttonSpacing;
  naSetUIElementRect(con->handButton, buttonRect);
  buttonRect.pos.x = left + 3 * buttonSpacing;
  naSetUIElementRect(con->textButton, buttonRect);

  buttonRect.pos.y = buttonRect.pos.y - buttonSpacing;

  buttonRect.pos.x = left + 1 * buttonSpacing;
  naSetUIElementRect(con->drawButton, buttonRect);
  buttonRect.pos.x = left + 2 * buttonSpacing;
  naSetUIElementRect(con->eraseButton, buttonRect);
  buttonRect.pos.x = left + 3 * buttonSpacing;
  naSetUIElementRect(con->paintButton, buttonRect);

  buttonRect.pos.y = buttonRect.pos.y - 2 * buttonSpacing;

  buttonRect.pos.x = left + 1 * buttonSpacing;
  naSetUIElementRect(con->lineButton, buttonRect);
  buttonRect.pos.x = left + 3 * buttonSpacing;
  naSetUIElementRect(con->arrowButton, buttonRect);

  buttonRect.pos.y = buttonRect.pos.y - buttonSpacing;

  buttonRect.pos.x = left + 1 * buttonSpacing;
  naSetUIElementRect(con->hexagonButton, buttonRect);
  buttonRect.pos.x = left + 2 * buttonSpacing;
  naSetUIElementRect(con->diamondButton, buttonRect);
  buttonRect.pos.x = left + 3 * buttonSpacing;
  naSetUIElementRect(con->rectangleButton, buttonRect);

  buttonRect.pos.y = buttonRect.pos.y - 2 * buttonSpacing;

  buttonRect.pos.x = left + 1 * buttonSpacing;
  naSetUIElementRect(con->zoomOutButton, buttonRect);
  buttonRect.pos.x = left + 2 * buttonSpacing;
  naSetUIElementRect(con->centerCanvasButton, buttonRect);
  buttonRect.pos.x = left + 3 * buttonSpacing;
  naSetUIElementRect(con->zoomInButton, buttonRect);

  buttonRect.pos.y = buttonRect.pos.y - buttonSpacing;

  buttonRect.pos.x = left + 1 * buttonSpacing;
  naSetUIElementRect(con->gridButton, buttonRect);
  buttonRect.pos.x = left + 2 * buttonSpacing;
  naSetUIElementRect(con->crosshairButton, buttonRect);
  buttonRect.pos.x = left + 3 * buttonSpacing;
  naSetUIElementRect(con->rulerButton, buttonRect);
}



static KARO_HDEF void karo_RebuildDrawToolsButtonImage(
  NAButton* button,
  KaroToolAssetId assetId)
{
  naSetButtonImage (button, karoGetToolImageSet(assetId, NA_FALSE));
  naSetButtonImage2(button, karoGetToolImageSet(assetId, NA_TRUE));
}



KARO_DEF void karoRebuildDrawToolsControllerAppearance(
  KaroDrawToolsController* con)
{
  karo_ReshapeDrawToolsController(con);

  karo_RebuildDrawToolsButtonImage(con->arrowButton,        KARO_TOOL_ASSET_ARROW);
  karo_RebuildDrawToolsButtonImage(con->centerCanvasButton, KARO_TOOL_ASSET_CENTER_CANVAS);
  karo_RebuildDrawToolsButtonImage(con->crosshairButton,    KARO_TOOL_ASSET_CROSSHAIR);
  karo_RebuildDrawToolsButtonImage(con->diamondButton,      KARO_TOOL_ASSET_DIAMOND_1);
  karo_RebuildDrawToolsButtonImage(con->drawButton,         KARO_TOOL_ASSET_DRAW);
  karo_RebuildDrawToolsButtonImage(con->eraseButton,        KARO_TOOL_ASSET_ERASER);
  karo_RebuildDrawToolsButtonImage(con->gridButton,         KARO_TOOL_ASSET_GRID);
  karo_RebuildDrawToolsButtonImage(con->handButton,         KARO_TOOL_ASSET_HAND);
  karo_RebuildDrawToolsButtonImage(con->hexagonButton,      KARO_TOOL_ASSET_HEXAGON_1);
  karo_RebuildDrawToolsButtonImage(con->lineButton,         KARO_TOOL_ASSET_LINE_1);
  karo_RebuildDrawToolsButtonImage(con->paintButton,        KARO_TOOL_ASSET_PAINT);
  karo_RebuildDrawToolsButtonImage(con->rectangleButton,    KARO_TOOL_ASSET_RECTANGLE_1);
  karo_RebuildDrawToolsButtonImage(con->rulerButton,        KARO_TOOL_ASSET_RULER);
  karo_RebuildDrawToolsButtonImage(con->selectButton,       KARO_TOOL_ASSET_SELECT_DRAG);
  karo_RebuildDrawToolsButtonImage(con->textButton,         KARO_TOOL_ASSET_TEXT);
  karo_RebuildDrawToolsButtonImage(con->zoomInButton,       KARO_TOOL_ASSET_ZOOM_IN);
  karo_RebuildDrawToolsButtonImage(con->zoomOutButton,      KARO_TOOL_ASSET_ZOOM_OUT);
}



KARO_DEF void karoUpdateDrawToolsController(
  KaroDrawToolsController* con)
{
  if(!con->zone) {return;}

  KaroTool tool = karoGetZoneTool(con->zone);
  KaroToolStatus* toolStatus = karoGetZoneToolStatus(con->zone);

  NABool crosshairVisible = karoGetToolStatusCrosshairVisible(toolStatus);
  NABool gridVisible = karoGetToolStatusGridVisible(toolStatus);
  NABool rulerVisible = karoGetToolStatusRulerVisible(toolStatus);

  naSetButtonState(con->arrowButton,     tool == KARO_TOOL_ARROW);
  // centerCanvasButton has no state
  naSetButtonState(con->crosshairButton, crosshairVisible);
  naSetButtonState(con->diamondButton,   tool == KARO_TOOL_DIAMOND);
  naSetButtonState(con->drawButton,      tool == KARO_TOOL_DRAW);
  naSetButtonState(con->eraseButton,     tool == KARO_TOOL_ERASER);
  naSetButtonState(con->gridButton,      gridVisible);
  naSetButtonState(con->handButton,      tool == KARO_TOOL_HAND);
  naSetButtonState(con->hexagonButton,   tool == KARO_TOOL_HEXAGON);
  naSetButtonState(con->lineButton,      tool == KARO_TOOL_LINE);
  naSetButtonState(con->paintButton,     tool == KARO_TOOL_PAINT);
  naSetButtonState(con->rectangleButton, tool == KARO_TOOL_RECTANGLE);
  naSetButtonState(con->rulerButton,     rulerVisible);
  naSetButtonState(con->selectButton,    tool == KARO_TOOL_SELECTION);
  naSetButtonState(con->textButton,      tool == KARO_TOOL_TEXT);
  // zoomInButton has no state
  // zoomOutButton has no state
}



KARO_DEF void karoSetDrawToolsControllerZone(
  KaroDrawToolsController* con,
  KaroZone* zone)
{
  if(con->zone != zone) {
    con->zone = zone;
    
    naUnsubscribeAllOfReceyver(con);
    
    if(con->zone) {
      naSubscribe(
        karoGetZoneToolStatus(con->zone),
        karoGetToolStatusTopic(),
        toolSelectionChanged,
        con,
        karo_UpdateDrawToolsControllerWithMessage);
      naSubscribe(
        karoGetZoneToolStatus(con->zone),
        karoGetToolStatusTopic(),
        visualHelperChanged,
        con,
        karo_UpdateDrawToolsControllerWithMessage);
    }

    karoUpdateDrawToolsController(con);
  }
}



KARO_DEF NASpace* karoGetDrawToolsControllerSpace(
  KaroDrawToolsController* con)
{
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
