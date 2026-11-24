
#include "KaroZone.h"

#include "NAApp/NAKeyboard.h"
#include "NAStruct/NAList.h"
#include "NAUtility/NANotifier.h"
#include "NAApp/NAPreferences.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroModalInfo.h"
#include "../../Application/KaroPreferences.h"
#include "../../Application/KaroTranslator.h"
#include "../../Data/Assets/KaroAsset.h"
#include "../../Data/KaroDocumentError.h"
#include "../../Presentation/KaroUIManager.h"
#include "../../Presentation/KaroWindowController.h"
#include "../../Presentation/ToolsControllers/KaroToolsController.h"
#include "../Elements/KaroCell.h"
#include "../Chunk/KaroCellData.h"
#include "../KaroDocument.h"
#include "../KaroLayer.h"
#include "../KaroCanvas.h"
#include "../KaroSubLayer.h"
#include "../KaroToolStatus.h"
#include "../KaroWork.h"
#include "KaroToolAction.h"
#include "KaroTextCursor.h"
#include "KaroZoneInternal.h"



#define KARO_MIN_ZOOM (1./16.)
#define KARO_MAX_ZOOM 8.

typedef enum{
  KARO_CENTER_FOCUS_MOUSE_CURSOR,
  KARO_CENTER_FOCUS_TEXT_CURSOR,
  KARO_CENTER_FOCUS_VIEW_CENTER,
} KaroCenterFocus;



static size_t karo_zoneTopic = 0;
size_t karoGetZoneTopic() {
  if(!karo_zoneTopic) {karo_zoneTopic = naRegisterTopic(ZONE_SIGNALS_COUNT);}
  return karo_zoneTopic;
}



KaroZone* karoAllocZone(KaroWork* work, KaroUIManager* uiManager) {
  KaroZone* zone = naAlloc(KaroZone);
  zone->work = work;

  zone->toolStatus = karoAllocToolStatus();
  zone->modalInfo = karoAllocModalInfo();
  karoSetModalInfoInteractionStatus(zone->modalInfo, KARO_INTERACTION_STATUS_CONDENSED);

  zone->center = naMakePos(0., 0.);
  zone->cursorMouse = naMakePos(0., 0.);
  zone->mouseDelta = naMakePos(0., 0.);
  zone->cursorText = naMakePos(0., 0.);
  
  KaroCellData celldata;
  karoInitCellData(&celldata); 
  zone->hoverElem = (KaroElement*)karoCreateCell(naMakePos(0, 0), celldata);
  zone->firstElem = naRetain(zone->hoverElem);

  zone->firstPos = naMakePos(0., 0.);
  zone->prevPos = naMakePos(0., 0.);
  zone->curPos = naMakePos(0., 0.);
  zone->lastPos = naMakePos(0., 0.);
  zone->cursorCover = naMakeRect(naMakePos(0, 0), naMakeSize(1, 1));
  
  zone->zoom = 1.;
  zone->flags = 0;
  
  // On Windows, the activate message is sent immediately, therefore there will
  // be no valid controller when it gets activated.
  zone->con = NA_NULL;

  zone->con = karoSpawnNewWindowController(
    uiManager,
    zone,
    karoGetDocumentBaseName(karoGetWorkDocumentConst(work)));

  karoAscendWindowControllerWindow(zone->con);

  return zone;
}



void karoDeallocZone(KaroZone* zone, KaroUIManager* uiManager) {
  karoKillUIManagerWindowController(uiManager, zone->con);

  zone->work = NA_NULL;
  karoDeallocModalInfo(zone->modalInfo);
  karoDeallocToolStatus(zone->toolStatus);
  naRelease(zone->hoverElem);
  naRelease(zone->firstElem);
  naFree(zone);
}



KARO_DEF const KaroWork* karoGetZoneWorkConst(const KaroZone* zone) {
  return zone->work;
}
KARO_DEF KaroWork* karoGetZoneWorkMutable(KaroZone* zone) {
  return zone->work;
}



KARO_DEF KaroToolStatus* karoGetZoneToolStatus(const KaroZone* zone) {
  return zone->toolStatus;
}
KARO_DEF void karoSetZoneToolStatus(KaroZone* zone, const KaroToolStatus* toolStatus) {
  karoFillToolStatus(zone->toolStatus, toolStatus);
}



KARO_DEF const KaroModalInfo* karoGetZoneModalInfo(const KaroZone* zone) {
  const KaroModalInfo* retModalInfo;
  if(!zone) {
    retModalInfo = karoGetApplicationModalInfo();
  }else{
    const KaroModalInfo* workModalInfo = karoGetWorkModalInfo(zone->work);
    retModalInfo = (karoGetModalInfoInteractionStatus(workModalInfo) == KARO_INTERACTION_STATUS_WORK_READY) ? zone->modalInfo : workModalInfo;
  }
  return retModalInfo;
}



KaroCenterFocus karoGetZonePPCenterFocus(const KaroZone* zone) {
  if(karoGetZoneTextCursorActive(zone)) {
    return KARO_CENTER_FOCUS_TEXT_CURSOR;
  }else if(karoHasZoneValidMouse(zone)) {
    return KARO_CENTER_FOCUS_MOUSE_CURSOR;
  }else{
    return KARO_CENTER_FOCUS_VIEW_CENTER;
  }
}



KARO_DEF NABool karoHasZoneValidMouse(const KaroZone* zone) {
  return naGetFlagu32(zone->flags, KARO_FLAG_ZONE_MOUSE_VALID);
}
KARO_DEF NABool karoIsZoneToolInUse(const KaroZone* zone) {
  return naGetFlagu32(zone->flags, KARO_FLAG_ZONE_TOOL_IN_USE);
}



double karoGetZoneZoom(const KaroZone* zone) {
  return zone->zoom;
}



