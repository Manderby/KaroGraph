
#include "KaroUIManager.h"

#include "NAApp/NAApp.h"
#include "NAStruct/NAList.h"
#include "NAUtility/NAMemory.h"
#include "NAUtility/NANotifier.h"

#include "../Application/KaroApplication.h"
#include "../Application/KaroPreferences.h"
#include "../Business/Zone/KaroZone.h"
#include "../Business/KaroDocument.h"
#include "../Business/KaroSymbolData.h"
#include "../Business/KaroWork.h"
#include "../Data/Assets/KaroAsset.h"
#include "ToolsControllers/KaroToolsController.h"
#include "KaroImageSet.h"
#include "KaroWindowController.h"



#define KARO_NEW_WINDOW_DISTANCE 30
#define KARO_NEW_WINDOW_SCREEN_MARGIN 150



static size_t karo_uiManagerTopic = 0;
size_t karoGetUIManagerTopic() {
  if(!karo_uiManagerTopic) {karo_uiManagerTopic = naRegisterTopic(UI_MANAGER_SIGNALS_COUNT);}
  return karo_uiManagerTopic;
}



struct KaroUIManager{
  KaroZone* curZone;
  
  KaroToolsController* toolsController;
  
  NAImage*        miscImagesS[KARO_MISC_ASSET_COUNT];
  NAImage*        miscImagesM[KARO_MISC_ASSET_COUNT];
  NAImage*        miscImagesL[KARO_MISC_ASSET_COUNT];
  NAImageSet*     cursorImageSets[KARO_CURSOR_COUNT];
  NACursorImage*  mouseCursors[KARO_CURSOR_COUNT];

  NAImageSet*     colorImageSets[KARO_COLOR_PALETTE_COUNT];
  NAImageSet*     colorImageSetsSelected[KARO_COLOR_PALETTE_COUNT];
  NAImageSet*     gridImageSets[KARO_GRID_ASSET_COUNT];
  NAImageSet*     gridImageSetsSelected[KARO_GRID_ASSET_COUNT];
  NAImageSet*     exportImageSets[KARO_EXPORT_ASSET_COUNT];
  NAImageSet*     exportImageSetsSelected[KARO_EXPORT_ASSET_COUNT];
  NAImageSet*     toolImageSets[KARO_TOOL_ASSET_COUNT];
  NAImageSet*     toolImageSetsSelected[KARO_TOOL_ASSET_COUNT];
  
  KaroSymbolData* fontSymbols[KARO_FONT_ASSET_COUNT];

  NAPos newWindowCorner;
  NAList windowControllers;
};



KARO_HDEF void karo_UpdateUIManagerWithMessage(NAMessage message) {
  karoUpdateUIManager(message.reciever);
}



KARO_DEF KaroUIManager* karoAllocUIManager() {
  KaroUIManager* uiManager = naAlloc(KaroUIManager);
  
  naZeron(uiManager, sizeof(KaroUIManager));
   
//  NARect screenRect = naGetScreenUsableRect(naGetApplicationCenterScreen());
  uiManager->newWindowCorner = naMakePos(
    /*screenRect.pos.x + */KARO_NEW_WINDOW_SCREEN_MARGIN - KARO_NEW_WINDOW_DISTANCE,
    /*screenRect.pos.y + */KARO_NEW_WINDOW_SCREEN_MARGIN);
  naInitList(&uiManager->windowControllers);

  naSubscribe(
    NA_NULL,
    karoGetUIManagerTopic(),
    screenResolutionChanged,
    uiManager,
    karo_UpdateUIManagerWithMessage);

  return uiManager;
}



