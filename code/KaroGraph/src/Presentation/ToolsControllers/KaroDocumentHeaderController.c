
#include "KaroDocumentHeaderController.h"

#include "NAApp/NAApp.h"
#include "NAUtility/NANotifier.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroPreferences.h"
#include "../../Application/KaroTranslator.h"
#include "../../Business/Zone/KaroZone.h"
#include "../../Business/KaroDocument.h"
#include "../../Business/KaroWork.h"
#include "../../Data/Assets/KaroAsset.h"
#include "../KaroUIManager.h"
#include "../KaroUIMetrics.h"
#include "KaroToolsController.h"



struct KaroDocumentHeaderController{
  KaroZone* zone;

  NASpace* space;
  
  NALabel* documentName;

  NAMenu* fileMenu;
  NAMenuItem* menuItemNew;
  NAMenuItem* menuItemOpen;
  NAMenuItem* menuItemClose;
  NAMenuItem* separator1;
  NAMenuItem* menuItemSave;
  NAMenuItem* menuItemSaveAs;
  NAMenuItem* menuItemSaveAll;

  NAMenu* documentMenu;
  NAMenuItem* menuItemFileSubMenu;
  NAMenuItem* menuItemExport;
  NAMenuItem* menuItemPrint;
  NAMenuItem* separator2;
  NAMenuItem* menuItemAdditionalView;
  NAMenuItem* menuItemCanvas;
  NAMenuItem* menuItemSymbolEditor;
  NAMenuItem* separator3;
  NAMenuItem* menuItemPreferences;
  NAMenuItem* menuItemAbout;
  NAMenuItem* menuItemQuit;

  NAButton* documentButton;
  NAButton* exportButton;
  NAButton* canvasButton;
  NAButton* symbolEditorButton;
  NAButton* preferencesButton;

  NAButton* undoButton;
  NAButton* redoButton;
  
};



KARO_HDEF void karo_UpdateDocumentHeaderControllerWithMessage(NAMessage message) {
  karoUpdateDocumentHeaderController(message.reciever);
}



void karo_PressDocumentHeaderButton(NAReaction reaction) {
  KaroDocumentHeaderController* con = reaction.controller;

  if(reaction.uiElement == con->documentButton) {
    naPresentMenu(con->documentMenu, naGetUIElementRectAbsolute(con->documentButton).pos, con->space);
  }else if (reaction.uiElement == con->exportButton) {
    karoPerformApplicationExport(reaction);
  }else if (reaction.uiElement == con->canvasButton) {
    karoPerformApplicationCanvas(reaction);
  }else if (reaction.uiElement == con->symbolEditorButton) {
    karoPerformApplicationSymbolEditor(reaction);
  }else if (reaction.uiElement == con->preferencesButton) {
    karoPerformApplicationPreferences(reaction);
  }else if (reaction.uiElement == con->undoButton) {
    karoPerformApplicationUndo(reaction);
  }else if (reaction.uiElement == con->redoButton) {
    karoPerformApplicationRedo(reaction);
  }
}



void karo_PressMenuItem(NAReaction reaction) {
  KaroDocumentHeaderController* con = reaction.controller;

  if(reaction.uiElement == con->menuItemNew) {
    karoPerformApplicationNew(reaction);
  }else if(reaction.uiElement == con->menuItemOpen) {
    karoPerformApplicationOpen(reaction);
  }else if(reaction.uiElement == con->menuItemClose) {
    karoPerformApplicationClose(reaction);
  }else if(reaction.uiElement == con->menuItemSave) {
    karoPerformApplicationSave(reaction);
  }else if(reaction.uiElement == con->menuItemSaveAs) {
    karoPerformApplicationSaveAs(reaction);
  }else if(reaction.uiElement == con->menuItemSaveAll) {
    karoPerformApplicationSaveAll(reaction);

  }else if(reaction.uiElement == con->menuItemAdditionalView) {
    karoPerformApplicationNewWorkView(reaction);
  }else if(reaction.uiElement == con->menuItemCanvas) {
    karoPerformApplicationCanvas(reaction);
  }else if(reaction.uiElement == con->menuItemSymbolEditor) {
    karoPerformApplicationSymbolEditor(reaction);

  }else if(reaction.uiElement == con->menuItemExport) {
    karoPerformApplicationExport(reaction);
  }else if(reaction.uiElement == con->menuItemPrint) {
    karoPerformApplicationPrint(reaction);

  }else if(reaction.uiElement == con->menuItemPreferences) {
    karoPerformApplicationPreferences(reaction);
  }else if(reaction.uiElement == con->menuItemAbout) {
    karoPerformApplicationAbout(reaction);
  }else if(reaction.uiElement == con->menuItemQuit) {
    karoPerformApplicationQuit(reaction);
  }
}



