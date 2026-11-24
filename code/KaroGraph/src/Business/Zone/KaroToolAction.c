
#include "NAApp/NAApp.h"
#include "NAMath/NAVectorAlgebra.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroMath.h"
#include "../../Application/KaroModalInfo.h"
#include "../Chunk/KaroCellData.h"
#include "../Elements/KaroElement.h"
#include "../KaroDocument.h"
#include "../KaroLayer.h"
#include "../KaroSymbolData.h"
#include "../KaroToolStatus.h"
#include "../KaroWork.h"
#include "KaroToolAction.h"
#include "KaroZone.h"



KARO_DEF void karoHandleZoneActivateToolAction(KaroZone* zone) {
  if(karoGetModalInfoAllowChanges(karoGetZoneModalInfo(zone))) {
    KaroTool tool = karoGetZoneTool(zone);
    KaroWork* work = karoGetZoneWorkMutable(zone);

    karoStartZoneAction(zone);
    
    NABool clearSelection = NA_TRUE;
    NABool commitChanges = NA_TRUE;
    NABool useTool = NA_TRUE;
    const KaroElement* hoverElem = karoGetZoneHoverElementConst(zone);
    
    const NAKeyStroke* keyStroke = naGetCurrentKeyStroke();
    NABool optionPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_OPTION);
    NABool commandPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_COMMAND);
    NABool shiftPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_SHIFT);

    switch(tool) {
    case KARO_TOOL_ARROW:
      if(karoIsElementObject(hoverElem)) {
      }else{
//        clearSelection = NA_FALSE;
//        commitChanges = NA_FALSE;
//        useTool = NA_FALSE;
      }
      break;

//    case KARO_TOOL_CURVE:
//      karoSetZoneFlag(zone, KARO_FLAG_ZONE_MOUSE_DELTA_VALID, NA_TRUE);
//      break;

    case KARO_TOOL_DIAMOND:
      karoSetZoneFlag(zone, KARO_FLAG_ZONE_MOUSE_DELTA_VALID, NA_TRUE);
      break;

    case KARO_TOOL_DRAW:
      break;

    case KARO_TOOL_ERASER:
      karoSetToolStatusEraserMousePressed(karoGetZoneToolStatus(zone), NA_TRUE);
      break;

    case KARO_TOOL_HAND:
      karoSetToolStatusHandMousePressed(karoGetZoneToolStatus(zone), NA_TRUE);
      clearSelection = NA_FALSE;
      commitChanges = NA_FALSE;
      break;
          
    case KARO_TOOL_HEXAGON:
      karoSetZoneFlag(zone, KARO_FLAG_ZONE_MOUSE_DELTA_VALID, NA_TRUE);
      break;

    case KARO_TOOL_LINE:
      karoSetZoneFlag(zone, KARO_FLAG_ZONE_MOUSE_DELTA_VALID, NA_TRUE);
      break;

    case KARO_TOOL_PAINT:
      break;

    case KARO_TOOL_RECTANGLE:
      karoSetZoneFlag(zone, KARO_FLAG_ZONE_MOUSE_DELTA_VALID, NA_TRUE);
      break;

    case KARO_TOOL_SELECTION:
      if(optionPressed && !commandPressed) {  // alt & command would be duplicate
        // Select only completely overlapping objects
        clearSelection = NA_FALSE;
        karoSetZoneFlag(zone, KARO_FLAG_ZONE_MOUSE_DELTA_VALID, NA_TRUE);
      }else if(shiftPressed) {
        // Select with existing selection
        clearSelection = NA_FALSE;
        karoSetZoneFlag(zone, KARO_FLAG_ZONE_MOUSE_DELTA_VALID, NA_TRUE);
      }else{
        const KaroLayer* selection = karoGetWorkSelectionConst(work);
        if(hoverElem && karoIsElementUseful(hoverElem) && karoDoesLayerContainElement(selection, hoverElem)) {
          // Dragging contents
          if(commandPressed && optionPressed) {
            // Duplicate and drag
            if(!karoIsWorkSelectionFloating(work)) {
              karoMakeWorkSelectionFloating(work, NA_TRUE);
            }
          }else{
            // Drag
            if(!karoIsWorkSelectionFloating(work)) {
              karoMakeWorkSelectionFloating(work, NA_FALSE);
            }
          }
          clearSelection = NA_FALSE;
          commitChanges = NA_FALSE;
          karoSetZoneFlag(zone, KARO_FLAG_ZONE_SELECTION_DRAGGING, NA_TRUE);
          karoSetZoneFlag(zone, KARO_FLAG_ZONE_MOUSE_DELTA_VALID, NA_TRUE);
        }else{
          // Select new region
          karoSetZoneFlag(zone, KARO_FLAG_ZONE_MOUSE_DELTA_VALID, NA_TRUE);
        }
      }
      break;

    case KARO_TOOL_TEXT:
      break;
                  
    default:
      #ifndef NDEBUG
        karoError("Unknown Tool while activating. This should not happen.");
      #endif
      break;
    }

    if(clearSelection) {
      karoClearWorkSelection(work);
    }
    if(commitChanges) {
      karoCommitWorkChanges(work);
    }
    if(useTool) {
      karoSetZoneFlag(zone, KARO_FLAG_ZONE_TOOL_IN_USE, NA_TRUE);
      karoHandleZonePerformToolAction(zone);
    }
  }
}



