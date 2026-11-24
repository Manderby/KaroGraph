
#include "KaroModalInfo.h"

#include "NAUtility/NAMemory.h"
#include "NAUtility/NANotifier.h"
#include "NAUtility/NAString.h"



static size_t karo_modalInfoTopic = 0;
size_t karoGetModalInfoTopic() {
  if(!karo_modalInfoTopic) {
    karo_modalInfoTopic = naRegisterTopic(MODAL_INFO_SIGNALS_COUNT);
  }
  return karo_modalInfoTopic;
}



struct KaroModalInfo{
  KaroInteractionStatus status;
  NAString* text;
};



KARO_DEF KaroModalInfo* karoAllocModalInfo() {
  KaroModalInfo* info = naAlloc(KaroModalInfo);
  info->status = KARO_INTERACTION_STATUS_UNDEFINED;
  info->text = NA_NULL;
  return info; 
}



KARO_DEF void karoDeallocModalInfo(KaroModalInfo* info) {
  if(info->text) {naDelete(info->text);}
  naFree(info);
}



KARO_DEF const NAString* karoGetModalInfoText(const KaroModalInfo* info) {
  return info->text;
}



KARO_DEF KaroInteractionStatus karoGetModalInfoInteractionStatus(const KaroModalInfo* info) {
  return info->status;
}



KARO_DEF NABool karoGetModalInfoAllowChanges(const KaroModalInfo* info) {
  return (info->status == KARO_INTERACTION_STATUS_CONDENSED) || (info->status == KARO_INTERACTION_STATUS_EXPANDED);
}



KARO_DEF void karoSetModalInfoInteractionStatus(KaroModalInfo* info, KaroInteractionStatus status) {
  NABool didChange = info->status != status;
  info->status = status;
  if(didChange) {
    naPublish(info, karoGetModalInfoTopic(), statusChanged, NA_NULL);
  }
}



KARO_DEF void karoSetModalInfoProgress(KaroModalInfo* info, const NAString* infoText) {
  info->status = KARO_INTERACTION_STATUS_PROGRESS;
  if(info->text) {naDelete(info->text);}
  if(infoText == NA_NULL) {
    info->text = NA_NULL;
  }else{
    info->text = naNewStringExtraction(infoText, 0, -1);
  }
  naPublish(info, karoGetModalInfoTopic(), statusChanged, NA_NULL);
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