void karoSetZoneZoom(KaroZone* zone, double zoom) {
  if(zoom > KARO_MAX_ZOOM) {zoom = KARO_MAX_ZOOM;}
  if(zoom < KARO_MIN_ZOOM) {zoom = KARO_MIN_ZOOM;}
  double zoomfactor = zone->zoom / zoom;
  if(zoomfactor != 1.) {
    switch(karoGetZonePPCenterFocus(zone)) {
    case KARO_CENTER_FOCUS_TEXT_CURSOR:
      zone->center = naMakePos(
        zone->center.x - (zone->center.x - zone->cursorText.x) * (1. - zoomfactor),
        zone->center.y - (zone->center.y - zone->cursorText.y) * (1. - zoomfactor));
      break;
    case KARO_CENTER_FOCUS_MOUSE_CURSOR:
      zone->center = naMakePos(
        zone->center.x - (zone->center.x - zone->cursorMouse.x) * (1. - zoomfactor),
        zone->center.y - (zone->center.y - zone->cursorMouse.y) * (1. - zoomfactor));
      break;
    case KARO_CENTER_FOCUS_VIEW_CENTER:
      break;
    }
    zone->zoom = zoom;
    
    naPublish(
      zone,
      karoGetZoneTopic(),
      transformationChanged,
      NA_NULL);
  }
}



void karoZoomZoneIn(KaroZone* zone) {
  if(zone->zoom < KARO_MIN_ZOOM) {karoSetZoneZoom(zone, KARO_MIN_ZOOM);}
  else if(zone->zoom < (1./16.)) {karoSetZoneZoom(zone, (1./16.));}
  else if(zone->zoom < (1./8.)) {karoSetZoneZoom(zone, (1./8.));}
  else if(zone->zoom < (1./4.)) {karoSetZoneZoom(zone, (1./4.));}
  else if(zone->zoom < (1./2.)) {karoSetZoneZoom(zone, (1./2.));}
  else if(zone->zoom < 1.) {karoSetZoneZoom(zone, 1.);}
  else if(zone->zoom < 2.) {karoSetZoneZoom(zone, 2.);}
  else if(zone->zoom < 4.) {karoSetZoneZoom(zone, 4.);}
  else if(zone->zoom < 8.) {karoSetZoneZoom(zone, 8.);}
}



void karoZoomZoneOut(KaroZone* zone) {
  if(zone->zoom > KARO_MAX_ZOOM) {karoSetZoneZoom(zone, KARO_MAX_ZOOM);}
  else if(zone->zoom > 8.) {karoSetZoneZoom(zone, 8.);}
  else if(zone->zoom > 4.) {karoSetZoneZoom(zone, 4.);}
  else if(zone->zoom > 2.) {karoSetZoneZoom(zone, 2.);}
  else if(zone->zoom > 1.) {karoSetZoneZoom(zone, 1.);}
  else if(zone->zoom > (1./2.)) {karoSetZoneZoom(zone, (1./2.));}
  else if(zone->zoom > (1./4.)) {karoSetZoneZoom(zone, (1./4.));}
  else if(zone->zoom > (1./8.)) {karoSetZoneZoom(zone, (1./8.));}
  else if(zone->zoom > (1./16.)) {karoSetZoneZoom(zone, (1./16.));}
}



NAPos karoGetZoneMouseDelta(const KaroZone* zone) {
  return zone->mouseDelta;
}

double karoGetZoneUIScale(const KaroZone* zone) {
  return karoGetWindowControllerResolutionScale(zone->con);
}


KARO_HDEF NABool karo_handleKeyboardNavigationKeyDownEvent(KaroZone* zone) {
  const NAKeyStroke* keyStroke = naGetCurrentKeyStroke();
  NAKeyCode keyCode = naGetKeyStrokeKeyCode(keyStroke);
  
  NABool optionPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_OPTION);
  NABool commandPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_COMMAND);
  NABool controlPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_CONTROL);
  NABool shiftPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_SHIFT);

  NABool handeled = NA_TRUE;
  if(commandPressed || controlPressed) {
    handeled = NA_FALSE;
  }else{
    int64 bigShift = 8;
    // Originally, the bigShift was based on the subdivision count but that
    // proved to be too big sometimes.
//    int64 bigShift = (int64)karoGetCanvasGridSubDivisionsCount(canvas) * 2;

    switch(keyCode) {
    case NA_KEYCODE_ARROW_UP:
      if(shiftPressed) {
        karoSetZoneCursorTextShift(zone, naMakePosi64(0, bigShift));
      }else if(optionPressed) {
        karoSetZoneCursorTextShift(zone, naMakePosi64(0, 1));
      }else{
        karoMoveZoneTextCursorTop(zone);
      }
      break;
      
    case NA_KEYCODE_ARROW_RIGHT:
      if(shiftPressed) {
        karoSetZoneCursorTextShift(zone, naMakePosi64(bigShift, 0));
      }else{
        karoSetZoneCursorTextShift(zone, naMakePosi64(1, 0));
      }
      break;
      
    case NA_KEYCODE_ARROW_DOWN:
      if(shiftPressed) {
        karoSetZoneCursorTextShift(zone, naMakePosi64(0, -bigShift));
      }else if(optionPressed) {
        karoSetZoneCursorTextShift(zone, naMakePosi64(0, -1));
      }else{
        karoMoveZoneTextCursorBottom(zone);
      }
      break;
      
    case NA_KEYCODE_ARROW_LEFT:
      if(shiftPressed) {
        karoSetZoneCursorTextShift(zone, naMakePosi64(-bigShift, 0));
      }else{
        karoSetZoneCursorTextShift(zone, naMakePosi64(-1, 0));
      }
      break;
      
    default:
      handeled = NA_FALSE;
    }
  }
  return handeled;
}