KARO_DEF void karoHandleZonePerformToolAction(KaroZone* zone) {
  if(karoGetModalInfoAllowChanges(karoGetZoneModalInfo(zone)) && karoIsZoneToolInUse(zone)) {
    KaroToolStatus* toolStatus = karoGetZoneToolStatus(zone);
    KaroWork* work = karoGetZoneWorkMutable(zone);
    const KaroDocument* doc = karoGetWorkDocumentConst(work);
    KaroLayer* layer = karoGetWorkLayerMutable(work);
    KaroTool tool = karoGetZoneTool(zone);

    const NAKeyStroke* keyStroke = naGetCurrentKeyStroke();
    NABool optionPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_OPTION);
    NABool commandPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_COMMAND);
    NABool shiftPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_SHIFT);

    karoPerformZoneHoverAction(zone);
    NARect dragRect;
    
    switch(tool) {

    case KARO_TOOL_ARROW:
      karoDiscardLayerChanges(layer);
      if(karoGetElementType(karoGetZoneFirstElement(zone)) != KARO_ELEMENT_CELL) {
        karoSetWorkArrow(
          work,
          karoGetZoneFirstElement(zone),
          karoGetZoneFirstPos(zone),
          karoGetZoneLastPos(zone),
          karoGetToolStatusArrowHead(toolStatus));
      }else{
        if(shiftPressed) {
          karoRestrictZoneActionToAxis(zone, NA_TRUE);
        }
        NAPos firstPos = karoMakePosWithSubPos(karoGetZoneFirstPos(zone));
        NAPos lastPos = karoMakePosWithSubPos(karoGetZoneLastPos(zone));
        NAVec2d arrowDiff = {lastPos.x - firstPos.x, lastPos.y - firstPos.y};
        if(arrowDiff[0] == 0. && arrowDiff[1] == 0.) {
          arrowDiff[0] = 2.;
        }else{
          naMulV2dS(arrowDiff, 2. * naInv(naLengthV2d(arrowDiff)));
        }
        switch(karoGetToolStatusLineThickness(toolStatus)) {
        case KARO_LINE_THICKNESS_3:
          naMulV2dS(arrowDiff, 2.);
          break;
        case KARO_LINE_THICKNESS_5:
          naMulV2dS(arrowDiff, 3.);
          break;
        default:
          break;
        }
        NAPos prevPos = naMakePos(firstPos.x - arrowDiff[0], firstPos.y - arrowDiff[1]);
        karoSetWorkLine(
          work,
          prevPos,
          firstPos,
          KARO_ARROW_HEAD_NONE,
          karoGetToolStatusArrowHead(toolStatus),
          NA_NULL,
          NA_NULL,
          karoGetToolStatusLineThickness(toolStatus),
          karoGetToolStatusColorId(toolStatus),
          NA_FALSE);
      }
      break;
//    case KARO_TOOL_CURVE:
//      karoDiscardLayerChanges(layer);
//      karoSetWorkCurve(
//        zone->work,
//        karoGetZoneFirstPos(zone),
//        karoGetZoneLastPos(zone),
//        optionPressed,
//        commandPressed,
//        karoGetZoneFirstElement(zone),
//        karoGetZoneHoverElementMutable(zone),
//        karoGetToolStatusLineThickness(toolStatus),
//        karoGetToolStatusColorId(toolStatus));
//      break;
    case KARO_TOOL_DIAMOND:
      karoDiscardLayerChanges(layer);
      karoSetWorkDiamond(
        work,
        karoGetZoneFirstPos(zone),
        karoGetZoneLastPos(zone),
        commandPressed,
        shiftPressed,
        karoGetToolStatusLineThickness(toolStatus),
        karoGetToolStatusColorId(toolStatus));
      break;
    case KARO_TOOL_DRAW:
      if(shiftPressed) {
        karoRestrictZoneActionToAxis(zone, NA_TRUE);
      }
      KaroCellData data = {
        karoGetToolStatusSymbolId(toolStatus) + 128,
        karoGetToolStatusColorId(toolStatus)};
      karoSetWorkCellData(
        work,
        data,
        karoGetZonePrevPos(zone),
        karoGetZoneLastPos(zone),
        karoGetZoneFirstPos(zone),
        karoGetSymbolDataLarge(karoGetDocumentSymbolDataConst(doc, karoGetToolStatusSymbolId(toolStatus))));
      break;
    case KARO_TOOL_ERASER:
      if(shiftPressed) {
        karoRestrictZoneActionToAxis(zone, NA_TRUE);
      }
      karoEraseWorkIn(
        work,
        karoGetZoneCursorCover(zone));
      break;
    case KARO_TOOL_HAND:
      karoSetZoneCenterRelative(zone, karoGetZoneMouseDelta(zone));
      break;
    case KARO_TOOL_HEXAGON:
      karoDiscardLayerChanges(layer);
      karoSetWorkHexagon(
        work,
        karoGetZoneFirstPos(zone),
        karoGetZoneLastPos(zone),
        commandPressed,
        shiftPressed,
        karoGetToolStatusLineThickness(toolStatus),
        karoGetToolStatusColorId(toolStatus));
      break;
    case KARO_TOOL_LINE:
      karoDiscardLayerChanges(layer);
      if(shiftPressed) {
        karoRestrictZoneActionToAxis(zone, NA_TRUE);
      }
      karoSetWorkLine(
        work,
        karoGetZoneFirstPos(zone),
        karoGetZoneLastPos(zone),
        optionPressed ? karoGetToolStatusArrowHead(toolStatus) : KARO_ARROW_HEAD_NONE,
        commandPressed ? karoGetToolStatusArrowHead(toolStatus) : KARO_ARROW_HEAD_NONE,
        karoGetZoneFirstElement(zone),
        karoGetZoneHoverElementMutable(zone),
        karoGetToolStatusLineThickness(toolStatus),
        karoGetToolStatusColorId(toolStatus),
        NA_TRUE);
      break;
    case KARO_TOOL_PAINT:
      if(shiftPressed) {
        karoRestrictZoneActionToAxis(zone, NA_TRUE);
      }
      karoPaintWorkIn(
        work,
        karoGetZoneCursorCover(zone),
        karoGetToolStatusLineThickness(toolStatus),
        karoGetToolStatusColorId(toolStatus),
        optionPressed);
      break;

    case KARO_TOOL_RECTANGLE:
      karoDiscardLayerChanges(layer);
      if(shiftPressed) {
        karoRestrictZoneActionToAxis(zone, NA_FALSE);
      }

      dragRect = naMakeRectCombination(
        karoMakePosWithSubPos(karoGetZoneFirstPos(zone)),
        karoMakePosWithSubPos(karoGetZoneLastPos(zone)));

      karoSetWorkRectangle(
        work,
        dragRect,
        commandPressed,
        optionPressed,
        karoGetToolStatusLineThickness(toolStatus),
        karoGetToolStatusColorId(toolStatus));
      break;

    case KARO_TOOL_SELECTION:
      if(karoGetZoneFlag(zone, KARO_FLAG_ZONE_SELECTION_DRAGGING)) {
        if(shiftPressed) {
          karoRestrictZoneActionToAxis(zone, NA_TRUE);
        }
        NAPos delta = karoGetZoneActionDelta(zone);
        karoDragWorkFloatingSelectionAbsoluteByShift(work, delta);
      }else{
        if(shiftPressed) {
          karoRestrictZoneActionToAxis(zone, NA_FALSE);
        }

        dragRect = naMakeRectCombination(
          karoMakePosWithSubPos(karoGetZoneFirstPos(zone)),
          karoMakePosWithSubPos(karoGetZoneLastPos(zone)));
          
        if(optionPressed) {
          karoDeselectWorkInRect(work, dragRect, NA_TRUE);
        }else{
          karoSelectWorkInRect(work, dragRect, commandPressed);
        }
      }
      break;

    case KARO_TOOL_TEXT:
      naHideMouseUntilMovement(NA_TRUE);
      break;
                 
    default:
      break;
    }
  }
}



