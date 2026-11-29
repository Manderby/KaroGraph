
#include "KaroApplication.h"

#include "NAApp/NAApp.h"
#include "NAApp/NAPreferences.h"
#include "NAStruct/NAList.h"
#include "NAUtility/NANotifier.h"
#include "NAUtility/NATranslator.h"

#include "../Business/Chunk/KaroChunk.h"
#include "../Business/Zone/KaroZone.h"
#include "../Business/KaroDocument.h"
#include "../Business/KaroSubLayer.h"
#include "../Business/KaroWork.h"
#include "../Data/Assets/KaroAsset.h"
#include "../Data/KaroDocumentError.h"
#include "../Presentation/ToolsControllers/KaroToolsController.h"
#include "../Presentation/OutputContexts/KaroOutputContext.h"
#include "../Presentation/KaroColor.h"
#include "../Presentation/KaroUIManager.h"
#include "../Presentation/KaroWindowController.h"
#include "KaroMath.h"
#include "KaroModalInfo.h"
#include "KaroPreferences.h"
#include "KaroTranslator.h"
#include "KaroWorkManager.h"

#if NA_OS == NA_OS_MAC_OS_X
  #include <dlfcn.h>
#endif // NA_OS == NA_OS_MAC_OS_X



KaroApplication* karo_app = NA_NULL;

#define KARO_FLAG_APPLICATION_USE_METAL_OFFSCREEN_RENDERER 0x01



struct KaroApplication{
  uint32 flags;
  KaroModalInfo* modalInfo;

  KaroWorkManager* workManager;
  KaroUIManager* uiManager;

  void* openGLLib;
  void* metalLib;
  KaroOutputContext* offscreenRendererOpenGLContext;
  KaroOutputContext* offscreenRendererMetalContext;
};



KARO_DEF void karoPreStartupApplication(void* arg) {
  NA_UNUSED(arg);
  
  karo_app = naAlloc(KaroApplication);
  karo_app->flags = 0;
  karo_app->modalInfo = karoAllocModalInfo();
  karo_app->uiManager = NA_NULL;
  karo_app->workManager = NA_NULL;
  karo_app->openGLLib = NA_NULL;
  karo_app->metalLib = NA_NULL;

  naSetApplicationName("Karo Graph");
  naSetApplicationVersionString(KG_VERSION_STRING);
  naSetApplicationBuildString(KG_BUILD_NUMBER_STRING);

  NAString* appUrl = naNewExecutableUrl();
  naSetApplicationResourceBaseUrl(naGetStringUTF8Pointer(appUrl));
  naDelete(appUrl);

  #if NA_OS == NA_OS_WINDOWS
    naSetApplicationIconUrl("icon.png");
  #elif NA_OS == NA_OS_MAC_OS_X
    // trying to load the graphics frameworks:
    karo_app->metalLib = dlopen("/System/Library/Frameworks/Metal.framework/Metal", RTLD_NOW | RTLD_GLOBAL);
    karo_app->openGLLib = dlopen("/System/Library/Frameworks/OpenGL.framework/OpenGL", RTLD_NOW | RTLD_GLOBAL);
  #endif
  
  // Start the preferences
  karoInitPreferences();

  // Start some basic precomputed values.
  karoStartupMath();
  karoStartupChunk(KARO_CHUNKSIZE);
  karoInitTranslations();
  
  // Startup the colors for all rendering.
  karoStartupColors();

  // Fall back to Metal if OpenGL is unavailable.
  if(!isOpenGLAPIAvailable()) {
    karoSetPrefsGraphicsEngine(KARO_GRAPHICS_ENGINE_METAL);
  }
  // Fall back to OpenGL if Metal is unavailable.
  if(!isMetalAPIAvailable()) {
    karoSetPrefsGraphicsEngine(KARO_GRAPHICS_ENGINE_OPENGL);
  }
  
  #if NA_OS == NA_OS_MAC_OS_X
    karo_app->offscreenRendererMetalContext = karoAllocOutputContext(
      KARO_DRAW_TARGET_METAL,
      NA_NULL,
      NA_FALSE);
  #endif
  karo_app->offscreenRendererOpenGLContext = karoAllocOutputContext(
    KARO_DRAW_TARGET_OPENGL,
    NA_NULL,
    NA_FALSE);

  #if NA_OS == NA_OS_MAC_OS_X
    naSwitchApplicationToGraphiteAppearance();
  #endif

  NAString* initString = naNewStringWithFormat("Initializing Karo Graph");
  karoSetApplicationProgress(initString);
  naDelete(initString);
//  naRunNotifier();
}