KARO_HDEF NABool karo_handleTextInputKeyDownEvent(KaroZone* zone) {
  const NAKeyStroke* keyStroke = naGetCurrentKeyStroke();
  NAKeyCode keyCode = naGetKeyStrokeKeyCode(keyStroke);

  NABool optionPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_OPTION);
  NABool commandPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_COMMAND);
  NABool controlPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_CONTROL);

  NAString* charsString;
  
  NABool handeled = NA_FALSE;
  if(commandPressed || controlPressed) {
    handeled = NA_FALSE;
  }else{
    KaroWork* work = karoGetZoneWorkMutable(zone);
    KaroToolStatus* toolStatus = karoGetZoneToolStatus(zone);
    
    switch(keyCode) {
    case NA_KEYCODE_ENTER:
    #if NA_OS != NA_OS_WINDOWS  // can not distinguish between those two.
    case NA_KEYCODE_NUMPAD_ENTER:
    #endif
      if(optionPressed) {
        karoSetZoneFirstPos(zone, karoGetZoneCursorText(zone));
        naPublish(
          karoGetZoneWorkMutable(zone),
          karoGetWorkTopic(),
          actionPositionsChanged,
          NA_NULL);
      }else{
        karoCommitWorkChanges(work);
        karoMoveZoneTextCursorNewLine(zone);
      }
      handeled = NA_TRUE;
      break;
      
    case NA_KEYCODE_BACKSPACE:
      karoCommitWorkChanges(work);
      karoSetZoneCursorTextShift(zone, naMakePosi64(-1, 0));
      karoEraseWorkIn(work, naMakeRect(naMakePos(karoGetZoneCursorText(zone).x - .5, karoGetZoneCursorText(zone).y - .5), naMakeSize(1., 1.)));
      break;

    case NA_KEYCODE_DELETE:
      karoCommitWorkChanges(work);
      karoEraseWorkIn(work, naMakeRect(naMakePos(karoGetZoneCursorText(zone).x - .5, karoGetZoneCursorText(zone).y - .5), naMakeSize(1., 1.)));
      break;

    case NA_KEYCODE_ESCAPE:
      karoFinishWorkToolActions(work);
      break;
      
    default:
      charsString = naNewStringWithKeyStroke(keyStroke);
      size_t len = naGetStringByteSize(charsString);
      for(size_t curIndex = 0; curIndex < len; ++curIndex) {
        NAUTF8Char curChar = naGetStringChar(charsString, curIndex);
        if(curChar >= 32 && curChar <= 126) {
          KaroCellData data = {(NAByte)curChar, karoGetToolStatusColorId(toolStatus)};
          karoSetWorkCellData(
            work,
            data,
            karoGetZoneCursorText(zone),
            karoGetZoneCursorText(zone),
            karoGetZoneCursorText(zone),
            NA_FALSE);
          karoMoveZoneTextCursorNextPos(zone);
          handeled = NA_TRUE;
        }
      }
      naDelete(charsString);
    }
  }
  return handeled;
}



