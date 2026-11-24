
#ifndef KARO_MODAL_INFO_INCLUDED
#define KARO_MODAL_INFO_INCLUDED

#include "KaroCommon.h"

KARO_PROTOTYPE(NAString);



typedef enum {
  statusChanged,
  MODAL_INFO_SIGNALS_COUNT
} KaroModalInfoSignal;

size_t karoGetModalInfoTopic(void);



typedef struct KaroModalInfo KaroModalInfo;

// Allocation and deallocation
KARO_API KaroModalInfo* karoAllocModalInfo(void);
KARO_API void karoDeallocModalInfo(KaroModalInfo* info);

// Getting information about the modal state
KARO_API const NAString* karoGetModalInfoText(const KaroModalInfo* info);
KARO_API KaroInteractionStatus karoGetModalInfoInteractionStatus(const KaroModalInfo* info);
KARO_API NABool karoGetModalInfoAllowChanges(const KaroModalInfo* info);

// Setting the state
KARO_API void karoSetModalInfoProgress(KaroModalInfo* info, const NAString* infoText);
KARO_API void karoSetModalInfoInteractionStatus(KaroModalInfo* info, KaroInteractionStatus status);



#endif // KARO_MODAL_INFO_INCLUDED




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