KARO_DEF void karoWillFinishLaunchingApplication() {

  // Now that both the preferences as well as all translations are loaded and
  // the preferred languages of the system are set, set the preferred language
  // according to the preferences.
  NALanguageCode3 languageCode = karoGetPrefsPreferredLanguage();
  if(languageCode != 0) {
    naSetTranslatorLanguagePreference(languageCode);
  }

  karo_app->workManager = karoAllocWorkManager();

  karo_app->uiManager = karoAllocUIManager();
  karoCreateUIManagerAssets(karo_app->uiManager);
  karoCreateUIManagerGUI(karo_app->uiManager);
}



KARO_HDEF void karo_refreshApplicationAppearance() {
//  for(int i=0; i<20; i++) {
  karoRebuildUIManagerImageSets(karo_app->uiManager);
  karoRebuildWorkManagerImages(karo_app->workManager);
//  }
  karoRebuildToolsControllerAppearance(karoGetUIManagerToolsController(karo_app->uiManager));
}

KARO_HDEF void karo_refreshApplicationAppearanceWithReaction(NAReaction reaction) {
  karo_refreshApplicationAppearance();
}

KARO_HDEF void karo_refreshApplicationAppearanceWithMessage(NAMessage message) {
  karo_refreshApplicationAppearance();
}



KARO_HDEF void karo_refreshApplicationLocalization(NAMessage message) {
  karoLocalizeToolsController(karoGetUIManagerToolsController(karo_app->uiManager));
}



KARO_DEF void karoPostStartupApplication(void* arg) {
  NA_UNUSED(arg);
  
  #if NA_OS == NA_OS_MAC_OS_X
    naLoadNib("KaroGraph", NA_NULL);
  #else
    // Do whatever post-startup needs to be done on the Backend side.
    karoWillFinishLaunchingApplication();
  #endif

  // New, Open, Close
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_N, NA_KEY_MODIFIER_COMMAND),
    karoPerformApplicationNew,
    NA_NULL);
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_O, NA_KEY_MODIFIER_COMMAND),
    karoPerformApplicationOpen,
    NA_NULL);
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_W, NA_KEY_MODIFIER_COMMAND),
    karoPerformApplicationClose,
    NA_NULL);
  
  // Save
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_S, NA_KEY_MODIFIER_COMMAND),
    karoPerformApplicationSave,
    NA_NULL);
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_S, NA_KEY_MODIFIER_COMMAND | NA_KEY_MODIFIER_SHIFT),
    karoPerformApplicationSaveAs,
    NA_NULL);
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_S, NA_KEY_MODIFIER_COMMAND | NA_KEY_MODIFIER_OPTION),
    karoPerformApplicationSaveAll,
    NA_NULL);
    
  // Document settings
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_N, NA_KEY_MODIFIER_COMMAND | NA_KEY_MODIFIER_SHIFT),
    karoPerformApplicationNewWorkView,
    NA_NULL);
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_I, NA_KEY_MODIFIER_COMMAND),
    karoPerformApplicationCanvas,
    NA_NULL);
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_U, NA_KEY_MODIFIER_COMMAND),
    karoPerformApplicationSymbolEditor,
    NA_NULL);

  // Export and Print
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_E, NA_KEY_MODIFIER_COMMAND),
    karoPerformApplicationExport,
    NA_NULL);
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_P, NA_KEY_MODIFIER_COMMAND),
    karoPerformApplicationPrint,
    NA_NULL);

  // Preferences, Quit
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_COMMA, NA_KEY_MODIFIER_COMMAND),
    karoPerformApplicationPreferences,
    NA_NULL);
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_Q, NA_KEY_MODIFIER_COMMAND),
    karoPerformApplicationQuit,
    NA_NULL);

  // Undo Redo
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_Z, NA_KEY_MODIFIER_COMMAND),
    karoPerformApplicationUndo,
    NA_NULL);
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_Z, NA_KEY_MODIFIER_SHIFT | NA_KEY_MODIFIER_COMMAND),
    karoPerformApplicationRedo,
    NA_NULL);
  
  // Cut Copy Paste
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_X, NA_KEY_MODIFIER_COMMAND),
    karoPerformApplicationCut,
    NA_NULL);
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_C, NA_KEY_MODIFIER_COMMAND),
    karoPerformApplicationCopy,
    NA_NULL);
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_V, NA_KEY_MODIFIER_COMMAND),
    karoPerformApplicationPaste,
    NA_NULL);

  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_A, NA_KEY_MODIFIER_COMMAND),
    karoPerformApplicationSelectAll,
    NA_NULL);
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_D, NA_KEY_MODIFIER_COMMAND),
    karoPerformApplicationDeselectAll,
    NA_NULL);
  naAddUIKeyboardShortcut(
    naGetApplication(),
    naNewKeyStroke(NA_KEYCODE_A, NA_KEY_MODIFIER_COMMAND | NA_KEY_MODIFIER_SHIFT),
    karoPerformApplicationDeselectAll,
    NA_NULL);

  karoSetApplicationProgressReady();
  karoUpdateUIManager(karo_app->uiManager);

  // Open a new document if the application has been started anew.
  // Documents opened upon startup (double clicking or dragging onto the app-
  // icon) have already been opened at this point.
  if(!karoGetWorkManagerWorkCount(karo_app->workManager)) {
    KaroWork* work = karoSpawnApplicationWork();
    // Spawn a first zone
    karoSpawnWorkZone(work, karo_app->uiManager);
  }

  // System appearance changes
  naAddUIReaction(
    naGetApplication(),
    NA_UI_COMMAND_RESHAPE,
    karo_refreshApplicationAppearanceWithReaction,
    NA_NULL);

  // Subscriptions
  naSubscribe(
    karoGetApplicationUIManager(),
    karoGetUIManagerTopic(),
    toolsAppearanceChanged,
    NA_NULL,
    karo_refreshApplicationAppearanceWithMessage);
  naSubscribe(
    karoGetApplicationUIManager(),
    karoGetUIManagerTopic(),
    graphicsEngineChanged,
    NA_NULL,
    karo_refreshApplicationAppearanceWithMessage);
  naSubscribe(
    karoGetApplicationUIManager(),
    karoGetUIManagerTopic(),
    localizationChanged,
    NA_NULL,
    karo_refreshApplicationLocalization);
    
  karoAlertNewVersion();
}



