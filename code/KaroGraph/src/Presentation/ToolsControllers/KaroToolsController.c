
#include "KaroToolsController.h"

#include "NAApp/NAApp.h"
#include "NAVisual/NAColor.h"
#include "NAUtility/NANotifier.h"
#include "NAApp/NAPreferences.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroModalInfo.h"
#include "../../Application/KaroPreferences.h"
#include "../../Application/KaroTranslator.h"
#include "../../Business/Zone/KaroTextCursor.h"
#include "../../Business/Zone/KaroZone.h"
#include "../../Business/KaroCanvas.h"
#include "../../Business/KaroDocument.h"
#include "../../Business/KaroToolStatus.h"
#include "../../Business/KaroWork.h"
#include "../KaroColor.h"
#include "../KaroUIManager.h"
#include "../KaroUIMetrics.h"
#include "KaroAboutController.h"
#include "KaroCanvasController.h"
#include "KaroColorToolsController.h"
#include "KaroDocumentHeaderController.h"
#include "KaroDrawToolsController.h"
#include "KaroExportController.h"
#include "KaroDocumentController.h"
#include "KaroPreferencesController.h"
#include "KaroProgressController.h"
#include "KaroQuickToolsController.h"
#include "KaroSymbolEditController.h"
#include "KaroSymbolToolsController.h"



struct KaroToolsController{
  KaroZone* zone;

  NAWindow* window;

  KaroInteractionStatus currentStatus;
  KaroExportFormat currentExportFormat;

  KaroAboutController* aboutController;
  KaroCanvasController* canvasController;
  KaroColorToolsController* colorToolsController;
  KaroDocumentHeaderController* documentHeaderController;
  KaroDrawToolsController* drawToolsController;
  KaroExportController* exportController;
  KaroDocumentController* newDocumentController;
  KaroPreferencesController* preferencesController;
  KaroProgressController* progressController;
  KaroQuickToolsController* quickToolsController;
  KaroSymbolEditController* symbolEditController;
  KaroSymbolToolsController* symbolToolsController;
};


static KARO_HAPI void karo_ReshapeGraphicalViews(NAReaction reaction);



KARO_HDEF void karo_UpdateToolsControllerWithMessage(NAMessage message) {
  karoUpdateToolsController(message.reciever);
}



void karoApplicationZoomInShortcutPressed(NAReaction reaction) {
  KaroToolsController* con = reaction.controller;
  if(!con || !con->zone) {return;}

  karoZoomZoneIn(con->zone);
}



void karoApplicationZoomOutShortcutPressed(NAReaction reaction) {
  KaroToolsController* con = reaction.controller;
  if(!con || !con->zone) {return;}
  
  karoZoomZoneOut(con->zone);
}



void karoApplicationCenterShortcutPressed(NAReaction reaction) {
  KaroToolsController* con = reaction.controller;
  if(!con || !con->zone) {return;}
  
  karoCenterZone(con->zone);
}