KARO_DEF void karoHandleZoneDeactivateToolAction(KaroZone* zone) {
  NABool commitChanges = NA_TRUE;
  KaroTool tool = karoGetZoneTool(zone);

  switch(tool) {
  case KARO_TOOL_ERASER:
    karoSetToolStatusEraserMousePressed(karoGetZoneToolStatus(zone), NA_FALSE);
    break;
  case KARO_TOOL_HAND:
    karoSetToolStatusHandMousePressed(karoGetZoneToolStatus(zone), NA_FALSE);
    commitChanges = NA_FALSE;
    break;
  default:
    break;
  }

  if(commitChanges) {
    karoCommitWorkChanges(karoGetZoneWorkMutable(zone));
  }
  karoSetZoneFlag(zone, KARO_FLAG_ZONE_MOUSE_DELTA_VALID, NA_FALSE);
  karoSetZoneFlag(zone, KARO_FLAG_ZONE_TOOL_IN_USE, NA_FALSE);
  karoSetZoneFlag(zone, KARO_FLAG_ZONE_SELECTION_DRAGGING, NA_FALSE);
}



KARO_DEF void karoStopZoneToolAction(KaroZone* zone) {
  karoSetZoneFlag(zone, KARO_FLAG_ZONE_TOOL_IN_USE, NA_FALSE);
  naHideMouseUntilMovement(NA_FALSE);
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