KARO_HDEF void karo_StartupUIManagerAppearanceImageSets(KaroUIManager* uiManager, double factor) {
  karoStartupMiscImages(uiManager->miscImagesS, factor, KARO_TOOLS_SIZE_SMALL);
  karoStartupMiscImages(uiManager->miscImagesM, factor, KARO_TOOLS_SIZE_MEDIUM);
  karoStartupMiscImages(uiManager->miscImagesL, factor, KARO_TOOLS_SIZE_LARGE);
  karoStartupToolImageSets(uiManager->toolImageSets, uiManager->toolImageSetsSelected, factor);
  karoStartupGridImageSets(uiManager->gridImageSets, uiManager->gridImageSetsSelected, factor);
  karoStartupExportImageSets(uiManager->exportImageSets, uiManager->exportImageSetsSelected, factor);
  karoStartupColorImageSets(uiManager->colorImageSets, uiManager->colorImageSetsSelected, factor);
}
KARO_HDEF void karo_ShutdownUIManagerAppearanceImageSets(KaroUIManager* uiManager) {
  karoShutdownColorImageSets(uiManager->colorImageSets, uiManager->colorImageSetsSelected);
  karoShutdownExportImageSets(uiManager->exportImageSets, uiManager->exportImageSetsSelected);
  karoShutdownGridImageSets(uiManager->gridImageSets, uiManager->gridImageSetsSelected);
  karoShutdownToolImageSets(uiManager->toolImageSets, uiManager->toolImageSetsSelected);
  karoShutdownMiscImages(uiManager->miscImagesL);
  karoShutdownMiscImages(uiManager->miscImagesM);
  karoShutdownMiscImages(uiManager->miscImagesS);
}



KARO_DEF void karoCreateUIManagerAssets(KaroUIManager* uiManager) {
  double factor = KARO_MAIN_UI_RESOLUTION_FACTOR;
  karo_StartupUIManagerAppearanceImageSets(uiManager, factor);
  karoStartupFontSymbols(uiManager->fontSymbols);  
  karoStartupCursorImages(uiManager->cursorImageSets, uiManager->mouseCursors, factor);
}



KARO_DEF void karoCreateUIManagerGUI(KaroUIManager* uiManager) {
  uiManager->toolsController = karoAllocToolsController(uiManager);
}



KARO_DEF void karoDeallocUIManager(KaroUIManager* uiManager) {
  if(uiManager->toolsController) {
    karoDeallocToolsController(uiManager->toolsController);
  }

  karoShutdownCursorImages(uiManager->cursorImageSets, uiManager->mouseCursors);
  karoShutdownFontSymbols(uiManager->fontSymbols);
  karo_ShutdownUIManagerAppearanceImageSets(uiManager);

  #if NA_DEBUG
    if(!naIsListEmpty(&uiManager->windowControllers))
      karoError("There are still window controllers active");
  #endif
  naClearList(&uiManager->windowControllers, NA_NULL);

  naFree(uiManager);
}



KARO_DEF void karoRebuildUIManagerImageSets(KaroUIManager* uiManager) {
  double factor = KARO_MAIN_UI_RESOLUTION_FACTOR;
  karo_ShutdownUIManagerAppearanceImageSets(uiManager);
  karo_StartupUIManagerAppearanceImageSets(uiManager, factor);
}



KARO_DEF void karoUpdateUIManager(KaroUIManager* uiManager) {
  karoUpdateToolsController(uiManager->toolsController);
}



KARO_DEF KaroToolsController* karoGetUIManagerToolsController(KaroUIManager* uiManager) {
  return uiManager->toolsController;
}



KARO_DEF const NAScreen* karoGetUIManagerActiveScreen(const KaroUIManager* uiManager) {
  if(!uiManager->toolsController) {
    return naGetApplicationScreenWithRelativePos(naMakePos(0.5, 0.5));
  }else{
    return naGetWindowScreen(karoGetToolsControllerWindow(uiManager->toolsController));
  }
}



KARO_DEF KaroWindowController* karoSpawnNewWindowController(
  KaroUIManager* uiManager,
  KaroZone* zone,
  const NAUTF8Char* baseName)
{
  KaroWindowController* con = karoAllocWindowController(
    zone,
    baseName,
    karoGetNewWindowFrame(uiManager));
    
  naAddListLastMutable(&uiManager->windowControllers, con);
    
  return con;
}



KARO_DEF void karoKillUIManagerWindowController(
  KaroUIManager* uiManager,
  KaroWindowController* con)
{
  NAListIterator it = naMakeListModifier(&uiManager->windowControllers);
  naLocateListData(&it, con);
  if(naIsListAtInitial(&it)) {
    #if NA_DEBUG
      karoError("Window controller not found in uiManager");
    #endif
  }else{
    naRemoveListCurMutable(&it, NA_FALSE);
  }
  naClearListIterator(&it);

  karoDeallocWindowController(con);
}



