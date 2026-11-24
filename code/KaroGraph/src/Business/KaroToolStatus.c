
#include "KaroToolStatus.h"

#include "NAApp/NAPreferences.h"
#include "NAUtility/NAJSON.h"
#include "NAUtility/NAMemory.h"
#include "NAUtility/NANotifier.h"

#include "KaroDocument.h"
#include "../Application/KaroPreferences.h"



#define KARO_TOOL_HAND_STATUS_KEY_PRESSED              0x0001
#define KARO_TOOL_HAND_STATUS_MOUSE_PRESSED            0x0002
#define KARO_TOOL_HAND_STATUS_MASK                     0x0003
#define KARO_TOOL_ERASER_STATUS_MOUSE_PRESSED          0x0004
#define KARO_TOOL_STATUS_FLAG_SHOW_GRID                0x0040
#define KARO_TOOL_STATUS_FLAG_SHOW_CROSSHAIR           0x0080
#define KARO_TOOL_STATUS_FLAG_SHOW_RULER               0x0100

#define KARO_QUICK_SYMBOL_COUNT 5
#define KARO_QUICK_COLOR_COUNT 5

struct KaroToolStatus{
  KaroSymbolId quickSymbolIds[KARO_QUICK_SYMBOL_COUNT];
  KaroColorId quickColorIds[KARO_QUICK_COLOR_COUNT];
  size_t quickSymbolIndex;
  size_t quickColorIndex;
  KaroLineThickness lineThickness;
  KaroArrowHead arrowHead;
  KaroTool tool;
  uint32 flags;
};



KARO_HDEF NAJSONRuleSet* karo_registerRulesetToolStatus(NAJSONWorker* worker) {
  NAJSONRuleSet* ruleSet = naRegisterJSONRuleSet(worker);
  naAddJSONRule(ruleSet, "quickSymbolIds", naNewJSONRuleFixedArrayUInt8(offsetof(KaroToolStatus, quickSymbolIds), KARO_QUICK_SYMBOL_COUNT));
  naAddJSONRule(ruleSet, "quickColorIds", naNewJSONRuleFixedArrayInt32(offsetof(KaroToolStatus, quickColorIds), KARO_QUICK_SYMBOL_COUNT));
  naAddJSONRule(ruleSet, "quickSymbolIndex", naNewJSONRuleInt32(offsetof(KaroToolStatus, quickSymbolIndex)));
  naAddJSONRule(ruleSet, "quickColorIndex", naNewJSONRuleInt32(offsetof(KaroToolStatus, quickColorIndex)));
  naAddJSONRule(ruleSet, "lineThickness", naNewJSONRuleInt32(offsetof(KaroToolStatus, lineThickness)));
  naAddJSONRule(ruleSet, "arrowHead", naNewJSONRuleInt32(offsetof(KaroToolStatus, arrowHead)));
  naAddJSONRule(ruleSet, "tool", naNewJSONRuleInt32(offsetof(KaroToolStatus, tool)));
  naAddJSONRule(ruleSet, "flags", naNewJSONRuleInt32(offsetof(KaroToolStatus, flags)));
  return ruleSet;
}



static size_t karo_toolStatusTopic = 0;
size_t karoGetToolStatusTopic() {
  if(!karo_toolStatusTopic) {karo_toolStatusTopic = naRegisterTopic(TOOL_STATUS_SIGNALS_COUNT);}
  return karo_toolStatusTopic;
}



KARO_DEF KaroToolStatus* karoAllocToolStatus() {
  KaroToolStatus* status = naAlloc(KaroToolStatus);
  
  status->quickSymbolIds[0] = 2; 
  status->quickSymbolIds[1] = 1; 
  status->quickSymbolIds[2] = 6; 
  status->quickSymbolIds[3] = 3; 
  status->quickSymbolIds[4] = 4; 
  status->quickSymbolIndex = 0;

  status->quickColorIds[0] = KARO_COLOR_BLACK; 
  status->quickColorIds[1] = KARO_COLOR_STRONG_RED; 
  status->quickColorIds[2] = KARO_COLOR_STRONG_YELLOW; 
  status->quickColorIds[3] = KARO_COLOR_STRONG_GREEN_BLUE; 
  status->quickColorIds[4] = KARO_COLOR_STRONG_BLUE; 
  status->quickColorIndex = 0;
  
  status->lineThickness = KARO_LINE_THICKNESS_1; 
  status->arrowHead = KARO_ARROW_HEAD_FILLED_SPEAR;
  
  status->tool = karoGetPrefsToolsCurrentTool();
  
  status->flags = 0;
  naSetFlagu32(&status->flags, KARO_TOOL_STATUS_FLAG_SHOW_GRID, karoGetPrefsToolsGridVisible());
  naSetFlagu32(&status->flags, KARO_TOOL_STATUS_FLAG_SHOW_RULER, karoGetPrefsToolsRulerVisible());
  naSetFlagu32(&status->flags, KARO_TOOL_STATUS_FLAG_SHOW_CROSSHAIR, karoGetPrefsToolsCrosshairVisible());
  
  return status;
}