void karo_SetDocumentHeaderToolTip(NAReaction reaction) {
  KaroDocumentHeaderController* con = reaction.controller;
  
  if(!karoGetPrefsToolTipsVisible())
    return;

  if(reaction.uiElement == con->documentButton) {
    karoSetStatusStrings(karoTranslate(KaroButtonDocumentToolTip), NA_NULL);
  }else if(reaction.uiElement == con->exportButton) {
    karoSetStatusStrings(karoTranslate(KaroButtonExportToolTip), NA_NULL);
  }else if(reaction.uiElement == con->canvasButton) {
    karoSetStatusStrings(karoTranslate(KaroButtonCanvasToolTip), NA_NULL);
  }else if(reaction.uiElement == con->symbolEditorButton) {
    karoSetStatusStrings(karoTranslate(KaroButtonSymbolEditorToolTip), NA_NULL);
  }else if(reaction.uiElement == con->preferencesButton) {
    karoSetStatusStrings(karoTranslate(KaroButtonPreferencesToolTip), NA_NULL);
  }else if(reaction.uiElement == con->undoButton) {
    karoSetStatusStrings(karoTranslate(KaroMenuItemUndo), NA_NULL);
  }else if(reaction.uiElement == con->redoButton) {
    karoSetStatusStrings(karoTranslate(KaroMenuItemRedo), NA_NULL);
  }
}



void karo_UnsetDocumentHeaderToolTip(NAReaction reaction) {
  NA_UNUSED(reaction);
  karoClearStatusStrings();
}



KARO_DEF void karo_AddDocumentHeaderButton(KaroDocumentHeaderController* con, NAButton* button, NAPos pos, NAReactionCallback pressCallback) {
  naAddSpaceChild(
    con->space,
    button,
    pos,
    naMakeUnchangedSize());
  naAddUIReaction(button, NA_UI_COMMAND_PRESSED, pressCallback, con);
  naAddUIReaction(button, NA_UI_COMMAND_MOUSE_ENTERED, karo_SetDocumentHeaderToolTip, con);
  naAddUIReaction(button, NA_UI_COMMAND_MOUSE_EXITED, karo_UnsetDocumentHeaderToolTip, con);
}



KARO_HDEF NAMenuItem* karo_AddMenuEntry(KaroDocumentHeaderController* con, NAMenu* menu, NAKeyCode keyCode, uint32 keyModifiers) {
  NAMenuItem* item;
  if(keyCode) {
    NAKeyStroke* keyStroke = naNewKeyStroke(keyCode, keyModifiers);
    item = naNewMenuItem(NA_NULL, keyStroke);
    naDelete(keyStroke);
  }else{
    item = naNewMenuItem(NA_NULL, NA_NULL);
  }
  naAddMenuItem(menu, item, NA_NULL);
  naAddUIReaction(item, NA_UI_COMMAND_PRESSED, karo_PressMenuItem, con);
  return item;
}