KARO_DEF const KaroZone* karoGetUIManagerCurZoneConst(const KaroUIManager* uiManager) {
  return uiManager->curZone;
}
KARO_DEF KaroZone* karoGetUIManagerCurZoneMutable(const KaroUIManager* uiManager) {
  return uiManager->curZone;
}



KARO_DEF void karoSetUIManagerCurZone(
  KaroUIManager* uiManager,
  KaroZone* curZone)
{
  uiManager->curZone = curZone;
  if(!curZone) {
    karoSetApplicationProgressUndefined();
  }
  karoSetToolsControllerZone(uiManager->toolsController, curZone);

  naPublish(curZone, karoGetUIManagerTopic(), activeWindowChanged, NA_NULL);
}



KARO_DEF NARect karoGetNewWindowFrame(KaroUIManager* uiManager) {
  uiManager->newWindowCorner.x += KARO_NEW_WINDOW_DISTANCE;
  if(uiManager->newWindowCorner.x > (2 * KARO_NEW_WINDOW_SCREEN_MARGIN)) {
    uiManager->newWindowCorner.x = KARO_NEW_WINDOW_SCREEN_MARGIN;
  }

  NARect screenRect = naGetScreenUsableRect(karoGetUIManagerActiveScreen(uiManager));
  NARect newRect;
  newRect.pos = uiManager->newWindowCorner;
  newRect.size.width = screenRect.size.width - (2 * KARO_NEW_WINDOW_SCREEN_MARGIN);
  newRect.size.height = screenRect.size.height - KARO_NEW_WINDOW_SCREEN_MARGIN;
  if(newRect.size.width < 100) {newRect.size.width = 100.;}
  if(newRect.size.height < 100) {newRect.size.height = 100.;}
  
  return newRect;
}




KARO_DEF const NAImage* karoGetMiscImage(KaroMiscAssetId id, KaroToolsSize toolsSize) {
  KaroUIManager* uiManager = karoGetApplicationUIManager();
  switch(toolsSize) {
  case KARO_TOOLS_SIZE_SMALL:
    return uiManager->miscImagesS[id];
  case KARO_TOOLS_SIZE_MEDIUM:
    return uiManager->miscImagesM[id];
  case KARO_TOOLS_SIZE_LARGE:
    return uiManager->miscImagesL[id];
  default:
    return NA_NULL;
  }
}



KARO_API void karoActivateMouseCursor(KaroCursorId cursorId) {
  KaroUIManager* uiManager = karoGetApplicationUIManager();
  naActivateCursorImage(uiManager->mouseCursors[cursorId]);
}



KARO_DEF const NAImageSet* karoGetColorImageSet(KaroColorId colorId, NABool selected) {
  KaroUIManager* uiManager = karoGetApplicationUIManager();
  return selected
    ? uiManager->colorImageSetsSelected[colorId]
    : uiManager->colorImageSets[colorId];
}



KARO_DEF const NAImageSet* karoGetGridImageSet(KaroGridAssetId id, NABool selected) {
  KaroUIManager* uiManager = karoGetApplicationUIManager();
  return selected
    ? uiManager->gridImageSetsSelected[id]
    : uiManager->gridImageSets[id];
}



KARO_DEF const NAImageSet* karoGetExportImageSet(KaroExportAssetId id, NABool selected) {
  KaroUIManager* uiManager = karoGetApplicationUIManager();
  return selected
    ? uiManager->exportImageSetsSelected[id]
    : uiManager->exportImageSets[id];
}



KARO_DEF const NAImageSet* karoGetToolImageSet(KaroToolAssetId id, NABool selected) {
  KaroUIManager* uiManager = karoGetApplicationUIManager();
  return selected
    ? uiManager->toolImageSetsSelected[id]
    : uiManager->toolImageSets[id];
}



KARO_DEF const KaroSymbolData* karoGetFontSymbolData(NAUTF8Char chr) {
  #ifndef NDEBUG
    if(chr < ' ' || chr > '~')
      karoCrash("Given index is not a printable ascii character");
  #endif
  KaroUIManager* uiManager = karoGetApplicationUIManager();
  return uiManager->fontSymbols[chr - ' '];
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