KARO_DEF KaroToolsController* karoAllocToolsController(const KaroUIManager* uiManager) {
  KaroToolsController* con = naAlloc(KaroToolsController);
  
  KaroUIMetrics uiMetrics = karoGetUIMetrics(karoGetPrefsToolsSize());

  con->zone = NA_NULL;

  const NAScreen* screen = karoGetUIManagerActiveScreen(uiManager);
  NARect screenRect = naGetScreenUsableRect(screen);
  double distanceFromLeft = screenRect.pos.x + screenRect.size.width / 2. - uiMetrics.toolsWidth / 2.;
  double distanceFromBottom = screenRect.pos.y + uiMetrics.distanceFromScreenBottom;

  con->window = naNewWindow(
    "",
    naMakeRectS(
      distanceFromLeft,
      distanceFromBottom,
      (double)uiMetrics.toolsWidth,
      (double)uiMetrics.barHeight),
    NA_WINDOW_FIXED_SIZE | NA_WINDOW_AUXILIARY | NA_WINDOW_TITLELESS | NA_WINDOW_NON_CLOSEABLE | NA_WINDOW_NON_MINIATURIZEABLE);
  
  con->currentStatus = (KaroInteractionStatus)-1;
  con->currentExportFormat = (KaroExportFormat)-1;

  con->aboutController = karoAllocAboutController();
  con->canvasController = karoAllocCanvasController();
  con->colorToolsController = karoAllocColorToolsController();
  con->documentHeaderController = karoAllocDocumentHeaderController();
  con->exportController = karoAllocExportController();
  con->drawToolsController = karoAllocDrawToolsController();
  con->newDocumentController = karoAllocDocumentController();
  con->preferencesController = karoAllocPreferencesController();
  con->progressController = karoAllocProgressController();
  con->quickToolsController = karoAllocQuickToolsController();
  con->symbolEditController = karoAllocSymbolEditController();
  con->symbolToolsController = karoAllocSymbolToolsController();

  karoRebuildToolsControllerAppearance(con);
  karoUpdateToolsController(con);

  NAKeyStroke* plusShortcut = naNewKeyStroke(NA_KEYCODE_EQUAL, NA_KEY_MODIFIER_COMMAND);
  naAddUIKeyboardShortcut(naGetApplication(), plusShortcut, karoApplicationZoomInShortcutPressed, con);
  NAKeyStroke* plusShortcut2 = naNewKeyStroke(NA_KEYCODE_NUMPAD_PLUS, NA_KEY_MODIFIER_COMMAND);
  naAddUIKeyboardShortcut(naGetApplication(), plusShortcut2, karoApplicationZoomInShortcutPressed, con);
  NAKeyStroke* minusShortcut = naNewKeyStroke(NA_KEYCODE_MINUS, NA_KEY_MODIFIER_COMMAND);
  naAddUIKeyboardShortcut(naGetApplication(), minusShortcut, karoApplicationZoomOutShortcutPressed, con);
  NAKeyStroke* minusShortcut2 = naNewKeyStroke(NA_KEYCODE_NUMPAD_MINUS, NA_KEY_MODIFIER_COMMAND);
  naAddUIKeyboardShortcut(naGetApplication(), minusShortcut2, karoApplicationZoomOutShortcutPressed, con);
  NAKeyStroke* centerShortcut = naNewKeyStroke(NA_KEYCODE_0, NA_KEY_MODIFIER_COMMAND);
  naAddUIKeyboardShortcut(naGetApplication(), centerShortcut, karoApplicationCenterShortcutPressed, con);
  NAKeyStroke* centerShortcut2 = naNewKeyStroke(NA_KEYCODE_NUMPAD_0, NA_KEY_MODIFIER_COMMAND);
  naAddUIKeyboardShortcut(naGetApplication(), centerShortcut2, karoApplicationCenterShortcutPressed, con);

  naAddUIReaction(con->window, NA_UI_COMMAND_RESHAPE, karo_ReshapeGraphicalViews, con);

  naShowWindow(con->window);
  return con;
}



KARO_DEF void karoDeallocToolsController(KaroToolsController* con) {
  
  naRemoveAllSpaceChilds(naGetWindowContentSpace(con->window));

  karoDeallocAboutController(con->aboutController);
  karoDeallocCanvasController(con->canvasController);
  karoDeallocColorToolsController(con->colorToolsController);
  karoDeallocDocumentHeaderController(con->documentHeaderController);
  karoDeallocDrawToolsController(con->drawToolsController);
  karoDeallocExportController(con->exportController);
  karoDeallocDocumentController(con->newDocumentController);
  karoDeallocPreferencesController(con->preferencesController);
  karoDeallocProgressController(con->progressController);
  karoDeallocQuickToolsController(con->quickToolsController);
  karoDeallocSymbolEditController(con->symbolEditController);
  karoDeallocSymbolToolsController(con->symbolToolsController);

  naDelete(con->window);
  naFree(con);
}



void karoSetToolsControllerSize(KaroToolsController* con, NASize size) {
  NARect rect = naGetUIElementRect(con->window);
  rect.pos.x += (rect.size.width - size.width) * .5;
  rect.size = size;
  naSetUIElementRect(con->window, rect);
}