KARO_HDEF void karo_ReshapeDocumentHeaderController(KaroDocumentHeaderController* con) {
  KaroUIMetrics uiMetrics = karoGetUIMetrics(karoGetPrefsToolsSize());

  naSetUIElementRect(con->space, naMakeRect(
    naMakePos(0, 0),
    naMakeSize((double)uiMetrics.toolsWidth, (double)uiMetrics.buttonVisualWidth + 2 * uiMetrics.largeMargin)));
    
  NARect buttonRect = naMakeRect(
    naMakePos((double)uiMetrics.largeMargin, (double)uiMetrics.largeMargin),
    naMakeSize((double)uiMetrics.buttonWidth, (double)uiMetrics.buttonWidth));

  buttonRect.pos.x = (double)uiMetrics.largeMargin;
  naSetUIElementRect(con->documentButton, buttonRect);
  buttonRect.pos.x = (double)(uiMetrics.largeMargin + 1 * (uiMetrics.buttonVisualWidth + uiMetrics.buttonMargin));
  naSetUIElementRect(con->exportButton, buttonRect);
  buttonRect.pos.x = (double)(uiMetrics.largeMargin + 2 * (uiMetrics.buttonVisualWidth + uiMetrics.buttonMargin));
  naSetUIElementRect(con->canvasButton, buttonRect);
  buttonRect.pos.x = (double)(uiMetrics.largeMargin + 3 * (uiMetrics.buttonVisualWidth + uiMetrics.buttonMargin));
  naSetUIElementRect(con->symbolEditorButton, buttonRect);
  buttonRect.pos.x = (double)(uiMetrics.largeMargin + 4 * (uiMetrics.buttonVisualWidth + uiMetrics.buttonMargin));
  naSetUIElementRect(con->preferencesButton, buttonRect);

  NARect labelRect = naGetUIElementRect(con->documentName);
  labelRect.pos.x = (double)(uiMetrics.toolsWidth - uiMetrics.middleWidth) * .5;
  labelRect.pos.y = (double)(uiMetrics.largeMargin + uiMetrics.textOffsetCenterButton);
  labelRect.size.width = (double)uiMetrics.middleWidth;
  naSetUIElementRect(con->documentName, labelRect);

  buttonRect.pos.x = (double)(uiMetrics.toolsWidth - (uiMetrics.largeMargin + 2 * uiMetrics.buttonVisualWidth + 1 * uiMetrics.buttonMargin));
  naSetUIElementRect(con->undoButton, buttonRect);
  buttonRect.pos.x = (double)(uiMetrics.toolsWidth - (uiMetrics.largeMargin + 1 * uiMetrics.buttonVisualWidth + 0 * uiMetrics.buttonMargin));
  naSetUIElementRect(con->redoButton, buttonRect);
}



