
#ifndef KARO_UI_MANAGER_INCLUDED
#define KARO_UI_MANAGER_INCLUDED

#include "../Application/KaroCommon.h"

#include "../Data/Assets/KaroAssetIds.h"
#include "KaroColorIds.h"

KARO_PROTOTYPE(NAImageSet);
KARO_PROTOTYPE(NAScreen);
KARO_PROTOTYPE(KaroSymbolData);
KARO_PROTOTYPE(KaroToolsController);
KARO_PROTOTYPE(KaroWindowController);
KARO_PROTOTYPE(KaroWork);
KARO_PROTOTYPE(KaroZone);



typedef enum {
  graphicsEngineChanged,
  toolsAppearanceChanged,
  visualRepresentationChanged,
  localizationChanged,
  activeWindowChanged,
  screenResolutionChanged,
  UI_MANAGER_SIGNALS_COUNT
} KaroUIManagerSignal;

size_t karoGetUIManagerTopic(void);



typedef struct KaroUIManager KaroUIManager;

// Allocating and deallocating the tools
KARO_API KaroUIManager* karoAllocUIManager(void);
KARO_API void karoCreateUIManagerAssets(KaroUIManager* uiManager);
KARO_API void karoCreateUIManagerGUI(KaroUIManager* uiManager);
KARO_API void karoDeallocUIManager(KaroUIManager* uiManager);

KARO_API void karoRebuildUIManagerImageSets(KaroUIManager* uiManager);

KARO_API void karoUpdateUIManager(
  KaroUIManager* uiManager);
KARO_API KaroToolsController* karoGetUIManagerToolsController(
  KaroUIManager* uiManager);

KARO_API const NAScreen* karoGetUIManagerActiveScreen(
  const KaroUIManager* uiManager);

KARO_API KaroWindowController* karoSpawnNewWindowController(
  KaroUIManager* uiManager,
  KaroZone* zone,
  const NAUTF8Char* baseName);
KARO_API void karoKillUIManagerWindowController(
  KaroUIManager* uiManager,
  KaroWindowController* con);

// Getting and setting the zone
KARO_API const KaroZone* karoGetUIManagerCurZoneConst(
  const KaroUIManager* uiManager);
KARO_API KaroZone* karoGetUIManagerCurZoneMutable(
  const KaroUIManager* uiManager);
KARO_API void karoSetUIManagerCurZone(
  KaroUIManager* uiManager,
  KaroZone* zone);

KARO_API NARect karoGetNewWindowFrame(
  KaroUIManager* uiManager);


// Get asset images and cursors
KARO_API void karoActivateMouseCursor(
  KaroCursorId cursorId);
KARO_API const NAImageSet* karoGetColorImageSet(
  KaroColorId colorId,
  NABool selected);
KARO_API const NAImageSet* karoGetGridImageSet(
  KaroGridAssetId id,
  NABool selected);
KARO_API const NAImageSet* karoGetExportImageSet(
  KaroExportAssetId id,
  NABool selected);
KARO_API const NAImageSet* karoGetToolImageSet(
  KaroToolAssetId id,
  NABool selected);

KARO_API const KaroSymbolData* karoGetFontSymbolData(
  NAUTF8Char chr);

#endif // KARO_UI_MANAGER_INCLUDED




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