KARO_DEF void karoDeallocToolStatus(KaroToolStatus* status) {
  naFree(status);
}

KARO_DEF void karoFillToolStatus(KaroToolStatus* status, const KaroToolStatus* newStatus) {
  *status = *newStatus;
  for(size_t i = 0; i < 5; ++i) {
    status->quickColorIds[i] = newStatus->quickColorIds[i];
    status->quickSymbolIds[i] = newStatus->quickSymbolIds[i];
  }
}



KARO_DEF KaroSymbolId karoGetToolStatusSymbolId(const KaroToolStatus* status) {
  return status->quickSymbolIds[status->quickSymbolIndex];
}

KARO_DEF void karoSetToolStatusSymbolId(KaroToolStatus* status, KaroSymbolId symbolId) {
  #ifndef NDEBUG
    if(symbolId >= KARO_DOCUMENT_SYMBOL_COUNT)
      karoError("Invalid symbolId");
  #endif
  status->quickSymbolIds[status->quickSymbolIndex] = symbolId;
  naPublish(status, karoGetToolStatusTopic(), symbolSelectionChanged, NA_NULL);
}



KARO_DEF KaroColorId karoGetToolStatusColorId(const KaroToolStatus* status) {
  return status->quickColorIds[status->quickColorIndex];
}

KARO_DEF void karoSetToolStatusColorId(KaroToolStatus* status, KaroColorId colorId) {
  #ifndef NDEBUG
    if(colorId >= KARO_COLOR_PALETTE_COUNT)
      karoError("Invalid colorId");
  #endif
  status->quickColorIds[status->quickColorIndex] = colorId;
  naPublish(status, karoGetToolStatusTopic(), colorSelectionChanged, NA_NULL);
}



KARO_DEF KaroSymbolId karoGetToolStatusQuickSymbolId(const KaroToolStatus* status, size_t index) {
  #ifndef NDEBUG
    if(index >= KARO_QUICK_SYMBOL_COUNT)
      karoCrash("Invalid index");
  #endif
  return status->quickSymbolIds[index];
}

KARO_DEF KaroColorId karoGetToolStatusQuickColorId(const KaroToolStatus* status, size_t index) {
  #ifndef NDEBUG
    if(index >= KARO_QUICK_COLOR_COUNT)
      karoCrash("Invalid index");
  #endif
  return status->quickColorIds[index];
}



KARO_DEF size_t karoGetToolStatusQuickSymbolIndex(const KaroToolStatus* status) {
  return status->quickSymbolIndex;
}

KARO_DEF void karoSetToolStatusQuickSymbolIndex(KaroToolStatus* status, size_t index) {
  #ifndef NDEBUG
    if(index >= KARO_QUICK_SYMBOL_COUNT)
      karoError("Invalid index");
  #endif
  NABool didChange = status->quickSymbolIndex != index;
  status->quickSymbolIndex = index;
  if(didChange) {
    naPublish(status, karoGetToolStatusTopic(), symbolSelectionChanged, NA_NULL);
  }
}



KARO_DEF size_t karoGetToolStatusQuickColorIndex(const KaroToolStatus* status) {
  return status->quickColorIndex;
}

KARO_DEF void karoSetToolStatusQuickColorIndex(KaroToolStatus* status, size_t index) {
  #ifndef NDEBUG
    if(index >= KARO_QUICK_COLOR_COUNT)
      karoError("Invalid index");
  #endif
  NABool didChange = status->quickColorIndex != index;
  status->quickColorIndex = index;
  if(didChange) {
    naPublish(status, karoGetToolStatusTopic(), colorSelectionChanged, NA_NULL);
  }
}



KARO_DEF KaroLineThickness karoGetToolStatusLineThickness(const KaroToolStatus* status) {
  return status->lineThickness;
}

KARO_DEF void karoSetToolStatusLineThickness(KaroToolStatus* status, KaroLineThickness lineThickness) {
  status->lineThickness = lineThickness;
  naPublish(status, karoGetToolStatusTopic(), toolSelectionChanged, NA_NULL);
}



KARO_DEF KaroArrowHead karoGetToolStatusArrowHead(const KaroToolStatus* status) {
  return status->arrowHead;
}