KARO_DEF KaroDocumentHeaderController* karoAllocDocumentHeaderController() {
  KaroDocumentHeaderController* con = naAlloc(KaroDocumentHeaderController);

  con->zone = NA_NULL;

  con->space = naNewSpace();
  naSetSpaceAlternateBackground(con->space, NA_TRUE);

  con->documentName = naNewLabel(NA_NULL);
  NAFont* boldFont = naCreateFontWithPreset(NA_FONT_KIND_TITLE, NA_FONT_SIZE_DEFAULT);
  naSetLabelFont(con->documentName, boldFont);
  naRelease(boldFont);
  naSetLabelTextAlignment(con->documentName, NA_ALIGNMENT_CENTER);
  naSetLabelSelectable(con->documentName, NA_FALSE);



  con->fileMenu = naNewMenu();
  con->menuItemNew = karo_AddMenuEntry(con, con->fileMenu, NA_KEYCODE_N, NA_KEY_MODIFIER_COMMAND);
  con->menuItemOpen = karo_AddMenuEntry(con, con->fileMenu, NA_KEYCODE_O, NA_KEY_MODIFIER_COMMAND);
  con->menuItemClose = karo_AddMenuEntry(con, con->fileMenu, NA_KEYCODE_W, NA_KEY_MODIFIER_COMMAND);
  
  con->separator1 = naNewMenuSeparator();
  naAddMenuItem(con->fileMenu, con->separator1, NA_NULL);
  
  con->menuItemSave = karo_AddMenuEntry(con, con->fileMenu, NA_KEYCODE_S, NA_KEY_MODIFIER_COMMAND);
  con->menuItemSaveAs = karo_AddMenuEntry(con, con->fileMenu, NA_KEYCODE_S, NA_KEY_MODIFIER_COMMAND | NA_KEY_MODIFIER_SHIFT);
  con->menuItemSaveAll = karo_AddMenuEntry(con, con->fileMenu, NA_KEYCODE_S, NA_KEY_MODIFIER_COMMAND | NA_KEY_MODIFIER_OPTION);
  


  con->documentMenu = naNewMenu();
  
  con->menuItemAdditionalView = karo_AddMenuEntry(con, con->documentMenu, NA_KEYCODE_N, NA_KEY_MODIFIER_COMMAND | NA_KEY_MODIFIER_SHIFT);
  con->menuItemCanvas = karo_AddMenuEntry(con, con->documentMenu, NA_KEYCODE_I, NA_KEY_MODIFIER_COMMAND);
  con->menuItemSymbolEditor = karo_AddMenuEntry(con, con->documentMenu, NA_KEYCODE_U, NA_KEY_MODIFIER_COMMAND);

  con->separator2 = naNewMenuSeparator();
  naAddMenuItem(con->documentMenu, con->separator2, NA_NULL);

  con->menuItemFileSubMenu = naNewSubmenuItem(NA_NULL, con->fileMenu);
  naAddMenuItem(con->documentMenu, con->menuItemFileSubMenu, NA_NULL);

  con->menuItemExport = karo_AddMenuEntry(con, con->documentMenu, NA_KEYCODE_E, NA_KEY_MODIFIER_COMMAND);
  con->menuItemPrint = karo_AddMenuEntry(con, con->documentMenu, NA_KEYCODE_P, NA_KEY_MODIFIER_COMMAND);

  con->separator3 = naNewMenuSeparator();
  naAddMenuItem(con->documentMenu, con->separator3, NA_NULL);
  
  con->menuItemPreferences = karo_AddMenuEntry(con, con->documentMenu, NA_KEYCODE_COMMA, NA_KEY_MODIFIER_COMMAND);
  con->menuItemAbout = karo_AddMenuEntry(con, con->documentMenu, 0, 0);
  con->menuItemQuit = karo_AddMenuEntry(con, con->documentMenu, NA_KEYCODE_Q, NA_KEY_MODIFIER_COMMAND);



  con->documentButton = naNewImagePushButton(
    karoGetToolImageSet(KARO_TOOL_ASSET_FILE, NA_FALSE));
  con->exportButton = naNewImagePushButton(
    karoGetToolImageSet(KARO_TOOL_ASSET_EXPORT, NA_FALSE));
  con->canvasButton = naNewImagePushButton(
    karoGetToolImageSet(KARO_TOOL_ASSET_CANVAS, NA_FALSE));
  con->symbolEditorButton = naNewImagePushButton(
    karoGetToolImageSet(KARO_TOOL_ASSET_SYMBOL_EDIT, NA_FALSE));
  con->preferencesButton = naNewImagePushButton(
    karoGetToolImageSet(KARO_TOOL_ASSET_PREFERENCES, NA_FALSE));
  con->undoButton = naNewImagePushButton(
    karoGetToolImageSet(KARO_TOOL_ASSET_UNDO, NA_FALSE));
  con->redoButton = naNewImagePushButton(
    karoGetToolImageSet(KARO_TOOL_ASSET_REDO, NA_FALSE));

  karo_AddDocumentHeaderButton(con, con->documentButton,     naMakePos(0, 0), karo_PressDocumentHeaderButton);
  karo_AddDocumentHeaderButton(con, con->exportButton,       naMakePos(0, 0), karo_PressDocumentHeaderButton);
  karo_AddDocumentHeaderButton(con, con->canvasButton,       naMakePos(0, 0), karo_PressDocumentHeaderButton);
  karo_AddDocumentHeaderButton(con, con->symbolEditorButton, naMakePos(0, 0), karo_PressDocumentHeaderButton);
  karo_AddDocumentHeaderButton(con, con->preferencesButton,  naMakePos(0, 0), karo_PressDocumentHeaderButton);
  
  naAddSpaceChild(
    con->space,
    con->documentName,
    naMakePos(0, 0),
    naMakeUnchangedSize());

  karo_AddDocumentHeaderButton(con, con->undoButton, naMakePos(0, 0), karo_PressDocumentHeaderButton);
  karo_AddDocumentHeaderButton(con, con->redoButton, naMakePos(0, 0), karo_PressDocumentHeaderButton);

  karoLocalizeDocumentHeaderController(con);

  return con;
}



KARO_DEF void karoDeallocDocumentHeaderController(KaroDocumentHeaderController* con) {
  naDelete(con->space);
  naDelete(con->documentMenu);
  naFree(con);
}