KARO_DEF void karo_ReshapeToolsController(
  KaroToolsController* con)
{
  const KaroModalInfo* modalInfo = karoGetZoneModalInfo(con->zone);
  KaroInteractionStatus newStatus = karoGetModalInfoInteractionStatus(modalInfo);
  KaroUIMetrics uiMetrics = karoGetUIMetrics(karoGetPrefsToolsSize());

  NASpace* contentSpace = naGetWindowContentSpace(con->window);
  
  // Remove all subviews:
  naRemoveAllSpaceChilds(contentSpace);
  NABool toolsBecomeKey = NA_FALSE;
  
  // Add the subviews anew
  switch(newStatus) {
  case KARO_INTERACTION_STATUS_ABOUT:
    {
      NASpace* aboutSpace = karoGetAboutControllerSpace(con->aboutController);
      NARect aboutRect = naGetUIElementRect(aboutSpace);
      karoSetToolsControllerSize(con, naMakeSize(
        aboutRect.size.width,
        aboutRect.size.height));
      naAddSpaceChild(
        contentSpace,
        aboutSpace,
        naMakePos(0, 0),
        naMakeUnchangedSize());
      toolsBecomeKey = NA_TRUE;
    }
    break;
  case KARO_INTERACTION_STATUS_PREFERENCES:
    {
      NASpace* preferencesSpace = karoGetPreferencesControllerSpace(con->preferencesController);
      NARect preferencesRect = naGetUIElementRect(preferencesSpace);
      karoSetToolsControllerSize(con, naMakeSize(
        preferencesRect.size.width,
        preferencesRect.size.height));
      naAddSpaceChild(
        contentSpace,
        preferencesSpace,
        naMakePos(0, 0),
        naMakeUnchangedSize());
      toolsBecomeKey = NA_TRUE;
    }
    break;
  case KARO_INTERACTION_STATUS_CANVAS:
    {
      NASpace* canvasSpace = karoGetCanvasControllerSpace(con->canvasController);
      NARect canvasRect = naGetUIElementRect(canvasSpace);
      karoSetToolsControllerSize(con, naMakeSize(
        canvasRect.size.width,
        canvasRect.size.height));
      naAddSpaceChild(
        contentSpace,
        canvasSpace,
        naMakePos(0, 0),
        naMakeUnchangedSize());
      toolsBecomeKey = NA_TRUE;
    }
    break;
  case KARO_INTERACTION_STATUS_SYMBOL_EDIT:
    {
      NASpace* symbolEditSpace = karoGetSymbolEditControllerSpace(con->symbolEditController);
      NARect symbolEditRect = naGetUIElementRect(symbolEditSpace);
      karoSetToolsControllerSize(con, naMakeSize(
        symbolEditRect.size.width,
        symbolEditRect.size.height));
      naAddSpaceChild(
        contentSpace,
        symbolEditSpace,
        naMakePos(0, 0),
        naMakeUnchangedSize());
      toolsBecomeKey = NA_TRUE;
    }
    break;
  case KARO_INTERACTION_STATUS_EXPORT:
    {
      NASpace* exportSpace = karoGetExportControllerSpace(con->exportController);
      NARect exportRect = naGetUIElementRect(exportSpace);
      karoSetToolsControllerSize(con, naMakeSize(
        exportRect.size.width,
        exportRect.size.height));
      naAddSpaceChild(
        contentSpace,
        exportSpace,
        naMakePos(0, 0),
        naMakeUnchangedSize());
      toolsBecomeKey = NA_TRUE;
    }
    break;
  case KARO_INTERACTION_STATUS_EXPANDED:
    {
      NASpace* quickToolsSpace = karoGetQuickToolsControllerSpace(con->quickToolsController);
      NARect quickToolsRect = naGetUIElementRect(quickToolsSpace);
      NASpace* symbolToolsSpace = karoGetSymbolToolsControllerSpace(con->symbolToolsController);
      NARect symbolToolsRect = naGetUIElementRect(symbolToolsSpace);
      NASpace* drawToolsSpace = karoGetDrawToolsControllerSpace(con->drawToolsController);
      NARect drawToolsRect = naGetUIElementRect(drawToolsSpace);
      NASpace* colorToolsSpace = karoGetColorToolsControllerSpace(con->colorToolsController);
      NARect colorToolsRect = naGetUIElementRect(colorToolsSpace);
      NASpace* documentHeaderSpace = karoGetDocumentHeaderControllerSpace(con->documentHeaderController);
      NARect documentHeaderRect = naGetUIElementRect(documentHeaderSpace);
      karoSetToolsControllerSize(con, naMakeSize(
        quickToolsRect.size.width,
        quickToolsRect.size.height + symbolToolsRect.size.height + documentHeaderRect.size.height));
      naAddSpaceChild(
        contentSpace,
        quickToolsSpace,
        naMakePos(0, 0),
        naMakeUnchangedSize());
      naAddSpaceChild(
        contentSpace,
        symbolToolsSpace,
        naMakePos(0, quickToolsRect.size.height),
        naMakeUnchangedSize());
      naAddSpaceChild(
        contentSpace,
        drawToolsSpace,
        naMakePos(symbolToolsRect.size.width, quickToolsRect.size.height),
        naMakeUnchangedSize());
      naAddSpaceChild(
        contentSpace,
        colorToolsSpace,
        naMakePos(colorToolsRect.size.width + drawToolsRect.size.width, quickToolsRect.size.height),
        naMakeUnchangedSize());
      naAddSpaceChild(
        contentSpace,
        documentHeaderSpace,
        naMakePos(0, quickToolsRect.size.height + symbolToolsRect.size.height),
        naMakeUnchangedSize());
    }
    break;
  case KARO_INTERACTION_STATUS_CONDENSED:
    karoSetToolsControllerSize(con, naMakeSize((double)uiMetrics.toolsWidth, (double)uiMetrics.barHeight));
    naAddSpaceChild(
      contentSpace,
      karoGetQuickToolsControllerSpace(con->quickToolsController),
      naMakePos(0, 0),
      naMakeUnchangedSize());
    break;
  case KARO_INTERACTION_STATUS_PROGRESS:
    toolsBecomeKey = NA_TRUE; // Set to true such that upon startup, we do not
                              // get warnings.
    karoSetToolsControllerSize(con, naMakeSize((double)uiMetrics.toolsWidth, (double)uiMetrics.barHeight));
    naAddSpaceChild(
      contentSpace,
      karoGetProgressControllerSpace(con->progressController),
      naMakePos(0, 0),
      naMakeUnchangedSize());
    break;
  default:
    karoSetToolsControllerSize(con, naMakeSize((double)uiMetrics.toolsWidth, (double)uiMetrics.barHeight));
    naAddSpaceChild(
      contentSpace,
      karoGetDocumentControllerSpace(con->newDocumentController),
      naMakePos(0, 0),
      naMakeUnchangedSize());
    break;
  }
  
  naSetWindowAcceptsKeyboardReactions(con->window, toolsBecomeKey);
  
  if(toolsBecomeKey) {
    naShowWindow(con->window);
  }else{
    if(con->zone) {karoAscendZoneWindow(con->zone);}
  }
}