KARO_DEF KaroWork* karoSpawnApplicationWork() {
  return karoSpawnWorkManagerWork(
    karo_app->workManager);
}



KARO_DEF void karoCloseApplicationZone(KaroZone* zone) {
  KaroWork* work = karoGetZoneWorkMutable(zone);
  karoCloseWorkZone(
    work,
    zone,
    karo_app->workManager,
    karo_app->uiManager);
  karoKillWorkManagerWorkIfZoneless(
    karo_app->workManager,
    work);
}



KARO_DEF void karoCloseApplicationWork(KaroWork* work) {
  NABool proceed = NA_TRUE;
  
  if(work) {
    proceed = karoEnsureWorkClosingSafe(work);
  }
  
  if(proceed) {
    karoCloseWorkManagerWork(
      karo_app->workManager,
      karo_app->uiManager,
      work);
  }
}

KARO_DEF void karoSaveApplicationAllWork() {
  karoSaveWorkManagerAllWork(karo_app->workManager);
}



KARO_DEF void karoShutdownApplication(void* arg) {
  NA_UNUSED(arg);

  karoDeallocOutputContext(karo_app->offscreenRendererMetalContext);
  karoDeallocOutputContext(karo_app->offscreenRendererOpenGLContext);

  karoShutdownChunk();
  karoShutdownColors();
  karoShutdownMath();
  
  karoDeallocUIManager(karo_app->uiManager);
  karoDeallocModalInfo(karo_app->modalInfo);
  karoDeallocWorkManager(karo_app->workManager);
  
  #if NA_OS == NA_OS_MAC_OS_X
    if(karo_app->metalLib) {dlclose(karo_app->metalLib);}
    if(karo_app->openGLLib) {dlclose(karo_app->openGLLib);}
  #endif // NA_OS == NA_OS_MAC_OS_X
    
  naFree(karo_app);
}



