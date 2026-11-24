
#include "NAUtility/NANotifier.h"

#include "KaroTextCursor.h"

#include "../../Application/KaroApplication.h"
#include "../../Presentation/OutputContexts/KaroOutputContext.h"
#include "../../Presentation/KaroUIManager.h"
#include "../Chunk/KaroCellData.h"
#include "../KaroDocument.h"
#include "../KaroCanvas.h"
#include "../KaroWork.h"
#include "KaroToolAction.h"
#include "KaroZone.h"
#include "KaroZoneInternal.h"



NABool karoGetZoneTextCursorActive(const KaroZone* zone) {
  KaroTool tool = karoGetZoneTool(zone);
  return ((tool == KARO_TOOL_TEXT) && karoIsZoneToolInUse(zone));
}



NAPos karoGetZoneCursorText(const KaroZone* zone) {
  return zone->cursorText;
}



void karoSetZoneCursorText(KaroZone* zone, NAPos pos) {
  zone->cursorText = naMakePos(naRound(pos.x), naRound(pos.y));
  karoUpdateZoneStatusStrings(zone);
  
  naPublish(
    zone,
    karoGetZoneTopic(),
    cursorChanged,
    NA_NULL);
}



void karoSetZoneCursorTextShift(KaroZone* zone, NAPosi64 shift) {
  if(!naEqualPosi64(shift, naMakePosi64Zero())) {
    zone->cursorText.x += (double)(shift.x);
    zone->cursorText.y += (double)(shift.y);

    naPublish(
      zone,
      karoGetZoneTopic(),
      cursorChanged,
      NA_NULL);

    if(karoIsZoneToolInUse(zone)) {
      karoHandleZonePerformToolAction(zone);
    }
    karoEnsureZoneTextCursorInView(zone);
    karoUpdateZoneStatusStrings(zone);
  }
}



void karoMoveZoneTextCursorTop(KaroZone* zone) {
  const KaroDocument* doc = karoGetWorkDocumentConst(zone->work);
  const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
  const KaroRasterAspect aspect = karoGetCanvasRasterAspect(canvas);

  int64 lineHeight = karoGetRasterAspectLineHeight(aspect);
  karoSetZoneCursorTextShift(zone, naMakePosi64(0, lineHeight));
}



void karoMoveZoneTextCursorBottom(KaroZone* zone) {
  const KaroDocument* doc = karoGetWorkDocumentConst(zone->work);
  const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
  const KaroRasterAspect aspect = karoGetCanvasRasterAspect(canvas);

  int64 lineHeight = karoGetRasterAspectLineHeight(aspect);
  karoSetZoneCursorTextShift(zone, naMakePosi64(0, -lineHeight));
}



void karoMoveZoneTextCursorNewLine(KaroZone* zone) {
  NAPos curPos = karoGetZoneCursorText(zone);
  NAPos firstPos = karoGetZoneFirstPos(zone);
  karoSetZoneCursorText(zone, naMakePos(firstPos.x, curPos.y));
  karoMoveZoneTextCursorBottom(zone);
  karoEnsureZoneTextCursorInView(zone);
}



void karoMoveZoneTextCursorNextPos(KaroZone* zone) {
  NAPos curPos = karoGetZoneCursorText(zone);
  karoSetZoneCursorText(zone, naMakePos(curPos.x + 1., curPos.y));
  karoEnsureZoneTextCursorInView(zone);
}



void karoEnsureZoneTextCursorInView(KaroZone* zone) {
  NA_UNUSED(zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(zone->work);
  const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
  KaroRasterAspect aspect = karoGetCanvasRasterAspect(canvas);
  
  NASize viewSize = karoGetZoneViewRect(zone).size;
  NASize hakaSize = karoGetRasterAspectHakaSize(aspect, karoGetCanvasGridSpacing(canvas));
  NAPos center = karoGetZonePPCenter(zone);
  NARect viewRect = getViewRect(viewSize, center, zone->zoom, -10);
  if(!naContainsRectPoint(viewRect, karoConvertHakaToPointPos(hakaSize, zone->cursorText))) {
    karoSetZoneCenter(zone, zone->cursorText);

    naPublish(
      zone,
      karoGetZoneTopic(),
      cursorChanged,
      NA_NULL);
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
