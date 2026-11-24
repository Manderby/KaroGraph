
#include "KaroWorkManager.h"

#include "NAStruct/NAList.h"
#include "NAUtility/NAMemory.h"

#include "../Business/Zone/KaroZone.h"
#include "../Business/KaroDocument.h"
#include "../Business/KaroWork.h"
#include "../Presentation/KaroUIManager.h"
#include "KaroApplication.h"
#include "KaroTranslator.h"



struct KaroWorkManager {
  NAList works;

  size_t newDocumentNumber;
};



KARO_DEF KaroWorkManager* karoAllocWorkManager() {
  KaroWorkManager* workManager = naAlloc(KaroWorkManager);
  
  naInitList(&workManager->works);
  
  workManager->newDocumentNumber = 1;

  return workManager;
}



KARO_DEF void karoDeallocWorkManager(KaroWorkManager* workManager) {
  naClearList(&workManager->works, (NAMutator)karoDeallocWork);

  naFree(workManager);
}



KARO_DEF KaroWork* karoSpawnWorkManagerWork(
  KaroWorkManager* workManager)
{
  const NAUTF8Char* newDocName = karoTranslate(KaroNewDocumentWithNumber);
  NAUTF8Char* baseName = naAllocSprintf(
    NA_FALSE,
    newDocName,
    workManager->newDocumentNumber);
  workManager->newDocumentNumber++;

  KaroWork* work = karoAllocWork(baseName);
  naFree(baseName);
  
  naAddListLastMutable(&workManager->works, work);
    
  return work;
}



KARO_DEF void karoSpawnWorkManagerWorkWindow(
  KaroUIManager* uiManager)
{
  KaroZone* zone = karoGetActiveZoneMutable();
  KaroWork* work = karoGetZoneWorkMutable(zone);
  karoSpawnWorkZone(work, uiManager);
}



KARO_DEF void karoKillWorkManagerWorkIfZoneless(
  KaroWorkManager* workManager,
  KaroWork* work)
{
  // Cleanup after the zone has been removed.
  if(karoGetWorkZoneCount(work) != 0)
    return;

  NAListIterator it = naMakeListModifier(&workManager->works);
  naLocateListData(&it, work);
  if(naIsListAtInitial(&it)) {
    #if NA_DEBUG
      karoError("Work not found in workManager");
    #endif
  }else{
    naRemoveListCurMutable(&it, NA_FALSE);
  }
  naClearListIterator(&it);
  
  karoDeallocWork(work);

  if(naIsListEmpty(&workManager->works)) {
    naStopApplication();
  }
}


KARO_DEF KaroWork* karoGetWorkManagerNextWork(
  KaroWorkManager* workManager,
  KaroWork* work)
{
  KaroWork* retWork = NA_NULL;
  NAListIterator it = naMakeListMutator(&workManager->works);
  naLocateListData(&it, work);
  if(naIsListAtInitial(&it)) {
    #if NA_DEBUG
      karoError("Work not found in workManager");
    #endif
  }else{
    naIterateListBack(&it);
    if(!naIsListAtInitial(&it)) {
      retWork = naGetListCurMutable(&it);
    }else{
      retWork = naGetListLastMutable(&workManager->works);
    }
  }
  naClearListIterator(&it);
  return retWork != work ? retWork : NA_NULL;
}

KARO_DEF void karoCloseWorkManagerWork(
  KaroWorkManager* workManager,
  KaroUIManager* uiManager,
  KaroWork* work)
{
  if(work) {
    karoCloseWorkZone(work, NA_NULL, workManager, uiManager);
    karoKillWorkManagerWorkIfZoneless(
      workManager,
      work);
  }else{
    // We repeat until there is no more work left.
    while(NA_TRUE) {
      if(naIsListEmpty(&workManager->works)) { break; }
      work = naGetListFirstMutable(&workManager->works);
      karoCloseWorkZone(work, NA_NULL, workManager, uiManager);
      karoKillWorkManagerWorkIfZoneless(
        workManager,
        work);
    }
  }
}

KARO_DEF void karoSaveWorkManagerAllWork(KaroWorkManager* workManager) {
  NAListIterator it = naMakeListMutator(&workManager->works);
  while(naIterateList(&it)) {
    KaroWork* work = naGetListCurMutable(&it);
    karoSaveWork(work);
  }
  naClearListIterator(&it);
}


KARO_DEF NAString* karoNewWorkManagerUnsavedDocumentsString(
  KaroWorkManager* workManager)
{
  NAString* ret = naNewString();
  NAListIterator it = naMakeListAccessor(&workManager->works);
  while(naIterateList(&it)) {
    const KaroWork* work = naGetListCurConst(&it);
    if(!karoIsWorkAtSavePoint(work)) {
      const KaroDocument* doc = karoGetWorkDocumentConst(work);
      NAString* newRet = naNewStringWithFormat(
        "%s\n%s",
        naGetStringUTF8Pointer(ret),
        karoGetDocumentBaseName(doc));
      naDelete(ret);
      ret = newRet;
    }
  }
  naClearListIterator(&it);
  return ret;
}



KARO_DEF size_t karoGetWorkManagerWorkCount(
  const KaroWorkManager* workManager)
{
  return naGetListCount(&workManager->works);
}



KARO_DEF KaroWork* karoGetWorkManagerWorkWithUrl(KaroWorkManager* workManager, const NAUTF8Char* url) {
  NAListIterator it = naMakeListMutator(&workManager->works);
  KaroWork* retValue = NA_NULL;
  while(naIterateList(&it)) {
    KaroWork* work = naGetListCurMutable(&it);
    const KaroDocument* doc = karoGetWorkDocumentConst(work);
    const NAUTF8Char* docUrl = karoGetDocumentUrl(doc);
    if(docUrl && naEqualUTF8CStringLiterals(docUrl, url, 0, NA_FALSE)) {
      retValue = work;
      break;
    }
  }
  naClearListIterator(&it);
  return retValue;
}



KARO_DEF void karoRebuildWorkManagerImages(KaroWorkManager* workManager) {
  NAListIterator it = naMakeListMutator(&workManager->works);
  while(naIterateList(&it)) {
    KaroWork* work = naGetListCurMutable(&it);
    karoRebuildWorkSymbolImages(work);
  }
  naClearListIterator(&it);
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