static KARO_HDEF void karo_ReshapeGraphicalViews(NAReaction reaction) {
  KaroToolsController* con = (KaroToolsController*)reaction.controller; 
  karoRebuildToolsControllerAppearance(con);
}



KARO_DEF void karoRebuildToolsControllerAppearance(
  KaroToolsController* con)
{
  NABool toolsDark = NA_TRUE;
  KaroToolsAppearance toolsAppearance = karoGetPrefsToolsAppearance();  
  if(toolsAppearance == KARO_TOOLS_APPEARANCE_LIGHT) {
    toolsDark = NA_FALSE;
    naSetWindowSkin(con->window, NA_SKIN_LIGHT);
  }else if(toolsAppearance == KARO_TOOLS_APPEARANCE_DARK) {
    toolsDark = NA_TRUE;
    naSetWindowSkin(con->window, NA_SKIN_DARK);
  }else if(toolsAppearance == KARO_TOOLS_APPEARANCE_SYSTEM) {
    toolsDark = naGetCurrentSkin() == NA_SKIN_DARK;
    naSetWindowSkin(con->window, NA_SKIN_SYSTEM);
  }
    
  NARect windowRect = naGetUIElementRect(con->window);
  
  NASpace* contentSpace = naGetWindowContentSpace(con->window);
  NAColor backgroundColor;
  const float* backColor = karoGetColorRGBA(toolsDark
    ? KARO_COLOR_TOOLS_BACKGROUND_DARK
    : KARO_COLOR_TOOLS_BACKGROUND_LIGHT);
  naFillColorWithSRGBv(&backgroundColor, backColor);
  naSetSpaceBackgroundColor(contentSpace, &backgroundColor);
  NARect contentRect = windowRect;
  contentRect.pos.x = 0;
  contentRect.pos.y = 0.;
  naSetUIElementRect(contentSpace, contentRect);
  
  karoRebuildAboutControllerAppearance(con->aboutController);
  karoRebuildCanvasControllerAppearance(con->canvasController);
  karoRebuildColorToolsControllerAppearance(con->colorToolsController);
  karoRebuildDrawToolsControllerAppearance(con->drawToolsController);
  karoRebuildDocumentHeaderControllerAppearance(con->documentHeaderController);
  karoRebuildExportControllerAppearance(con->exportController);
  karoRebuildPreferencesControllerAppearance(con->preferencesController);
  karoRebuildQuickToolsControllerAppearance(con->quickToolsController);
  karoRebuildSymbolEditControllerAppearance(con->symbolEditController);
  karoRebuildSymbolToolsControllerAppearance(con->symbolToolsController);

  karo_ReshapeToolsController(con);
}