void karoAlertNewVersion() {
  NAString* curVersion = naNewApplicationVersionString();
  NAString* lastOpenedVersion = karoNewPrefsLastOpenedVersion();
//  if(1) {
  if(!lastOpenedVersion || !naEqualStringToString(curVersion, lastOpenedVersion, NA_TRUE)) {
    karoSetPrefsLastOpenedVersion(curVersion);
    
//    const NAUTF8Char* formatString = karoTranslate(KaroNewVersionAlertTitle);
//    NAString* applicationName = naNewApplicationName();
//    NAString* titleText = naNewStringWithFormat(formatString, naGetStringUTF8Pointer(applicationName), naGetStringUTF8Pointer(curVersion));
//    naPresentAlertBox(NA_ALERT_BOX_INFO, naGetStringUTF8Pointer(titleText), karoTranslate(KaroNewVersionDescription));
//    naDelete(applicationName);
//    naDelete(titleText);
  }
  if(lastOpenedVersion) {naDelete(lastOpenedVersion);}
  naDelete(curVersion);
}



KARO_API void* karoGetOpenGLLib(void) {
  return karo_app->openGLLib;
}
KARO_API void* karoGetMetalLib(void) {
  return karo_app->metalLib;
}



void karoSetOffscreenRendererUsesMetal(NABool useMetal) {
  naSetFlagu32(&karo_app->flags, KARO_FLAG_APPLICATION_USE_METAL_OFFSCREEN_RENDERER, useMetal);
}
NABool karoGetOffscreenRendererUsesMetal() {
  return naGetFlagu32(karo_app->flags, KARO_FLAG_APPLICATION_USE_METAL_OFFSCREEN_RENDERER);
}
KaroOutputContext* karoGetOffscreenRendererMetal(void) {
  return karo_app->offscreenRendererMetalContext;
}
KaroOutputContext* karoGetOffscreenRendererOpenGL(void) {
  return karo_app->offscreenRendererOpenGLContext;
}



size_t karoGetSubpixels() {
  return (karoGetPrefsGraphicsEngine() == KARO_GRAPHICS_ENGINE_METAL) ? 1 : 4;
}

KARO_DEF void karoSetApplicationProgress(const NAString* infoText) {
  karoSetModalInfoProgress(karo_app->modalInfo, infoText);
}
KARO_DEF void karoSetApplicationProgressReady() {
  karoSetModalInfoInteractionStatus(karo_app->modalInfo, KARO_INTERACTION_STATUS_APPLICATION_READY);
}
KARO_DEF void karoSetApplicationProgressUndefined() {
  karoSetModalInfoInteractionStatus(karo_app->modalInfo, KARO_INTERACTION_STATUS_UNDEFINED);
}



KARO_DEF void karoPerformApplicationNew(NAReaction reaction) {
  NA_UNUSED(reaction);
  KaroWork* work = karoSpawnApplicationWork();
  // Spawn a first zone
  karoSpawnWorkZone(work, karo_app->uiManager);
}

KARO_DEF void karoPerformApplicationOpen(NAReaction reaction) {
  NA_UNUSED(reaction);
  karoOpenWorkWithPanel();
}

KARO_DEF void karoPerformApplicationClose(NAReaction reaction) {
  NA_UNUSED(reaction);
  KaroZone* zone = karoGetActiveZoneMutable();
  if(zone) {
    karoCloseApplicationWork(karoGetZoneWorkMutable(zone));
  }
}

KARO_DEF void karoPerformApplicationSave(NAReaction reaction) {
  NA_UNUSED(reaction);
  KaroZone* zone = karoGetActiveZoneMutable();
  if(zone) {
    karoSaveWork(karoGetZoneWorkMutable(zone));
  }
}

KARO_DEF void karoPerformApplicationSaveAs(NAReaction reaction) {
  NA_UNUSED(reaction);
  KaroZone* zone = karoGetActiveZoneMutable();
  if(zone) {
    karoSaveWorkWithPanel(karoGetZoneWorkMutable(zone));
  }
}

KARO_DEF void karoPerformApplicationSaveAll(NAReaction reaction) {
  NA_UNUSED(reaction);
  karoSaveApplicationAllWork();
}



