
#include "NAVisual/NAColor.h"
#include "NAVisual/NAImage.h"
#include "NAUtility/NAMemory.h"

#include "KaroAsset.h"
#include "../../Application/KaroPreferences.h"
#include "../../Presentation/KaroColor.h"
#include "../../Presentation/KaroImageSet.h"
#include "../../Presentation/KaroUIMetrics.h"






KARO_DEF void karoStartupColorImageSets(NAImageSet** imageSets, NAImageSet** imageSetsSelected, double factor) {
  KaroToolsSize toolsSize = karoGetPrefsToolsSize();

  for(size_t i = 0; i < KARO_COLOR_PALETTE_COUNT; ++i) {
    imageSets[i] = karoCreateImageSetWithColor(
      (KaroColorId)i,
      toolsSize);
    imageSetsSelected[i] = karoCreateImageSetWithSelectedColor(
      (KaroColorId)i,
      toolsSize);
  }
}



KARO_DEF void karoShutdownColorImageSets(NAImageSet** imageSets, NAImageSet** imageSetsSelected) {
  for(size_t i = 0; i < KARO_COLOR_PALETTE_COUNT; ++i) {
    if(imageSets[i]) {naRelease(imageSets[i]);}
    if(imageSetsSelected[i]) {naRelease(imageSetsSelected[i]);}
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
