
#include "NAUtility/NAMemory.h"

#include "../../Business/KaroSymbolData.h"
#include "KaroAsset.h"
#include "KaroAssetIds.h"

// Includes with the sub functions:
#include "KaroSymbolAssetASCII_32_47II.h"
#include "KaroSymbolAssetASCII_48_63II.h"
#include "KaroSymbolAssetASCII_64_79II.h"
#include "KaroSymbolAssetASCII_80_95II.h"
#include "KaroSymbolAssetASCII_96_111II.h"
#include "KaroSymbolAssetASCII_112_126II.h"



KARO_HDEF KaroSymbolData* karo_NewSymbolDataWithFontAsset(KaroFontAssetId id) {
  if((id >= KARO_FONT_ASSET_32)
    && (id <= KARO_FONT_ASSET_47))
  {
    return karoNewSymbolDataWithAssetASCII_32_47(id);
  }else if((id >= KARO_FONT_ASSET_48)
    && (id <= KARO_FONT_ASSET_63))
  {
    return karoNewSymbolDataWithAssetASCII_48_63(id);
  }else if((id >= KARO_FONT_ASSET_64)
    && (id <= KARO_FONT_ASSET_79))
  {
    return karoNewSymbolDataWithAssetASCII_64_79(id);
  }else if((id >= KARO_FONT_ASSET_80)
    && (id <= KARO_FONT_ASSET_95))
  {
    return karoNewSymbolDataWithAssetASCII_80_95(id);
  }else if((id >= KARO_FONT_ASSET_96)
    && (id <= KARO_FONT_ASSET_111))
  {
    return karoNewSymbolDataWithAssetASCII_96_111(id);
  }else if((id >= KARO_FONT_ASSET_112)
    && (id <= KARO_FONT_ASSET_126))
  {
    return karoNewSymbolDataWithAssetASCII_112_126(id);
  }else{
    #ifndef NDEBUG
      karoError("id is not in any valid range");
    #endif
  }
  return NA_NULL;
}



KARO_DEF void karoStartupFontSymbols(KaroSymbolData** symbolData) {
  for(size_t i = 0; i < KARO_FONT_ASSET_COUNT; ++i) {
    symbolData[i] = karo_NewSymbolDataWithFontAsset((KaroFontAssetId)i);
  }
}



KARO_DEF void karoShutdownFontSymbols(KaroSymbolData** symbolData) {
  for(size_t i = 0; i < KARO_FONT_ASSET_COUNT; ++i) {
    naDelete(symbolData[i]);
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