KARO_DEF void karoSetToolStatusArrowHead(KaroToolStatus* status, KaroArrowHead arrowHead) {
  status->arrowHead = arrowHead;
  naPublish(status, karoGetToolStatusTopic(), toolSelectionChanged, NA_NULL);
}



KARO_DEF KaroTool karoGetToolStatusTool(const KaroToolStatus* status) {
  return status->tool;
}
KARO_DEF void karoSetToolStatusTool(KaroToolStatus* status, KaroTool tool) {
  status->tool = tool;
  naPublish(status, karoGetToolStatusTopic(), toolSelectionChanged, NA_NULL);
}



KARO_DEF NABool karoIsToolStatusHandInUse(const KaroToolStatus* status) {
  return ((status->flags & KARO_TOOL_HAND_STATUS_MASK) != 0);
}

KARO_DEF void karoSetToolStatusHandKeyPressed(KaroToolStatus* status, NABool set) {
  naSetFlagu32(&status->flags, KARO_TOOL_HAND_STATUS_KEY_PRESSED, set);
  naPublish(status, karoGetToolStatusTopic(), toolSelectionChanged, NA_NULL);
}

KARO_DEF void karoSetToolStatusHandMousePressed(KaroToolStatus* status, NABool set) {
  naSetFlagu32(&status->flags, KARO_TOOL_HAND_STATUS_MOUSE_PRESSED, set);
  naPublish(status, karoGetToolStatusTopic(), toolSelectionChanged, NA_NULL);
}

KARO_DEF void karoClearToolStatusHand(KaroToolStatus* status) {
  naSetFlagu32(&status->flags, KARO_TOOL_HAND_STATUS_MASK, NA_FALSE);
  naPublish(status, karoGetToolStatusTopic(), toolSelectionChanged, NA_NULL);
}



KARO_DEF NABool karoIsToolStatusEraserInUse(const KaroToolStatus* status) {
  return ((status->flags & KARO_TOOL_ERASER_STATUS_MOUSE_PRESSED) != 0);
}
KARO_DEF void karoSetToolStatusEraserMousePressed(KaroToolStatus* status, NABool set) {
  naSetFlagu32(&status->flags, KARO_TOOL_ERASER_STATUS_MOUSE_PRESSED, set);
  naPublish(status, karoGetToolStatusTopic(), toolSelectionChanged, NA_NULL);
}
KARO_DEF void karoClearToolStatusEraser(KaroToolStatus* status) {
  naSetFlagu32(&status->flags, KARO_TOOL_ERASER_STATUS_MOUSE_PRESSED, NA_FALSE);
  naPublish(status, karoGetToolStatusTopic(), toolSelectionChanged, NA_NULL);
}



KARO_DEF NABool karoGetToolStatusGridVisible(const KaroToolStatus* status) {
  return naGetFlagu32(status->flags, KARO_TOOL_STATUS_FLAG_SHOW_GRID);
}

KARO_DEF NABool karoToggleToolStatusGridVisible(KaroToolStatus* status) {
  naToggleFlagu32(&status->flags, KARO_TOOL_STATUS_FLAG_SHOW_GRID);
  naPublish(status, karoGetToolStatusTopic(), visualHelperChanged, NA_NULL);
  return naGetFlagu32(status->flags, KARO_TOOL_STATUS_FLAG_SHOW_GRID);
}



KARO_DEF NABool karoGetToolStatusCrosshairVisible(const KaroToolStatus* status) {
  return naGetFlagu32(status->flags, KARO_TOOL_STATUS_FLAG_SHOW_CROSSHAIR);
}

KARO_DEF NABool karoToggleToolStatusCrosshairVisible(KaroToolStatus* status) {
  naToggleFlagu32(&status->flags, KARO_TOOL_STATUS_FLAG_SHOW_CROSSHAIR);
  naPublish(status, karoGetToolStatusTopic(), visualHelperChanged, NA_NULL);
  return naGetFlagu32(status->flags, KARO_TOOL_STATUS_FLAG_SHOW_CROSSHAIR);
}



KARO_DEF NABool karoGetToolStatusRulerVisible(const KaroToolStatus* status) {
  return naGetFlagu32(status->flags, KARO_TOOL_STATUS_FLAG_SHOW_RULER);
}

KARO_DEF NABool karoToggleToolStatusRulerVisible(KaroToolStatus* status) {
  naToggleFlagu32(&status->flags, KARO_TOOL_STATUS_FLAG_SHOW_RULER);
  naPublish(status, karoGetToolStatusTopic(), visualHelperChanged, NA_NULL);
  return naGetFlagu32(status->flags, KARO_TOOL_STATUS_FLAG_SHOW_RULER);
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
