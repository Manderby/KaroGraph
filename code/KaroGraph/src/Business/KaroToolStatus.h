
#ifndef KARO_TOOL_STATUS_INCLUDED
#define KARO_TOOL_STATUS_INCLUDED

#include "../Application/KaroCommon.h"
#include "../Presentation/KaroColorIds.h"

#include <stddef.h>

KARO_PROTOTYPE(NAJSONWorker);
KARO_PROTOTYPE(NAJSONRuleSet);



typedef struct KaroToolStatus KaroToolStatus;

typedef enum {
  colorSelectionChanged,
  toolSelectionChanged,
  symbolSelectionChanged,
  visualHelperChanged,
  TOOL_STATUS_SIGNALS_COUNT
} KaroToolStatusSignal;

size_t karoGetToolStatusTopic(void);



// Allocation and deallocation
KARO_API KaroToolStatus*   karoAllocToolStatus(void);
KARO_API void              karoDeallocToolStatus(KaroToolStatus* status);
KARO_API void              karoFillToolStatus(KaroToolStatus* status, const KaroToolStatus* newStatus);

// Get and set the current symbol or color
KARO_API KaroSymbolId      karoGetToolStatusSymbolId(const KaroToolStatus* status);
KARO_API void              karoSetToolStatusSymbolId(KaroToolStatus* status, KaroSymbolId symbolId);
KARO_API KaroColorId       karoGetToolStatusColorId(const KaroToolStatus* status);
KARO_API void              karoSetToolStatusColorId(KaroToolStatus* status, KaroColorId colorId);

// Get the individual quick symbols and colors
KARO_API KaroSymbolId      karoGetToolStatusQuickSymbolId(const KaroToolStatus* status, size_t index);
KARO_API KaroColorId       karoGetToolStatusQuickColorId(const KaroToolStatus* status, size_t index);
  
// Get and set the currently selected index of the quick symbols and colors
KARO_API size_t            karoGetToolStatusQuickSymbolIndex(const KaroToolStatus* status);
KARO_API void              karoSetToolStatusQuickSymbolIndex(KaroToolStatus* status, size_t index);
KARO_API size_t            karoGetToolStatusQuickColorIndex(const KaroToolStatus* status);
KARO_API void              karoSetToolStatusQuickColorIndex(KaroToolStatus* status, size_t index);

// Get and set the line thickness
KARO_API KaroLineThickness karoGetToolStatusLineThickness(const KaroToolStatus* status);
KARO_API void              karoSetToolStatusLineThickness(KaroToolStatus* status, KaroLineThickness lineThickness);

// Get and set the arrow Head
KARO_API KaroArrowHead     karoGetToolStatusArrowHead(const KaroToolStatus* status);
KARO_API void              karoSetToolStatusArrowHead(KaroToolStatus* status, KaroArrowHead arrowHead);

// Get and set the tool currently selected (ignoring hand status)
KARO_API KaroTool          karoGetToolStatusTool(const KaroToolStatus* status);
KARO_API void              karoSetToolStatusTool(KaroToolStatus* status, KaroTool tool);

// Get and set the hand tool status
KARO_API NABool            karoIsToolStatusHandInUse(const KaroToolStatus* status);
KARO_API void              karoSetToolStatusHandKeyPressed(KaroToolStatus* status, NABool set);
KARO_API void              karoSetToolStatusHandMousePressed(KaroToolStatus* status, NABool set);
KARO_API void              karoClearToolStatusHand(KaroToolStatus* status);

// Get and set the eraser tool status
KARO_API NABool            karoIsToolStatusEraserInUse(const KaroToolStatus* status);
KARO_API void              karoSetToolStatusEraserMousePressed(KaroToolStatus* status, NABool set);
KARO_API void              karoClearToolStatusEraser(KaroToolStatus* status);

// Get and toggle the ruler being visible
KARO_API NABool            karoGetToolStatusGridVisible(const KaroToolStatus* status);
KARO_API NABool            karoToggleToolStatusGridVisible(KaroToolStatus* status);
KARO_API NABool            karoGetToolStatusCrosshairVisible(const KaroToolStatus* status);
KARO_API NABool            karoToggleToolStatusCrosshairVisible(KaroToolStatus* status);
KARO_API NABool            karoGetToolStatusRulerVisible(const KaroToolStatus* status);
KARO_API NABool            karoToggleToolStatusRulerVisible(KaroToolStatus* status);

// Creates a JSON ruleset for reading and writing.
KARO_HDEF NAJSONRuleSet*   karo_registerRulesetToolStatus(NAJSONWorker* worker);


#endif // KARO_TOOL_STATUS_INCLUDED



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