KARO_DEF void karoLocalizeDocumentHeaderController(KaroDocumentHeaderController* con) {
 naSetMenuItemText(con->menuItemNew, karoTranslate(KaroMenuItemNew));
 naSetMenuItemText(con->menuItemOpen, karoTranslate(KaroMenuItemOpen));
 naSetMenuItemText(con->menuItemClose, karoTranslate(KaroMenuItemClose));
 naSetMenuItemText(con->menuItemSave, karoTranslate(KaroMenuItemSave));
 naSetMenuItemText(con->menuItemSaveAs, karoTranslate(KaroMenuItemSaveAs));
 naSetMenuItemText(con->menuItemSaveAll, karoTranslate(KaroMenuItemSaveAll));

 naSetMenuItemText(con->menuItemAdditionalView, karoTranslate(KaroMenuItemAdditionalView));
 naSetMenuItemText(con->menuItemCanvas, karoTranslate(KaroMenuItemCanvas));
 naSetMenuItemText(con->menuItemSymbolEditor, karoTranslate(KaroMenuItemSymbolEditor));

 naSetMenuItemText(con->menuItemFileSubMenu, karoTranslate(KaroMenuFile));
 naSetMenuItemText(con->menuItemExport, karoTranslate(KaroMenuItemExport));
 naSetMenuItemText(con->menuItemPrint, karoTranslate(KaroMenuItemPrint));
 naSetMenuItemText(con->menuItemPreferences, karoTranslate(KaroMenuItemPreferences));
 naSetMenuItemText(con->menuItemAbout, karoTranslate(KaroMenuItemAbout));
 naSetMenuItemText(con->menuItemQuit, karoTranslate(KaroMenuItemQuitApp));
}



KARO_DEF void karoUpdateDocumentHeaderController(KaroDocumentHeaderController* con) {
  NA_UNUSED(con);
  if(!con->zone) {return;}

  const KaroWork* work = karoGetZoneWorkConst(con->zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(work);
 
  naSetLabelText(con->documentName, karoGetDocumentBaseName(doc));
  
  naSetButtonEnabled(con->undoButton, karoHasWorkUndoItems(work));
  naSetButtonEnabled(con->redoButton, karoHasWorkRedoItems(work));
}



KARO_DEF void karoRebuildDocumentHeaderControllerAppearance(KaroDocumentHeaderController* con) {
  karo_ReshapeDocumentHeaderController(con);

  naSetButtonImage(con->documentButton, karoGetToolImageSet(KARO_TOOL_ASSET_FILE, NA_FALSE));
  naSetButtonImage(con->exportButton, karoGetToolImageSet(KARO_TOOL_ASSET_EXPORT, NA_FALSE));
  naSetButtonImage(con->canvasButton, karoGetToolImageSet(KARO_TOOL_ASSET_CANVAS, NA_FALSE));
  naSetButtonImage(con->symbolEditorButton, karoGetToolImageSet(KARO_TOOL_ASSET_SYMBOL_EDIT, NA_FALSE));
  naSetButtonImage(con->preferencesButton, karoGetToolImageSet(KARO_TOOL_ASSET_PREFERENCES, NA_FALSE));
  naSetButtonImage(con->undoButton, karoGetToolImageSet(KARO_TOOL_ASSET_UNDO, NA_FALSE));
  naSetButtonImage(con->redoButton, karoGetToolImageSet(KARO_TOOL_ASSET_REDO, NA_FALSE));
}



KARO_DEF NASpace* karoGetDocumentHeaderControllerSpace(KaroDocumentHeaderController* con) {
  return con->space;
}



KARO_DEF void karoSetDocumentHeaderControllerZone(KaroDocumentHeaderController* con, KaroZone* zone) {
  if(con->zone != zone) {
    con->zone = zone;
    
    naUnsubscribeAllOfReceyver(con);
    
    if(con->zone) {
      const KaroWork* work = karoGetZoneWorkConst(zone);
      
      naSubscribe(
        work,
        karoGetWorkTopic(),
        undoStackChanged,
        con,
        karo_UpdateDocumentHeaderControllerWithMessage);
    }

    karoUpdateDocumentHeaderController(con);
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
