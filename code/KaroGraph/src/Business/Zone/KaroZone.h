
#ifndef KARO_ZONE_INCLUDED
#define KARO_ZONE_INCLUDED

#include "../../Application/KaroCommon.h"

#include "NAMath/NACoord.h"
#include "NAApp/NAApp.h"

KARO_PROTOTYPE(KaroElement);
KARO_PROTOTYPE(KaroModalInfo);
KARO_PROTOTYPE(KaroToolStatus);
KARO_PROTOTYPE(KaroUIManager);
KARO_PROTOTYPE(KaroWindowController);
KARO_PROTOTYPE(KaroWork);



typedef enum {
  transformationChanged,
  cursorChanged,
  ZONE_SIGNALS_COUNT
} KaroZoneSignal;

size_t karoGetZoneTopic(void);



typedef struct KaroZone KaroZone;

typedef enum{
  KARO_HIGHLIGHT_TYPE_NONE,       // No highlighting whatsoever.
  KARO_HIGHLIGHT_TYPE_HOVER,      // One haka the mouse hovers over
  KARO_HIGHLIGHT_TYPE_COVER,      // The Rectangle covered by the eraser cursor.
  KARO_HIGHLIGHT_TYPE_TEXT,       // The Text marking
  KARO_HIGHLIGHT_TYPE_FIRST,      // The first position clicked
  KARO_HIGHLIGHT_TYPE_LAST,       // The final position
  KARO_HIGHLIGHT_TYPE_BOTH,       // First and Last
  KARO_HIGHLIGHT_TYPE_BORDER      // A border around the drag rect
} KaroHighlightType;

#define KARO_FLAG_ZONE_MOUSE_VALID              0x0001
#define KARO_FLAG_ZONE_MOUSE_DELTA_VALID        0x0002
#define KARO_FLAG_ZONE_TOOL_IN_USE              0x0004
#define KARO_FLAG_ZONE_SELECTION_DRAGGING       0x0020

KaroZone* karoAllocZone(KaroWork* work, KaroUIManager* uiManager);
void karoDeallocZone(KaroZone* zone, KaroUIManager* uiManager);

KARO_API const KaroWork*      karoGetZoneWorkConst(const KaroZone* zone);
KARO_API KaroWork*            karoGetZoneWorkMutable(KaroZone* zone);
KARO_API KaroToolStatus*      karoGetZoneToolStatus(const KaroZone* zone);
KARO_API const KaroModalInfo* karoGetZoneModalInfo(const KaroZone* zone);

// Copies the contents
KARO_API void karoSetZoneToolStatus(KaroZone* zone, const KaroToolStatus* toolStatus);

KARO_API NABool karoHasZoneValidMouse(const KaroZone* zone);
KARO_API NABool karoIsZoneToolInUse(const KaroZone* zone);

double karoGetZoneZoom(const KaroZone* zone);
void karoSetZoneZoom(KaroZone* zone, double zoom);
void karoZoomZoneIn(KaroZone* zone);
void karoZoomZoneOut(KaroZone* zone);

NAPos karoGetZoneMouseDelta(const KaroZone* zone);
double karoGetZoneUIScale(const KaroZone* zone);

NABool handleZoneKeyDown(KaroZone* zone);
void handleZoneKeyUp(KaroZone* zone);

void karoCenterZone(KaroZone* zone);
NAPos karoGetZoneCenter(const KaroZone* zone);
NAPos karoGetZonePPCenter(const KaroZone* zone);
void karoSetZoneCenter(KaroZone* zone, NAPos center);
void karoSetZoneCenterRelative(KaroZone* zone, NAPos shift);

KARO_API KaroTool karoGetZoneTool(const KaroZone* zone);
KARO_API void karoSetZoneTool(KaroZone* zone, KaroTool tool);

NABool karoGetZoneFlag(const KaroZone* zone, uint32 flag);
void   karoSetZoneFlag(KaroZone* zone, uint32 flag, NABool set);
NABool karoToggleZoneFlag(KaroZone* zone, uint32 flag);

NAPos karoGetZonePPCursorMouse(const KaroZone* zone);
NARect karoGetZoneCursorCover(const KaroZone* zone);

NAPos karoGetZoneFirstPos(const KaroZone* zone);

void karoSetZoneFirstPos(KaroZone* zone, NAPos pos);
NAPos karoGetZoneLastPos(const KaroZone* zone);
NAPos karoGetZonePrevPos(const KaroZone* zone);
NAPos karoGetZoneCurPos(const KaroZone* zone);

const KaroElement* karoGetZoneHoverElementConst(const KaroZone* zone);
KaroElement* karoGetZoneHoverElementMutable(KaroZone* zone);

KaroElement* karoGetZoneFirstElement(KaroZone* zone);

KaroHighlightType karoGetZoneHighlightType(const KaroZone* zone);

// todo move to action
void karoMoveZoneSelectionBasedOnKey(
  KaroZone* zone,
  NAKeyCode keyCode);

void karoCaptureZoneMouseInput(KaroZone* zone, NABool insideWindow, NARect viewBounds, NAPos viewMouse, NAPos deltamouse);

void karoHoverZoneAction(KaroZone* zone);
void karoStartZoneAction(KaroZone* zone);
void karoPerformZoneHoverAction(KaroZone* zone);

void karoPerformZoneCut(KaroZone* zone);
void karoPerformZoneCopy(KaroZone* zone);
void karoPerformZonePaste(KaroZone* zone);

NAPos karoGetZoneActionDelta(const KaroZone* zone);

void karoRestrictZoneActionToAxis(KaroZone* zone, NABool considerPrimary);

void karoSetZoneInteractionStatus(KaroZone* zone, KaroInteractionStatus status);

void karoUpdateZoneStatusStrings(KaroZone* zone);

NARect karoGetZoneViewRect(const KaroZone* zone);
void karoSetZoneViewRect(const KaroZone* zone, NARect rect);

// Puts the window of the zone topmost and activates it as a key window.
void karoAscendZoneWindow(const KaroZone* zone);

void karoMarkZoneChanged(KaroZone* zone, NABool changed);

#endif // KARO_ZONE_INCLUDED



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