KARO_HDEF NABool karo_handleToolsKeyDownEvent(KaroZone* zone) {
  const NAKeyStroke* keyStroke = naGetCurrentKeyStroke();
  NAKeyCode keyCode = naGetKeyStrokeKeyCode(keyStroke);
  KaroToolStatus* toolStatus = karoGetZoneToolStatus(zone);
  const KaroModalInfo* modalInfo = karoGetZoneModalInfo(zone);
  KaroTool tool = karoGetZoneTool(zone);

  // This method is called from document window if no action has been
  // performed yet.

  NABool handeled = NA_TRUE;
  KaroInteractionStatus interactionstatus = karoGetModalInfoInteractionStatus(modalInfo);
  NABool switchBit;

  switch(keyCode) {
  case NA_KEYCODE_TAB:
    if(interactionstatus == KARO_INTERACTION_STATUS_CONDENSED) {
      karoSetZoneInteractionStatus(zone, KARO_INTERACTION_STATUS_EXPANDED);
    }else{
      karoSetZoneInteractionStatus(zone, KARO_INTERACTION_STATUS_CONDENSED);
    }
    break;
  case NA_KEYCODE_ESCAPE:
    if(interactionstatus == KARO_INTERACTION_STATUS_EXPANDED) {
      karoSetZoneInteractionStatus(zone, KARO_INTERACTION_STATUS_CONDENSED);
    }else if(interactionstatus == KARO_INTERACTION_STATUS_CONDENSED) {
      karoSetZoneTool(zone, KARO_TOOL_SELECTION);
    }else{
      karoPressToolsDoneButton();
    }
    break;
  case NA_KEYCODE_M:
    if(interactionstatus == KARO_INTERACTION_STATUS_CONDENSED || interactionstatus == KARO_INTERACTION_STATUS_EXPANDED) {
      karoSetZoneTool(zone, KARO_TOOL_SELECTION);
    }
    break;
  case NA_KEYCODE_A:
    karoSetZoneTool(zone, KARO_TOOL_ARROW);
    break;
  case NA_KEYCODE_B:
    switchBit = karoToggleToolStatusRulerVisible(toolStatus);
    karoSetPrefsToolsRulerVisible(switchBit);
    break;
  case NA_KEYCODE_D:
    karoSetZoneTool(zone, KARO_TOOL_DRAW);
    break;
  case NA_KEYCODE_1:
  case NA_KEYCODE_NUMPAD_1:
    if(karoGetToolHasArrowHead(tool)) {
      karoSetToolStatusArrowHead(toolStatus, KARO_ARROW_HEAD_FILLED_STUMP);
    }else if(karoGetToolHasLineThickness(tool)) {
      karoSetToolStatusLineThickness(toolStatus, KARO_LINE_THICKNESS_DOTTED);
    }else{
      karoSetToolStatusQuickSymbolIndex(toolStatus, 0);
    }
    break;
  case NA_KEYCODE_2:
  case NA_KEYCODE_NUMPAD_2:
    if(karoGetToolHasArrowHead(tool)) {
      karoSetToolStatusArrowHead(toolStatus, KARO_ARROW_HEAD_FILLED_POINTY);
    }else if(karoGetToolHasLineThickness(tool)) {
      karoSetToolStatusLineThickness(toolStatus, KARO_LINE_THICKNESS_DASHED);
    }else{
      karoSetToolStatusQuickSymbolIndex(toolStatus, 1);
    }
    break;
  case NA_KEYCODE_3:
  case NA_KEYCODE_NUMPAD_3:
    if(karoGetToolHasArrowHead(tool)) {
      karoSetToolStatusArrowHead(toolStatus, KARO_ARROW_HEAD_FILLED_SPEAR);
    }else if(karoGetToolHasLineThickness(tool)) {
      karoSetToolStatusLineThickness(toolStatus, KARO_LINE_THICKNESS_1);
    }else{
      karoSetToolStatusQuickSymbolIndex(toolStatus, 2);
    }
    break;
  case NA_KEYCODE_4:
  case NA_KEYCODE_NUMPAD_4:
    if(karoGetToolHasArrowHead(tool)) {
      karoSetToolStatusArrowHead(toolStatus, KARO_ARROW_HEAD_LINE_POINTY);
    }else if(karoGetToolHasLineThickness(tool)) {
      karoSetToolStatusLineThickness(toolStatus, KARO_LINE_THICKNESS_3);
    }else{
      karoSetToolStatusQuickSymbolIndex(toolStatus, 3);
    }
    break;
  case NA_KEYCODE_5:
  case NA_KEYCODE_NUMPAD_5:
    if(karoGetToolHasArrowHead(tool)) {
      karoSetToolStatusArrowHead(toolStatus, KARO_ARROW_HEAD_LINE_STUMP);
    }else if(karoGetToolHasLineThickness(tool)) {
      karoSetToolStatusLineThickness(toolStatus, KARO_LINE_THICKNESS_5);
    }else{
      karoSetToolStatusQuickSymbolIndex(toolStatus, 4);
    }
    break;
  case NA_KEYCODE_6:
  case NA_KEYCODE_NUMPAD_6:
    karoSetToolStatusQuickColorIndex(toolStatus, 0);
    break;
  case NA_KEYCODE_7:
  case NA_KEYCODE_NUMPAD_7:
    karoSetToolStatusQuickColorIndex(toolStatus, 1);
    break;
  case NA_KEYCODE_8:
  case NA_KEYCODE_NUMPAD_8:
    karoSetToolStatusQuickColorIndex(toolStatus, 2);
    break;
  case NA_KEYCODE_9:
  case NA_KEYCODE_NUMPAD_9:
    karoSetToolStatusQuickColorIndex(toolStatus, 3);
    break;
  case NA_KEYCODE_0:
  case NA_KEYCODE_NUMPAD_0:
    karoSetToolStatusQuickColorIndex(toolStatus, 4);
    break;
  case NA_KEYCODE_S:
    karoSetZoneTool(zone, KARO_TOOL_PAINT);
    break;
  case NA_KEYCODE_F:
    karoSetZoneTool(zone, KARO_TOOL_LINE);
    break;
  case NA_KEYCODE_E:
    karoSetZoneTool(zone, KARO_TOOL_ERASER);
    break;
  case NA_KEYCODE_R:
    karoSetZoneTool(zone, KARO_TOOL_RECTANGLE);
    break;
  case NA_KEYCODE_Q:
    karoSetZoneTool(zone, KARO_TOOL_DIAMOND);
    break;
//  case NA_KEYCODE_V:
//    karoSetZoneTool(zone, KARO_TOOL_CURVE);
//    break;
  case NA_KEYCODE_W:
    karoSetZoneTool(zone, KARO_TOOL_HEXAGON);
    break;
  case NA_KEYCODE_T:
    karoSetZoneTool(zone, KARO_TOOL_TEXT);
    break;
    
  case NA_KEYCODE_SPACE:
    karoSetToolStatusHandKeyPressed(karoGetZoneToolStatus(zone), NA_TRUE);
    break;
  case NA_KEYCODE_H:
    switchBit = karoToggleToolStatusCrosshairVisible(toolStatus);
    karoSetPrefsToolsCrosshairVisible(switchBit);
    break;
  case NA_KEYCODE_G:
    switchBit = karoToggleToolStatusGridVisible(toolStatus);
    karoSetPrefsToolsGridVisible(switchBit);
    break;

  case NA_KEYCODE_LEFT_SHIFT:
  case NA_KEYCODE_RIGHT_SHIFT:
  case NA_KEYCODE_LEFT_CONTROL:
  case NA_KEYCODE_RIGHT_CONTROL:
  case NA_KEYCODE_LEFT_OPTION:
  case NA_KEYCODE_RIGHT_OPTION:
  case NA_KEYCODE_LEFT_COMMAND:
  case NA_KEYCODE_RIGHT_COMMAND:
    // No action required, but the action shall be reperformed
    karoHandleZonePerformToolAction(zone);
    break;

  default:
    handeled = NA_FALSE;
  }

  return handeled;
}



KARO_HDEF NABool karo_handleZoneKeyDownEvent(KaroZone* zone) {
  const NAKeyStroke* keyStroke = naGetCurrentKeyStroke();
  NAKeyCode keyCode = naGetKeyStrokeKeyCode(keyStroke);

  NABool commandPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_COMMAND);
  NABool controlPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_CONTROL);

  KaroWork* work = karoGetZoneWorkMutable(zone);
  
  NABool handeled = NA_TRUE;

  // careful, we need the command here.
  if(controlPressed) {
    handeled = NA_FALSE;
  }else{
    switch(keyCode) {
    case NA_KEYCODE_ESCAPE:
      if(karoIsZoneToolInUse(zone)) {
        karoCancelWorkToolActions(work);
      }else{
        handeled = NA_FALSE;
      }
      break;

    case NA_KEYCODE_ENTER:
    case NA_KEYCODE_NUMPAD_ENTER:
      karoFinishWorkToolActions(work);
      break;
      
    case NA_KEYCODE_BACKSPACE:
    case NA_KEYCODE_DELETE:
      karoDeleteWorkSelectedContents(work);
      break;

    case NA_KEYCODE_ARROW_UP:
    case NA_KEYCODE_ARROW_RIGHT:
    case NA_KEYCODE_ARROW_DOWN:
    case NA_KEYCODE_ARROW_LEFT:
      if(commandPressed) {
        karoMoveZoneSelectionBasedOnKey(zone, keyCode);
      }else{
        handeled = NA_FALSE;
      }
      break;

    default:
      handeled = NA_FALSE;
      break;
    }
  }
  return handeled;
}