KARO_HDEF void karo_LocalizeToolsTitleController(KaroToolsController* con) {
  const KaroModalInfo* modalInfo = karoGetZoneModalInfo(con->zone);
  KaroInteractionStatus newStatus = karoGetModalInfoInteractionStatus(modalInfo);

  switch(newStatus) {
  case KARO_INTERACTION_STATUS_SYMBOL_EDIT:
  default:
    break;
  }
}



KARO_DEF void karoLocalizeToolsController(
  KaroToolsController* con)
{
  karoLocalizeAboutController(con->aboutController);
  karoLocalizeCanvasController(con->canvasController);
  karoLocalizeDocumentController(con->newDocumentController);
  karoLocalizeDocumentHeaderController(con->documentHeaderController);
  karoLocalizeDrawToolsController(con->drawToolsController);
  karoLocalizeExportController(con->exportController);
  karoLocalizePreferencesController(con->preferencesController);
  karoLocalizeSymbolEditController(con->symbolEditController);

  karo_LocalizeToolsTitleController(con);
}



void karoUpdateToolsController(KaroToolsController* con) {
  const KaroModalInfo* modalInfo = karoGetZoneModalInfo(con->zone);
  
  KaroInteractionStatus newStatus = karoGetModalInfoInteractionStatus(modalInfo);
  KaroExportFormat exportFormat = karoGetPrefsExportFormat();

  if(newStatus != con->currentStatus || exportFormat != con->currentExportFormat) {
    con->currentStatus = newStatus;
    con->currentExportFormat = exportFormat;

    karo_ReshapeToolsController(con);
  }
  
  switch(newStatus) {
  case KARO_INTERACTION_STATUS_ABOUT:
    karoUpdateAboutController(con->aboutController);
    break;
  case KARO_INTERACTION_STATUS_PREFERENCES:
    break;
  case KARO_INTERACTION_STATUS_CANVAS:
    karoUpdateCanvasController(con->canvasController);
    break;
  case KARO_INTERACTION_STATUS_SYMBOL_EDIT:
    karoUpdateSymbolToolsController(con->symbolToolsController, NA_FALSE);
    karoUpdateSymbolEditController(con->symbolEditController);
    break;
  case KARO_INTERACTION_STATUS_EXPORT:
    karoUpdateExportController(con->exportController);
    break;
  case KARO_INTERACTION_STATUS_EXPANDED:
    karoUpdateDocumentHeaderController(con->documentHeaderController);
    karoUpdateSymbolToolsController(con->symbolToolsController, NA_FALSE);
    karoUpdateDrawToolsController(con->drawToolsController);
    karoUpdateColorToolsController(con->colorToolsController);
    karoUpdateQuickToolsController(con->quickToolsController);
    break;
  case KARO_INTERACTION_STATUS_CONDENSED:
    karoUpdateQuickToolsController(con->quickToolsController);
    break;
  case KARO_INTERACTION_STATUS_PROGRESS:
    karoUpdateProgressController(con->progressController);
    break;
  default:
    karoUpdateDocumentController(con->newDocumentController);
    break;
  }
  
  karo_LocalizeToolsTitleController(con);
}