KARO_DEF void karoPerformApplicationExport(NAReaction reaction) {
  NA_UNUSED(reaction);
  KaroZone* zone = karoGetActiveZoneMutable();
  if(zone) {
    karoFinishWorkToolActions(karoGetZoneWorkMutable(zone));
    
    KaroExportFormat exportFormat = karoGetPrefsExportFormat();
    if(exportFormat == KARO_EXPORT_FORMAT_PRINT) {
      karoSetPrefsExportFormat(KARO_EXPORT_FORMAT_PDF);
    }
    karoSetZoneInteractionStatus(
      zone,
      KARO_INTERACTION_STATUS_EXPORT);
  }
}

KARO_DEF void karoPerformApplicationPrint(NAReaction reaction) {
  NA_UNUSED(reaction);
  KaroZone* zone = karoGetActiveZoneMutable();
  if(zone) {
    karoFinishWorkToolActions(karoGetZoneWorkMutable(zone));

    karoSetPrefsExportFormat(KARO_EXPORT_FORMAT_PRINT);
    karoSetZoneInteractionStatus(
      zone,
      KARO_INTERACTION_STATUS_EXPORT);
  }
}



KARO_DEF void karoPerformApplicationNewWorkView(NAReaction reaction) {
  NA_UNUSED(reaction);
  karoSpawnWorkManagerWorkWindow(
    karo_app->uiManager);
}
KARO_DEF void karoPerformApplicationCanvas(NAReaction reaction) {
  NA_UNUSED(reaction);
  KaroZone* zone = karoGetActiveZoneMutable();
  if(zone) {
    karoSetZoneInteractionStatus(
      zone,
      KARO_INTERACTION_STATUS_CANVAS);
  }
}
KARO_DEF void karoPerformApplicationSymbolEditor(NAReaction reaction) {
  NA_UNUSED(reaction);
  KaroZone* zone = karoGetActiveZoneMutable();
  if(zone) {
    karoSetZoneInteractionStatus(
      zone,
      KARO_INTERACTION_STATUS_SYMBOL_EDIT);
  }
}



KARO_DEF void karoPerformApplicationPreferences(NAReaction reaction) {
  NA_UNUSED(reaction);
  KaroZone* zone = karoGetActiveZoneMutable();
  if(zone) {
    karoSetZoneInteractionStatus(
      zone,
      KARO_INTERACTION_STATUS_PREFERENCES);
  }
}

KARO_DEF void karoPerformApplicationAbout(NAReaction reaction) {
  NA_UNUSED(reaction);
  KaroZone* zone = karoGetActiveZoneMutable();
  if(zone) {
    karoSetZoneInteractionStatus(
      zone,
      KARO_INTERACTION_STATUS_ABOUT);
  }
}

KARO_DEF void karoPerformApplicationOnlineHelp(NAReaction reaction) {
  NA_UNUSED(reaction);
  naOpenUrlInBrowser(karoTranslate(KaroApplicationHelpUrl));
}

KARO_DEF void karoPerformApplicationQuit(NAReaction reaction) {
  NA_UNUSED(reaction);
  NAString* unsavedDocs = karoNewApplicationUnsavedDocumentsString();
  if(naIsStringEmpty(unsavedDocs)) {
    karoCloseApplicationWork(NA_NULL);
    naStopApplication();
  }else{
    size_t response = naPresentOptionBox(
    karoTranslate(KaroQuitWithoutSavingQuestion),
    naAllocSprintf(
      NA_TRUE,
      karoTranslate(KaroQuitWithoutSavingText),
      naGetStringUTF8Pointer(unsavedDocs)),
    karoTranslate(KaroButtonCancel),
    karoTranslate(KaroButtonQuit),
    NA_NULL);

    if(response == 1) {
      karoCloseApplicationWork(NA_NULL);
      naStopApplication();
    }
  }
  naDelete(unsavedDocs);
}



KARO_DEF void karoPerformApplicationUndo(NAReaction reaction) {
  NA_UNUSED(reaction);
  KaroZone* zone = karoGetActiveZoneMutable();
  if(zone) {
    karoPerformWorkUndo(karoGetZoneWorkMutable(zone));
  }
}

KARO_DEF void karoPerformApplicationRedo(NAReaction reaction) {
  NA_UNUSED(reaction);
  KaroZone* zone = karoGetActiveZoneMutable();
  if(zone) {
    karoPerformWorkRedo(karoGetZoneWorkMutable(zone));
  }
}