NABool handleZoneKeyDown(KaroZone* zone) {
  KaroWork* work = karoGetZoneWorkMutable(zone);
  KaroTool tool = karoGetZoneTool(zone);
  
  NABool toolInUse = karoIsZoneToolInUse(zone);

  NABool handeled = NA_FALSE;
  
  // If we are in edit text mode, we may want to navigate.
  if(!handeled && ((tool == KARO_TOOL_TEXT) && toolInUse)) {
    handeled = karo_handleKeyboardNavigationKeyDownEvent(zone);
  }
  
  // If we are in text edit mode, we want to enter text.
  if(!handeled && ((tool == KARO_TOOL_TEXT) && toolInUse)) {
    handeled = karo_handleTextInputKeyDownEvent(zone);
  }

  // If not handeled, we expect tool changes.
  if(!handeled) {
    handeled = karo_handleToolsKeyDownEvent(zone);
  }

  // If still not handeled, we handle anything concerning the current zone.
  if(!handeled) {
    handeled = karo_handleZoneKeyDownEvent(zone);
  }

  karoSetWorkLastActionPos(work, karoGetZoneCursorText(zone));

  return handeled;
}



void handleZoneKeyUp(KaroZone* zone) {
  const NAKeyStroke* keyStroke = naGetCurrentKeyStroke();
  NAKeyCode keyCode = naGetKeyStrokeKeyCode(keyStroke);

  switch(keyCode) {
  case NA_KEYCODE_SPACE:
    karoSetToolStatusHandKeyPressed(karoGetZoneToolStatus(zone), NA_FALSE);
    break;

  case NA_KEYCODE_LEFT_SHIFT:
  case NA_KEYCODE_RIGHT_SHIFT:
  case NA_KEYCODE_LEFT_CONTROL:
  case NA_KEYCODE_RIGHT_CONTROL:
  case NA_KEYCODE_LEFT_OPTION:
  case NA_KEYCODE_RIGHT_OPTION:
  case NA_KEYCODE_LEFT_COMMAND:
  case NA_KEYCODE_RIGHT_COMMAND:
    // No action required, but the action shall be reperformed
    karoHandleZonePerformToolAction(zone);
    break;

  default:
    break;
  }
}



void karoCenterZone(KaroZone* zone) {
  NARecti64 workBounds = karoGetWorkBounds(zone->work);
  if(naIsRecti64Empty(workBounds)) {
    karoSetZoneCenter(zone, naMakePos(0., 0.));
  }else{
    karoSetZoneCenter(zone, naMakePos((workBounds.pos.x + naGetRecti64MaxX(workBounds)) * .5, (workBounds.pos.y + naGetRecti64MaxY(workBounds)) * .5));
  }
  karoSetZoneZoom(zone, 1.);
}


NAPos karoGetZoneCenter(const KaroZone* zone) {
  return zone->center;
}



NAPos karoGetZonePPCenter(const KaroZone* zone) {
  const KaroDocument* doc = karoGetWorkDocumentConst(zone->work);
  const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
  KaroRasterAspect aspect = karoGetCanvasRasterAspect(canvas);

  NASize hakaSize = karoGetRasterAspectHakaSize(aspect, karoGetCanvasGridSpacing(canvas));
  // Note that with the addition of (zoom * .5), we make sure that the center
  // is pixel perfect even for line size 1.
//  NAPos ppcenter = naMakePos(
//    (naFloor(zone->center.x * hakaSize.width  * zone->zoom) + zone->zoom * .5),
//    (naFloor(zone->center.y * hakaSize.height * zone->zoom) + zone->zoom * .5));
//  return ppcenter;
  return naMakePos(zone->center.x * hakaSize.width, zone->center.y * hakaSize.height);
}



void karoSetZoneCenter(KaroZone* zone, NAPos center) {
  if(!naEqualPos(zone->center, center)) {
    zone->center = center;
    naPublish(
      zone,
      karoGetZoneTopic(),
      transformationChanged,
      NA_NULL);
  }
}



void karoSetZoneCenterRelative(KaroZone* zone, NAPos shift) {
  if(!naEqualPos(shift, naMakePos(0., 0.))) {
    zone->center.x -= shift.x;
    zone->center.y -= shift.y;
  }
}



KARO_DEF KaroTool karoGetZoneTool(const KaroZone* zone) {
  if(karoIsToolStatusEraserInUse(zone->toolStatus)) {
    return KARO_TOOL_ERASER;
  }else if(karoIsToolStatusHandInUse(zone->toolStatus)) {
    return KARO_TOOL_HAND;
  }else{
    return karoGetToolStatusTool(zone->toolStatus);
  }
}
KARO_DEF void karoSetZoneTool(KaroZone* zone, KaroTool tool) {
  karoSetToolStatusTool(zone->toolStatus, tool);
  karoSetPrefsToolsCurrentTool(tool);
}



NABool karoGetZoneFlag(const KaroZone* zone, uint32 flag) {
  return naGetFlagu32(zone->flags, flag);
}



void karoSetZoneFlag(KaroZone* zone, uint32 flag, NABool set) {
  if(set != karoGetZoneFlag(zone, flag)) {
    naSetFlagu32(&zone->flags, flag, set);
  }
}



NABool karoToggleZoneFlag(KaroZone* zone, uint32 flag) {
  NABool set = karoGetZoneFlag(zone, flag);
  karoSetZoneFlag(zone, flag, !set);
  return karoGetZoneFlag(zone, flag);
}



NAPos karoGetZonePPCursorMouse(const KaroZone* zone) {
  return karoMakePosWithSubPos(zone->cursorMouse);
}



NARect karoGetZoneCursorCover(const KaroZone* zone) {
  return zone->cursorCover;
}



NAPos karoGetZoneFirstPos(const KaroZone* zone) {
  return zone->firstPos;
}



void karoSetZoneFirstPos(KaroZone* zone, NAPos pos) {
  zone->firstPos = pos;
}



NAPos karoGetZoneLastPos(const KaroZone* zone) {
  return zone->lastPos;
}



NAPos karoGetZonePrevPos(const KaroZone* zone) {
  return zone->prevPos;
}



NAPos karoGetZoneCurPos(const KaroZone* zone) {
  return zone->curPos;
}



