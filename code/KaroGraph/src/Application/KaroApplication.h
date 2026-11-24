
#ifndef KARO_APPLICATION_INCLUDED
#define KARO_APPLICATION_INCLUDED

#include "KaroCommon.h"

KARO_PROTOTYPE(NAReaction);
KARO_PROTOTYPE(NAString);
KARO_PROTOTYPE(KaroOutputContext);
KARO_PROTOTYPE(KaroModalInfo);
KARO_PROTOTYPE(KaroToolsController);
KARO_PROTOTYPE(KaroUIManager);
KARO_PROTOTYPE(KaroWork);
KARO_PROTOTYPE(KaroZone);



typedef struct KaroApplication KaroApplication;

// Starting and stopping the application
KARO_API void karoPreStartupApplication(void* arg);
KARO_API void karoWillFinishLaunchingApplication(void);
KARO_API void karoPostStartupApplication(void* arg);
KARO_API KaroWork* karoSpawnApplicationWork(void);
KARO_API void karoCloseApplicationZone(KaroZone* zone);
KARO_API void karoCloseApplicationWork(KaroWork* work);
KARO_API void karoSaveApplicationAllWork(void);
KARO_API void karoShutdownApplication(void* arg);
KARO_API void karoAlertNewVersion(void);

KARO_API void* karoGetOpenGLLib(void);
KARO_API void* karoGetMetalLib(void);

void karoSetOffscreenRendererUsesMetal(NABool useMetal);
NABool karoGetOffscreenRendererUsesMetal(void);
KaroOutputContext* karoGetOffscreenRendererMetal(void);
KaroOutputContext* karoGetOffscreenRendererOpenGL(void);
size_t karoGetSubpixels(void);

// Defining the applicaton modal info.
KARO_API void karoSetApplicationProgress(const NAString* infoText);
KARO_API void karoSetApplicationProgressReady(void);
KARO_API void karoSetApplicationProgressUndefined(void);

KARO_API void karoPerformApplicationNew(NAReaction reaction);
KARO_API void karoPerformApplicationOpen(NAReaction reaction);
KARO_API void karoPerformApplicationClose(NAReaction reaction);
KARO_API void karoPerformApplicationSave(NAReaction reaction);
KARO_API void karoPerformApplicationSaveAs(NAReaction reaction);
KARO_API void karoPerformApplicationSaveAll(NAReaction reaction);
KARO_API void karoPerformApplicationExport(NAReaction reaction);
KARO_API void karoPerformApplicationPrint(NAReaction reaction);
KARO_API void karoPerformApplicationNewWorkView(NAReaction reaction);
KARO_API void karoPerformApplicationCanvas(NAReaction reaction);
KARO_API void karoPerformApplicationSymbolEditor(NAReaction reaction);
KARO_API void karoPerformApplicationPreferences(NAReaction reaction);
KARO_API void karoPerformApplicationAbout(NAReaction reaction);
KARO_API void karoPerformApplicationOnlineHelp(NAReaction reaction);
KARO_API void karoPerformApplicationQuit(NAReaction reaction);

KARO_API void karoPerformApplicationUndo(NAReaction reaction);
KARO_API void karoPerformApplicationRedo(NAReaction reaction);
KARO_API void karoPerformApplicationCut(NAReaction reaction);
KARO_API void karoPerformApplicationCopy(NAReaction reaction);
KARO_API void karoPerformApplicationPaste(NAReaction reaction);
KARO_API void karoPerformApplicationSelectAll(NAReaction reaction);
KARO_API void karoPerformApplicationDeselectAll(NAReaction reaction);
KARO_API void karoPerformApplicationDeleteSelectedContents(NAReaction reaction);

// Getting the global ui manager object
KARO_API KaroUIManager* karoGetApplicationUIManager(void);

// Getting the currently active work and zone
KARO_API const KaroZone* karoGetActiveZoneConst(void);
KARO_API KaroZone* karoGetActiveZoneMutable(void);

// Check whether there are unsaved works.
KARO_API NAString* karoNewApplicationUnsavedDocumentsString(void);

// Getting the application wide modal state
KARO_API const KaroModalInfo* karoGetApplicationModalInfo(void);

KARO_API KaroWork* karoGetApplicationWorkWithUrl(const NAUTF8Char* url);

// Implemented in KaroNSApplication.m
KARO_UIAPI NABool isOpenGLAPIAvailable(void);
KARO_UIAPI NABool isMetalAPIAvailable(void);
KARO_UIAPI NASize karoGetApplicationPageBounds();
KARO_UIAPI void karoOpenPageLayout(void);
// Implemented in KaroPrintView.m
KARO_UIAPI void karoPrintWork(const KaroWork* work);



#endif // KARO_APPLICATION_INCLUDED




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