KARO_DEF void karoPerformApplicationCut(NAReaction reaction) {
  NA_UNUSED(reaction);
  KaroZone* zone = karoGetActiveZoneMutable();
  if(zone) {
    karoPerformZoneCut(zone);
  }
}
KARO_DEF void karoPerformApplicationCopy(NAReaction reaction) {
  NA_UNUSED(reaction);
  KaroZone* zone = karoGetActiveZoneMutable();
  if(zone) {
    karoPerformZoneCopy(zone);
  }
}
KARO_DEF void karoPerformApplicationPaste(NAReaction reaction) {
  NA_UNUSED(reaction);
  KaroZone* zone = karoGetActiveZoneMutable();
  if(zone) {
    karoPerformZonePaste(zone);
  }
}



KARO_DEF void karoPerformApplicationSelectAll(NAReaction reaction) {
  NA_UNUSED(reaction);
  KaroZone* zone = karoGetActiveZoneMutable();
  if(zone) {
    KaroWork* work = karoGetZoneWorkMutable(zone);
  
    karoFinishWorkToolActions(work);
    NARecti64 workBounds = karoGetWorkBounds(work);
    if(!naIsRecti64Empty(workBounds)) {
      NARect selectRect = naMakeRectS(
        workBounds.pos.x - .5,
        workBounds.pos.y - .5,
        workBounds.size.width + 1.,
        workBounds.size.height + 1.);
      karoSelectWorkInRect(work, selectRect, NA_FALSE);
      karoCommitWorkChanges(work);
    }
  }
}

KARO_DEF void karoPerformApplicationDeselectAll(NAReaction reaction) {
  NA_UNUSED(reaction);
  KaroZone* zone = karoGetActiveZoneMutable();
  if(zone) {
    KaroWork* work = karoGetZoneWorkMutable(zone);
    
    karoFinishWorkToolActions(work);
    karoClearWorkSelection(work);
    karoCommitWorkChanges(work);
  }
}

KARO_API void karoPerformApplicationDeleteSelectedContents(NAReaction reaction) {
  NA_UNUSED(reaction);
  KaroZone* zone = karoGetActiveZoneMutable();
  if(zone) {
    karoDeleteWorkSelectedContents(karoGetZoneWorkMutable(zone));
  }
}



KARO_DEF KaroUIManager* karoGetApplicationUIManager() {
  #ifndef NDEBUG
    if(karo_app == NA_NULL)
      karoCrash("Application is not started");
  #endif
  return karo_app->uiManager;
}



KARO_DEF const KaroZone* karoGetActiveZoneConst(void) {
  KaroUIManager* uiManager = karoGetApplicationUIManager();
  return karoGetUIManagerCurZoneConst(uiManager);
}
KARO_DEF KaroZone* karoGetActiveZoneMutable(void) {
  KaroUIManager* uiManager = karoGetApplicationUIManager();
  return karoGetUIManagerCurZoneMutable(uiManager);
}



KARO_DEF NAString* karoNewApplicationUnsavedDocumentsString(void) {
  return karoNewWorkManagerUnsavedDocumentsString(karo_app->workManager);
}



KARO_DEF const KaroModalInfo* karoGetApplicationModalInfo() {
  #ifndef NDEBUG
    if(karo_app == NA_NULL)
      karoCrash("Application is not started");
  #endif
  return karo_app->modalInfo;
}



KARO_DEF KaroWork* karoGetApplicationWorkWithUrl(const NAUTF8Char* url) {
  return karoGetWorkManagerWorkWithUrl(karo_app->workManager, url);
}

  


#if NA_OS != NA_OS_MAC_OS_X

KARO_UIDEF NABool isOpenGLAPIAvailable(void) {
  return NA_TRUE;
}
KARO_UIDEF NABool isMetalAPIAvailable(void) {
  return NA_FALSE;
}
KARO_UIDEF NASize karoGetApplicationPageBounds() {
  return naMakeSize(100, 150);
}
KARO_UIDEF void karoOpenPageLayout(void) {
}
KARO_UIDEF void karoPrintWork(const KaroWork* work) {
}

#endif // NA_OS != NA_OS_MAC_OS_X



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