const KaroElement* karoGetZoneHoverElementConst(const KaroZone* zone) {
  return zone->hoverElem;
}
KaroElement* karoGetZoneHoverElementMutable(KaroZone* zone) {
  return zone->hoverElem;
}



KaroElement* karoGetZoneFirstElement(KaroZone* zone) {
  return zone->firstElem;
}



KaroHighlightType karoGetZoneHighlightType(const KaroZone* zone) {
  NABool toolInUse = karoIsZoneToolInUse(zone);
  KaroHighlightType rettype = KARO_HIGHLIGHT_TYPE_NONE;
  if(karoIsToolStatusEraserInUse(zone->toolStatus)) {
    rettype = KARO_HIGHLIGHT_TYPE_COVER;
  }else if(karoIsToolStatusHandInUse(zone->toolStatus)) {
    rettype = KARO_HIGHLIGHT_TYPE_NONE;
  }else{
    switch(karoGetToolStatusTool(zone->toolStatus)) {
    case KARO_TOOL_ARROW:
      rettype = toolInUse ? KARO_HIGHLIGHT_TYPE_LAST : KARO_HIGHLIGHT_TYPE_HOVER; break;
//    case KARO_TOOL_CURVE:
//      rettype = toolInUse ? KARO_HIGHLIGHT_TYPE_FIRST : KARO_HIGHLIGHT_TYPE_HOVER; break;
    case KARO_TOOL_DIAMOND:
      rettype = toolInUse ? KARO_HIGHLIGHT_TYPE_FIRST : KARO_HIGHLIGHT_TYPE_HOVER; break;
    case KARO_TOOL_DRAW:
      rettype = toolInUse ? KARO_HIGHLIGHT_TYPE_LAST : KARO_HIGHLIGHT_TYPE_HOVER; break;
    case KARO_TOOL_ERASER:
      rettype = KARO_HIGHLIGHT_TYPE_COVER; break;
    case KARO_TOOL_HAND:
      rettype = KARO_HIGHLIGHT_TYPE_NONE; break;
    case KARO_TOOL_HEXAGON:
      rettype = toolInUse ? KARO_HIGHLIGHT_TYPE_FIRST : KARO_HIGHLIGHT_TYPE_HOVER; break;
    case KARO_TOOL_LINE:
      rettype = toolInUse ? KARO_HIGHLIGHT_TYPE_BOTH : KARO_HIGHLIGHT_TYPE_HOVER; break;
    case KARO_TOOL_PAINT:
      rettype = KARO_HIGHLIGHT_TYPE_COVER; break;
    case KARO_TOOL_RECTANGLE:
      rettype = toolInUse ? KARO_HIGHLIGHT_TYPE_BOTH : KARO_HIGHLIGHT_TYPE_HOVER; break;
    case KARO_TOOL_SELECTION:
      if(toolInUse) {
        rettype = (karoGetZoneFlag(zone, KARO_FLAG_ZONE_SELECTION_DRAGGING)) ? KARO_HIGHLIGHT_TYPE_NONE : KARO_HIGHLIGHT_TYPE_BORDER;
      }else{
        rettype = KARO_HIGHLIGHT_TYPE_HOVER;
      }
      break;
    case KARO_TOOL_TEXT:
      rettype = toolInUse ? KARO_HIGHLIGHT_TYPE_TEXT : KARO_HIGHLIGHT_TYPE_HOVER; break;
    default:
      rettype = KARO_HIGHLIGHT_TYPE_HOVER; break;
    }
  }
  return rettype;
}



void karoMoveZoneSelectionBasedOnKey(
  KaroZone* zone,
  NAKeyCode keyCode)
{
  const NAKeyStroke* keyStroke = naGetCurrentKeyStroke();
  NABool commandPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_COMMAND);
  NABool optionPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_OPTION);
  NABool shiftPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_SHIFT);

  if(karoHasWorkSelection(zone->work)) {
    
    if(!karoIsWorkSelectionFloating(zone->work)) {
      // Move the contents to the temp structure if it is not already there.
      karoMakeWorkSelectionFloating(zone->work, (commandPressed && optionPressed));
    }
    karoSetZoneFlag(zone, KARO_FLAG_ZONE_SELECTION_DRAGGING, NA_TRUE);

    NAPosi32 shift = naMakePosi32Zero();

    switch(keyCode) {
    case NA_KEYCODE_ARROW_UP:     shift.y =  1; break;
    case NA_KEYCODE_ARROW_RIGHT:  shift.x =  1; break;
    case NA_KEYCODE_ARROW_DOWN:   shift.y = -1; break;
    case NA_KEYCODE_ARROW_LEFT:   shift.x = -1; break;
    }

    if(shiftPressed) {
      int32 bigShift = 8;
    // Originally, the bigShift was based on the subdivision count but that
    // proved to be too big sometimes.
//      int32 bigShift = (int32)karoGetCanvasGridSubDivisionsCount(canvas) * 2;
      shift.x *= bigShift;
      shift.y *= bigShift;
    }

    karoDragWorkFloatingSelectionRelativeByShift(zone->work, shift);
  }
}



void karoComputeZoneCursorCover(KaroZone* zone) {
//  double uiScale = karoGetZoneUIScale(zone);
  double uiScale = 1.;
  
  NAPos pos1 = naMakePos(zone->lastPos.x - (uiScale / zone->zoom), zone->lastPos.y - (uiScale / zone->zoom));
  NAPos pos2 = naMakePos(zone->lastPos.x + (uiScale / zone->zoom), zone->lastPos.y + (uiScale / zone->zoom));

  zone->cursorCover = naMakeRectCombination(pos1, pos2);
}