KARO_DEF NAWindow* karoGetToolsControllerWindow(KaroToolsController* con) {
  return con->window;
}



KARO_DEF void karoSetStatusStrings(const NAUTF8Char* string1, const NAUTF8Char* string2) {
  karoSetQuickToolsControllerStatusStrings(
    karoGetUIManagerToolsController(karoGetApplicationUIManager())->quickToolsController,
    string1,
    string2);
}



KARO_DEF void karoFlashStatusStrings(const NAUTF8Char* string1, const NAUTF8Char* string2) {
  karoFlashQuickToolsControllerStatusStrings(
    karoGetUIManagerToolsController(karoGetApplicationUIManager())->quickToolsController,
    string1,
    string2);
}



KARO_DEF void karoClearStatusStrings() {
  karoClearQuickToolsControllerStatusStrings(
    karoGetUIManagerToolsController(karoGetApplicationUIManager())->quickToolsController);
}



KARO_DEF void karoPressToolsDoneButton() {
  KaroToolsController* con = karoGetUIManagerToolsController(karoGetApplicationUIManager());
  if(!con->zone) {return;}

//  NABool autoClose = karoGetPrefsAutoCloseTools();
  karoSetZoneInteractionStatus(con->zone, KARO_INTERACTION_STATUS_EXPANDED);
//  karoSetZoneInteractionStatus(con->zone, autoClose ? KARO_INTERACTION_STATUS_CONDENSED : KARO_INTERACTION_STATUS_EXPANDED);
  karoAscendZoneWindow(con->zone);
}



void karoSetToolsControllerZone(KaroToolsController* con, KaroZone* zone) {
  // Todo: checking whether it is the same zone leads to the tools window
  // not reacting to clicks after opening a file. Investigate.
//  if(con->zone != zone) {
//    printf("different zone\n");
    con->zone = zone;

    naUnsubscribeAllOfReceyver(con);

    if(con->zone) {
      naSubscribe(
        karoGetZoneModalInfo(con->zone),
        karoGetModalInfoTopic(),
        statusChanged,
        con,
        karo_UpdateToolsControllerWithMessage);
      naSubscribe(
        karoGetWorkModalInfo(karoGetZoneWorkConst(con->zone)),
        karoGetModalInfoTopic(),
        statusChanged,
        con,
        karo_UpdateToolsControllerWithMessage);
      naSubscribe(
        con->zone,
        karoGetUIManagerTopic(),
        activeWindowChanged,
        con,
        karo_UpdateToolsControllerWithMessage);
    }

    karoSetCanvasControllerZone(con->canvasController, zone);
    karoSetColorToolsControllerZone(con->colorToolsController, zone);
    karoSetDocumentHeaderControllerZone(con->documentHeaderController, zone);
    karoSetDrawToolsControllerZone(con->drawToolsController, zone);
    karoSetExportToolsControllerZone(con->exportController, zone);
    karoSetSymbolEditControllerZone(con->symbolEditController, zone);
    karoSetQuickToolsControllerZone(con->quickToolsController, zone);
    karoSetSymbolToolsControllerZone(con->symbolToolsController, zone);

    karoUpdateToolsController(con);

//  }else{
//    printf("same zone\n");
//  }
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
