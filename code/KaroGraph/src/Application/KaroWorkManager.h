
#ifndef KARO_DOCUMENT_MANAGER_INCLUDED
#define KARO_DOCUMENT_MANAGER_INCLUDED

#include "KaroCommon.h"

KARO_PROTOTYPE(NAString);
KARO_PROTOTYPE(KaroDocument);
KARO_PROTOTYPE(KaroUIManager);
KARO_PROTOTYPE(KaroWork);
KARO_PROTOTYPE(KaroZone);



typedef struct KaroWorkManager KaroWorkManager;

KARO_API KaroWorkManager* karoAllocWorkManager(void);
KARO_API void karoDeallocWorkManager(KaroWorkManager* workManager);

KARO_API KaroWork* karoSpawnWorkManagerWork(
  KaroWorkManager* workManager);
KARO_API void karoSpawnWorkManagerWorkWindow(
  KaroUIManager* uiManager);
KARO_API void karoKillWorkManagerWorkIfZoneless(
  KaroWorkManager* workManager,
  KaroWork* work);
KARO_API KaroWork* karoGetWorkManagerNextWork(
  KaroWorkManager* workManager,
  KaroWork* work);
KARO_API void karoCloseWorkManagerWork(
  KaroWorkManager* workManager,
  KaroUIManager* uiManager,
  KaroWork* work);
KARO_API void karoSaveWorkManagerAllWork(
  KaroWorkManager* workManager);

KARO_API NAString* karoNewWorkManagerUnsavedDocumentsString(
  KaroWorkManager* workManager);

KARO_API void karoRegisterWork(
  KaroWorkManager* workManager,
  KaroWork* work);
KARO_API void karoUnregisterWork(
  KaroWorkManager* workManager,
  KaroWork* work);

KARO_API size_t karoGetWorkManagerWorkCount(
  const KaroWorkManager* workManager);

KARO_API KaroWork* karoGetWorkManagerWorkWithUrl(
  KaroWorkManager* workManager,
  const NAUTF8Char* url);

KARO_API void karoRebuildWorkManagerImages(
  KaroWorkManager* workManager);

#endif // KARO_DOCUMENT_MANAGER_INCLUDED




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