void karoCaptureZoneMouseInput(KaroZone* zone, NABool insideWindow, NARect viewBounds, NAPos viewMouse, NAPos mouseDelta) {
  const KaroLayer* layer = karoGetWorkLayerConst(zone->work);
  const KaroDocument* doc = karoGetWorkDocumentConst(zone->work);
  const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
  KaroRasterAspect aspect = karoGetCanvasRasterAspect(canvas);

  double uiScale = karoGetZoneUIScale(zone);
  double zoom = zone->zoom * uiScale;

  if(!insideWindow) {
    karoSetZoneFlag(zone, KARO_FLAG_ZONE_MOUSE_VALID, karoGetZoneFlag(zone, KARO_FLAG_ZONE_TOOL_IN_USE));
  } else /* if(naContainsRectPoint(viewBounds, viewMouse)) */ {
    karoSetZoneFlag(zone, KARO_FLAG_ZONE_MOUSE_VALID, NA_TRUE);
//  }else{
//    // The mouse is in the area around the border where the window can be
//    // resized. This extends the content area slightly.
//    karoSetZoneFlag(zone, KARO_FLAG_ZONE_MOUSE_VALID, karoGetZoneFlag(zone, KARO_FLAG_ZONE_TOOL_IN_USE));
//    printf("inside but outside\n");
  }

  NASize hakaSize = karoGetRasterAspectHakaSize(aspect, karoGetCanvasGridSpacing(canvas));

  zone->mouseDelta = mouseDelta;
  // Convert delta coordinates to karo coordinates
  zone->mouseDelta.x = (zone->mouseDelta.x / hakaSize.width * uiScale) / zoom;
  zone->mouseDelta.y = (zone->mouseDelta.y / hakaSize.height * uiScale) / zoom;
  
  
  
  // Convert event coordinates to karo coordinates.
  zone->cursorMouse = naMakePos(
    zone->center.x - (viewBounds.size.width  * .5 - viewMouse.x) / zoom / hakaSize.width * uiScale,
    zone->center.y - (viewBounds.size.height * .5 - viewMouse.y) / zoom / hakaSize.height * uiScale
  );

  // Lock onto the nearest object or symbol.
  double radius = (zoom > 2.) ? (1. / 2.) : (1. / zoom);
  naRelease(zone->hoverElem);
  zone->hoverElem = karoGetLayerNearestElement(layer, zone->cursorMouse, radius);

  karoUpdateZoneStatusStrings(zone);
}



void karoHoverZoneAction(KaroZone* zone) {
//  KaroTool tool = karoGetZoneTool(zone);

  zone->curPos = zone->cursorMouse;
  
  zone->lastPos = zone->curPos;

//  const NAKeyStroke* keyStroke = naGetCurrentKeyStroke();
//  NABool shiftPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_SHIFT);

//  if(shiftPressed) {
//    switch(tool) {
//    case KARO_TOOL_DRAW:
//    case KARO_TOOL_ERASER:
//    case KARO_TOOL_LINE:
//    case KARO_TOOL_PAINT:
//    case KARO_TOOL_RECTANGLE:
//    case KARO_TOOL_SELECTION:
//      zone->lastPos.x += .5;
//      zone->lastPos.y += .5;
//    default:
//      break;
//    }
//  }

  karoComputeZoneCursorCover(zone);

  naPublish(
    karoGetZoneWorkMutable(zone),
    karoGetWorkTopic(),
    actionPositionsChanged,
    NA_NULL);
}



void karoStartZoneAction(KaroZone* zone) {
  karoHoverZoneAction(zone);
  
  // If the mouse triggered the action, we set the cursor to that pos.
  zone->cursorText = naMakePos(naRound(zone->curPos.x), naRound(zone->curPos.y));
  
  zone->firstPos = zone->curPos;
  zone->prevPos = zone->curPos;
  naRelease(zone->firstElem);
  zone->firstElem = naRetain(zone->hoverElem);
}



void karoPerformZoneHoverAction(KaroZone* zone) {
  zone->prevPos = zone->lastPos;
  karoHoverZoneAction(zone);
}

void karoPerformZoneCut(KaroZone* zone) {
  karoPerformZoneCopy(zone);
  karoDeleteWorkSelectedContents(zone->work);
}

void karoPerformZoneCopy(KaroZone* zone) {
  naBeginClipboard();
    KaroLayer* selection = karoGetWorkSelectionMutable(zone->work);
    KaroSubLayer* content = karoGetLayerContent(selection);

    karoTick();

    NABuffer* serialization = naCreateBuffer(NA_FALSE);
    NABufferIterator bufIter = naMakeBufferModifier(serialization);
    karoSerializeSubLayer(content, &bufIter);
    naClearBufferIterator(&bufIter);
    naFixBufferRange(serialization);

    naPutBufferToClipboard(serialization);
    naRelease(serialization);
  naEndClipboard();
}

void karoPerformZonePaste(KaroZone* zone) {
  KaroSubLayer* subLayer = karoCreateSubLayer(NA_FALSE);

  NABuffer* serialization = naCreateBufferFromClipboard();
  if(serialization) {
    NAList errorList;
    naInitList(&errorList);

    NABufferIterator iter = naMakeBufferAccessor(serialization);
    naLocateBufferAbsolute(&iter, 0);
    karoDeserializeSubLayer(subLayer, &iter, KARO_CHUNKSIZE, NA_TRUE, KARO_DOCUMENT_FORMAT_VERSION, &errorList);
    naClearBufferIterator(&iter);
    
    naClearList(&errorList, (NAMutator)naDeallocDocumentError);
    naRelease(serialization);

  }else{
    NAString* pasteString = naNewStringFromClipboard();
    if(pasteString) {
      const NAUTF8Char* strData = naGetStringUTF8Pointer(pasteString);
      const KaroDocument* doc = karoGetWorkDocumentConst(zone->work);
      const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
      KaroRasterAspect aspect = karoGetCanvasRasterAspect(canvas);
      size_t tabWhitespaces = karoGetPrefsTabToSpacesCount();
      int64 lineHeight = karoGetRasterAspectLineHeight(aspect);

      size_t len = naGetStringByteSize(pasteString);
      NAPosi64 charPos = naMakePosi64Zero();
      KaroCellData data;
      data.colorId = KARO_COLOR_BLACK;
      for(size_t i = 0; i < len; ++i) {
        if((*strData >= 32) && (*strData < 127)) {
          data.symbolId = (KaroSymbolId)(*strData);
          karoRefSubLayerCellData(subLayer, data, charPos, NA_TRUE);
          charPos.x++;
        }else if(*strData == '\t') {
          charPos.x += (int64)tabWhitespaces;
        }else if((*strData == '\r') && (*(strData + 1) == '\n')) {
          charPos.y -= lineHeight;
          charPos.x = 0;
          strData++;
        }else if((*strData == '\n') || (*strData == '\r')) {
          charPos.y -= lineHeight;
          charPos.x = 0;
        }
        strData++;
      }
    }
  }
  
  NATree* chunks = karoGetSubLayerChunksMutable(subLayer);
  naUpdateTree(chunks);

  karoInceptWorkSubLayer(zone->work, subLayer);

}



NAPos karoGetZoneActionDelta(const KaroZone* zone) {
  return naMakePos(zone->lastPos.x - zone->firstPos.x, zone->lastPos.y - zone->firstPos.y);
}



void karoRestrictZoneActionToAxis(KaroZone* zone, NABool considerPrimary) {

  zone->firstPos = karoMakePosWithSubPos(zone->firstPos);

  double diffx = zone->lastPos.x - zone->firstPos.x;
  double diffy = zone->lastPos.y - zone->firstPos.y;
  if(considerPrimary && naAbs(diffx) >= 2. * naAbs(diffy)) {
    zone->lastPos.y = zone->firstPos.y;
  }else if(naAbs(diffx) >= naAbs(diffy)) {
    if((diffy > 0.) ^ (diffx > 0.)) {
      zone->lastPos.y = zone->firstPos.y - diffx;
    }else{
      zone->lastPos.y = zone->firstPos.y + diffx;
    }
  }else if(!considerPrimary || (2. * naAbs(diffx) >= naAbs(diffy))) {
    if((diffx > 0.) ^ (diffy > 0.)) {
      zone->lastPos.x = zone->firstPos.x - diffy;
    }else{
      zone->lastPos.x = zone->firstPos.x + diffy;
    }
  }else{
    zone->lastPos.x = zone->firstPos.x;
  }
  // The prev makes no more sense when restricting. We simply use the first.
  zone->prevPos = zone->firstPos;
  karoComputeZoneCursorCover(zone);
}



void karoSetZoneInteractionStatus(KaroZone* zone, KaroInteractionStatus status) {
  karoSetModalInfoInteractionStatus(zone->modalInfo, status);
}



void karoUpdateZoneStatusStrings(KaroZone* zone) {
  const KaroWork* work = karoGetZoneWorkConst(zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(work);
  const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
  KaroGridType gridType = karoGetCanvasGridType(canvas);
  KaroTool tool = karoGetToolStatusTool(zone->toolStatus);
  const NAUTF8Char* text1 = NA_NULL;
  const NAUTF8Char* text2 = NA_NULL;

  if((tool == KARO_TOOL_TEXT) && karoIsZoneToolInUse(zone)) {
    // Text cursor input
    
    NAPos cursorText = karoGetZoneCursorText(zone);
    if(gridType == KARO_GRID_TYPE_CHECKERS) {
      NAPos karoCursorText = naMakePos(naFloor(cursorText.x + .5), naFloor(cursorText.y + .5));
      text1 = naAllocSprintf(NA_TRUE, "%.f / %.f", karoCursorText.x, karoCursorText.y);
    }else{
      NAPos karoCursorText = naMakePos(cursorText.x / 2., cursorText.y / 2.);
      text1 = naAllocSprintf(NA_TRUE, "%.01f / %.01f", karoCursorText.x, karoCursorText.y);
    }
    text2 = karoTranslate(KaroButtonTextInputToolTip);
    
  }else{
    // mouse input
  
    NAPos firstPos = karoMakePosWithSubPos(karoGetZoneFirstPos(zone));
    NAPos lastPos = karoMakePosWithSubPos(karoGetZoneLastPos(zone));
    NAPos ppCursorMouse = karoGetZonePPCursorMouse(zone);
    NAPos ppCursorMouseTextual;
    NAPos karoDelta;

    if(gridType == KARO_GRID_TYPE_CHECKERS) {
      ppCursorMouseTextual = naMakePos(naFloor(ppCursorMouse.x + .5), naFloor(ppCursorMouse.y + .5));
      karoDelta = naMakePos((lastPos.x + 1 - firstPos.x), (lastPos.y + 1 - firstPos.y));
    }else{
      ppCursorMouseTextual = naMakePos(ppCursorMouse.x / 2., ppCursorMouse.y / 2.);
      karoDelta = naMakePos((lastPos.x - firstPos.x) / 2., (lastPos.y - firstPos.y) / 2.);
    }

    if(karoHasZoneValidMouse(zone)) {
      if(gridType == KARO_GRID_TYPE_CHECKERS) {
        text1 = naAllocSprintf(NA_TRUE, "%.f / %.f", (ppCursorMouseTextual.x), (ppCursorMouseTextual.y));
      }else{
        text1 = naAllocSprintf(NA_TRUE, "%.01f / %.01f", (ppCursorMouseTextual.x), (ppCursorMouseTextual.y));
      }
    }

    if(karoGetZoneFlag(zone, KARO_FLAG_ZONE_MOUSE_DELTA_VALID)) {
      const NAUTF8Char* deltaString = karoTranslate(KaroDeltaSymbol);
      if(gridType == KARO_GRID_TYPE_CHECKERS) {
        text2 = naAllocSprintf(NA_TRUE, "%s %.f / %.f", deltaString, karoDelta.x, karoDelta.y);
      }else{
        text2 = naAllocSprintf(NA_TRUE, "%s %.01f / %.01f", deltaString, karoDelta.x, karoDelta.y);
      }
    }
  }
  
  karoSetStatusStrings(text1, text2);
}



NARect karoGetZoneViewRect(const KaroZone* zone) {
  return karoGetWindowControllerRect(zone->con);
}
void karoSetZoneViewRect(const KaroZone* zone, NARect rect) {
  karoSetWindowControllerRect(zone->con, rect);
}

void karoAscendZoneWindow(const KaroZone* zone) {
  if(zone->con) {
    karoAscendWindowControllerWindow(zone->con);
  }
}



void karoMarkZoneChanged(KaroZone* zone, NABool changed) {
  karoMarkWindowControllerChanged(zone->con, changed);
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
