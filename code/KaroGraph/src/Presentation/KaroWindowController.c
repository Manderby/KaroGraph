
#include "KaroWindowController.h"

#include "NAApp/NAApp.h"
#include "NAMath/NAVectorAlgebra.h"
#include "NAUtility/NAMemory.h"
#include "NAUtility/NANotifier.h"

#include "../Application/KaroApplication.h"
#include "../Application/KaroPreferences.h"
#include "../Application/KaroModalInfo.h"
#include "../Application/KaroTranslator.h"
#include "../Business/Zone/KaroToolAction.h"
#include "../Business/Zone/KaroZone.h"
#include "../Business/KaroCanvas.h"
#include "../Business/KaroDocument.h"
#include "../Business/KaroToolStatus.h"
#include "../Business/KaroWork.h"
#include "OutputContexts/KaroOutputContext.h"
#include "KaroDrawing.h"
#include "KaroUIManager.h"



#define KARO_SCROLL_BASE_SPEED 0.10


struct KaroWindowController {
  KaroZone* zone;
  
  NAWindow* window;
  
  NABool inside;

  NAOpenGLSpace* openGLSpace;
  NAMetalSpace* metalSpace;

  KaroOutputContext* drawContext;
};



KARO_HDEF void karo_UpdateWindowControllerUrlWithMessage(NAMessage message) {
  KaroWindowController* con = (KaroWindowController*)message.reciever;
  const KaroWork* work = karoGetZoneWorkConst(con->zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(work); 
  naSetWindowTitle(con->window, karoGetDocumentBaseName(doc));
  naSetWindowDocumentUrl(con->window, karoGetDocumentUrl(doc));
}



KARO_HDEF void karo_UpdateWindowControllerWithMessage(NAMessage message) {
  KaroWindowController* con = (KaroWindowController*)message.reciever;
  karoUpdateWindowController(con);
}



KARO_HDEF void karo_PerformWindowControllerActionWithMessage(NAMessage message) {
  KaroWindowController* con = (KaroWindowController*)message.reciever;

  const KaroModalInfo* modalInfo = karoGetZoneModalInfo(con->zone);

  if(karoGetModalInfoAllowChanges(modalInfo)) {
    if(karoIsZoneToolInUse(con->zone)) {
      KaroTool tool = karoGetZoneTool(con->zone);
      if(tool == KARO_TOOL_TEXT) {
        // do nothing.
      }else{
        karoHandleZonePerformToolAction(con->zone);
      }
    }
  }

  karoUpdateWindowController(con);
}



KARO_HDEF void karo_DrawZoneWindowContent(NAReaction reaction) {
  KaroWindowController* con = (KaroWindowController*)reaction.controller;
  
  if(con->drawContext) {
    NASpace* contentSpace = naGetWindowContentSpace(con->window);
    NARect contentRect = naGetUIElementRect(contentSpace);
    KaroWork* work = karoGetZoneWorkMutable(con->zone);
    const KaroDocument* doc = karoGetWorkDocumentConst(work);

    double uiScale = naGetUIElementUIScale(con->window);
    contentRect.size.width *= uiScale;
    contentRect.size.height *= uiScale;

    karoSetOutputContextEnvironmentSettings(
      con->drawContext,
      karoGetDocumentCanvas(doc),
      karoGetDocumentExporter(doc));

    karoDrawZone(
      con->zone,
      contentRect.size,
      con->drawContext);

    if(con->openGLSpace) {
      naSwapOpenGLSpaceBuffer(con->openGLSpace);
    }
  }
}



KARO_HDEF void karo_PressContentKey(NAReaction reaction) {
  KaroWindowController* con = (KaroWindowController*)reaction.controller;
  handleZoneKeyDown(con->zone);
}



KARO_HDEF void karo_ReleaseContentKey(NAReaction reaction) {
  KaroWindowController* con = (KaroWindowController*)reaction.controller;
  handleZoneKeyUp(con->zone);
}



KARO_HDEF void karo_captureWindowMousePos(KaroWindowController* con) {
  NASpace* contentSpace = naGetWindowContentSpace(con->window);
  NARect windowRect = naGetUIElementRect(con->window);
  NARect contentRect = naGetUIElementRect(contentSpace);
  const NAMouseStatus* mouseStatus = naGetCurrentMouseStatus();

  NAPos posInWindow = naGetMousePos(mouseStatus);
  posInWindow.x -= windowRect.pos.x;
  posInWindow.y -= windowRect.pos.y;
   
  karoCaptureZoneMouseInput(
    con->zone,
    con->inside,
    contentRect,
    posInWindow,
    naGetMouseDelta(mouseStatus));
}



static KARO_HDEF void karo_EnterWindow(NAReaction reaction) {
  KaroWindowController* con = (KaroWindowController*)reaction.controller;

  con->inside = NA_TRUE;

  karo_captureWindowMousePos(con);
}



static KARO_HDEF void karo_ExitWindow(NAReaction reaction) {
  KaroWindowController* con = (KaroWindowController*)reaction.controller;

  con->inside = NA_FALSE;

  karo_captureWindowMousePos(con);
}



KARO_HDEF void karo_MoveContentMouse(NAReaction reaction) {
  KaroWindowController* con = (KaroWindowController*)reaction.controller;

  karo_captureWindowMousePos(con);

  const KaroModalInfo* modalInfo = karoGetZoneModalInfo(con->zone);
  if(karoGetModalInfoAllowChanges(modalInfo)) {
    KaroWork* work = karoGetZoneWorkMutable(con->zone);
    const NAMouseStatus* mouseStatus = naGetCurrentMouseStatus();

    if(naGetMouseButtonPressed(mouseStatus, NA_MOUSE_BUTTON_LEFT)
    || naGetMouseButtonPressed(mouseStatus, NA_MOUSE_BUTTON_MIDDLE)
    || naGetMouseButtonPressed(mouseStatus, NA_MOUSE_BUTTON_RIGHT)) {
      // dragged
      if(karoHasZoneValidMouse(con->zone)) {
        // only draggings within the view are handeled by this method
        karoHandleZonePerformToolAction(con->zone);
        karoSetWorkLastActionPos(work, karoGetZonePPCursorMouse(con->zone));
      }
    }else{
      // moved
      karoHoverZoneAction(con->zone);
      karoSetWorkLastActionPos(work, karoGetZonePPCursorMouse(con->zone));
    }
  }
}



KARO_HDEF void karo_PressContentMouse(NAReaction reaction) {
  KaroWindowController* con = (KaroWindowController*)reaction.controller;
  const NAMouseStatus* mouseStatus = naGetCurrentMouseStatus();

  karo_captureWindowMousePos(con);

  const KaroModalInfo* modalInfo = karoGetZoneModalInfo(con->zone);
  if(karoGetModalInfoAllowChanges(modalInfo)
    && karoHasZoneValidMouse(con->zone))
  {
    if(karoGetPrefsAutoCloseTools()) {
      karoSetZoneInteractionStatus(con->zone, KARO_INTERACTION_STATUS_CONDENSED);
    }

    KaroWork* work = karoGetZoneWorkMutable(con->zone);

    if(naGetMouseButtonPressed(mouseStatus, NA_MOUSE_BUTTON_LEFT)) {
      // do nothing
    }else if(naGetMouseButtonPressed(mouseStatus, NA_MOUSE_BUTTON_MIDDLE)) {
      karoSetToolStatusHandMousePressed(karoGetZoneToolStatus(con->zone), NA_TRUE);
    }else if(naGetMouseButtonPressed(mouseStatus, NA_MOUSE_BUTTON_RIGHT)) {
      karoSetToolStatusEraserMousePressed(karoGetZoneToolStatus(con->zone), NA_TRUE);
    }

    karoHandleZoneActivateToolAction(con->zone);
    karoSetWorkLastActionPos(work, karoGetZonePPCursorMouse(con->zone));

    karoUpdateWindowController(con);
  }
}



KARO_HDEF void karo_ReleaseContentMouse(NAReaction reaction) {
  KaroWindowController* con = (KaroWindowController*)reaction.controller;

  karo_captureWindowMousePos(con);

  const KaroModalInfo* modalInfo = karoGetZoneModalInfo(con->zone);
  if(karoGetModalInfoAllowChanges(modalInfo)) {
    KaroTool tool = karoGetZoneTool(con->zone);
    KaroWork* work = karoGetZoneWorkMutable(con->zone);

    if(tool != KARO_TOOL_TEXT) {
      karoHandleZoneDeactivateToolAction(con->zone);
    }
    
    karoSetToolStatusEraserMousePressed(karoGetZoneToolStatus(con->zone), NA_FALSE);
    karoSetToolStatusHandMousePressed(karoGetZoneToolStatus(con->zone), NA_FALSE);

    karoSetWorkLastActionPos(work, karoGetZonePPCursorMouse(con->zone));

    karoUpdateWindowController(con);
  }

  karo_captureWindowMousePos(con);
}



KARO_HDEF void karo_TransformContent(NAReaction reaction) {
  KaroWindowController* con = (KaroWindowController*)reaction.controller;

  karo_captureWindowMousePos(con);

  const KaroModalInfo* modalInfo = karoGetZoneModalInfo(con->zone);

  if(karoGetModalInfoAllowChanges(modalInfo)) {
    const double* transformation;
    if(con->openGLSpace) {
      transformation = naGetOpenGLSpaceTransformation(con->openGLSpace);
    #if NA_OS == NA_OS_MAC_OS_X
      }else if(con->metalSpace) {
        transformation = naGetMetalSpaceTransformation(con->metalSpace);
    #endif
    }else{
      return;
    }

    KaroWork* work = karoGetZoneWorkMutable(con->zone);
    const KaroDocument* doc = karoGetWorkDocumentConst(work);
    const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
    KaroRasterAspect aspect = karoGetCanvasRasterAspect(canvas);

    double scrollSpeed = karoGetPrefsScrollSpeed();
    NABool flipScrollNavigation = karoGetPrefsFlipScrollNavigation();
    NABool flipScrollZoom = karoGetPrefsFlipScrollZoom();
    double uiScale = naGetUIElementUIScale(con->window);

    NASize hakaSize = karoGetRasterAspectHakaSize(aspect, karoGetCanvasGridSpacing(canvas));

    NAPos translation = naGetMat33dTranslation(transformation);
    double magnification = naGetMat33dMagnification(transformation);
    double zoom = karoGetZoneZoom(con->zone);
    
    const NAKeyStroke* keyStroke = naGetCurrentKeyStroke();
    NABool optionPressed = naGetKeyStrokeModifierPressed(keyStroke, NA_KEY_MODIFIER_OPTION);
    
    if(optionPressed) {
      // 1.6 because it is more than pi half and we do not want zoomFactor ever to be zero.
      double zoomFactor = 1. + atan(translation.y * scrollSpeed * KARO_SCROLL_BASE_SPEED) / 1.6;
      if(flipScrollZoom) {
        magnification /= zoomFactor; 
      }else{
        magnification *= zoomFactor;
      }
    }else{
      double xScroll = uiScale * translation.x * scrollSpeed * KARO_SCROLL_BASE_SPEED / zoom * hakaSize.width;
      double yScroll = uiScale * -translation.y * scrollSpeed * KARO_SCROLL_BASE_SPEED / zoom * KARO_HAKA_SPACING_BASE;
      if(flipScrollNavigation) {
        yScroll = -yScroll;
        xScroll = -xScroll;
      }
      karoSetZoneCenterRelative(con->zone, naMakePos(xScroll, yScroll));
    }

    if(magnification != 1.) {
      karoSetZoneZoom(con->zone, zoom * magnification);
    }

    karoSetWorkLastActionPos(work, karoGetZonePPCursorMouse(con->zone));

    karoUpdateWindowController(con);
  }
}



KARO_HDEF void karo_ActivateWindow(NAReaction reaction) {
  KaroWindowController* con = (KaroWindowController*)reaction.controller;

  KaroUIManager* uiManager = karoGetApplicationUIManager();
  karoClearToolStatusEraser(karoGetZoneToolStatus(con->zone));
  karoClearToolStatusHand(karoGetZoneToolStatus(con->zone));
  
  karoSetUIManagerCurZone(uiManager, con->zone);

  karoSetApplicationProgressReady();
}



KARO_HDEF void releaseGraphicalView(KaroWindowController* con) {
  NASpace* contentSpace = naGetWindowContentSpace(con->window);

  if(con->openGLSpace) {
    naRemoveSpaceChild(contentSpace, con->openGLSpace);

    if(con->drawContext) {
      karoDeallocOutputContext(con->drawContext);
      con->drawContext = NA_NULL;
    }

    naDelete(con->openGLSpace);
    con->openGLSpace = NA_NULL;
  }
  
  #if NA_OS == NA_OS_MAC_OS_X
    if(con->metalSpace) {
      naRemoveSpaceChild(contentSpace, con->metalSpace);

      karoDeallocOutputContext(con->drawContext);
      con->drawContext = NA_NULL;

      naDelete(con->metalSpace);
      con->metalSpace = NA_NULL;
    }
  #endif
}



KARO_HDEF void rebuildGraphicalView(KaroWindowController* con) {
  KaroGraphicsEngine graphicsEngine = karoGetPrefsGraphicsEngine();
  NASpace* contentSpace = naGetWindowContentSpace(con->window);
  NARect contentRect = naGetUIElementRect(contentSpace);

  releaseGraphicalView(con);
  
  switch(graphicsEngine) {
  default:
  case KARO_GRAPHICS_ENGINE_OPENGL:
    con->openGLSpace = naNewOpenGLSpace(
      NA_NULL,
      NA_NULL);
      
    naAddUIReaction(
      con->openGLSpace,
      NA_UI_COMMAND_REDRAW,
      karo_DrawZoneWindowContent,
      con);

    naAddSpaceChild(
      contentSpace,
      con->openGLSpace,
      naMakePos(0, 0),
      contentRect.size);

    con->drawContext = karoAllocOutputContext(
      KARO_DRAW_TARGET_OPENGL,
      naGetOpenGLSpaceSystemContext(con->openGLSpace),
      NA_FALSE);

    break;
    
  #if NA_OS == NA_OS_MAC_OS_X
    case KARO_GRAPHICS_ENGINE_METAL:
      con->metalSpace = naNewMetalSpace();

      if(!naIsMetalTechnologyAvailable(con->metalSpace)) {
        karoSetPrefsGraphicsEngine(KARO_GRAPHICS_ENGINE_OPENGL);
        naPresentAlertBox(NA_ALERT_BOX_ERROR, karoTranslate(KaroMetalNotSupportedTitle), karoTranslate(KaroMetalNotSupportedText));
        exit(1);
      }

      naAddUIReaction(
        con->metalSpace,
        NA_UI_COMMAND_REDRAW,
        karo_DrawZoneWindowContent,
        con);

      naAddSpaceChild(
        contentSpace,
        con->metalSpace,
        naMakePos(0, 0),
        contentRect.size);

      con->drawContext = karoAllocOutputContext(
        KARO_DRAW_TARGET_METAL,
        naGetMetalSpaceSystemContext(con->metalSpace),
        NA_FALSE);

      break;
#endif // NA_OS == NA_OS_MAC_OS_X

  }
  naRefreshUIElement(contentSpace, 0.);
}



static KARO_HDEF void karo_ReshapeGraphicalView(NAReaction reaction) {
  KaroWindowController* con = (KaroWindowController*)reaction.controller;
  NASpace* contentSpace = naGetWindowContentSpace(con->window);
  NARect contentRect = naGetUIElementRect(contentSpace);

  naSetUIElementRect(naGetWindowContentSpace(con->window), contentRect);

  KaroGraphicsEngine graphicsEngine = karoGetPrefsGraphicsEngine();
  
  if((graphicsEngine == KARO_GRAPHICS_ENGINE_OPENGL && !con->openGLSpace)
    || (graphicsEngine == KARO_GRAPHICS_ENGINE_METAL && !con->metalSpace)) {
    rebuildGraphicalView(con);
  }

  if(con->openGLSpace) {
    naSetUIElementRect(con->openGLSpace, contentRect);
  
  #if NA_OS == NA_OS_MAC_OS_X
  }else if(con->metalSpace) {
    naSetUIElementRect(con->metalSpace, contentRect);
  #endif

  }
}



KARO_HDEF void karo_CloseWindow(NAReaction reaction) {
  KaroWindowController* con = (KaroWindowController*)reaction.controller;
  KaroZone* zone = con->zone;
  KaroWork* work = karoGetZoneWorkMutable(zone);
  
  NABool proceed = NA_TRUE;
  NABool isLast = karoIsWorkZoneLast(work, zone);
  if(isLast) {
    proceed = karoEnsureWorkClosingSafe(work);
  }
  
  if(proceed) {
    karoCloseApplicationZone(zone);
  }else{
    naPreventWindowClosing(con->window, NA_TRUE);
  }
}



KARO_HDEF void rebuildGraphicalViewWithMessage(NAMessage message) {
  rebuildGraphicalView(message.reciever);
}



KARO_DEF KaroWindowController* karoAllocWindowController(
  KaroZone* zone,
  const NAUTF8Char* baseName,
  NARect rect)
{
  KaroWindowController* con = naAlloc(KaroWindowController);

  con->inside = NA_FALSE;
  con->zone = zone;

  con->window = naNewWindow(
    baseName,
    rect,
    NA_WINDOW_RESIZEABLE);
  con->openGLSpace = NA_NULL;
  con->metalSpace  = NA_NULL;
  con->drawContext = NA_NULL;

  NASpace* contentSpace = naGetWindowContentSpace(con->window);

  naAddUIReaction(con->window, NA_UI_COMMAND_KEY_DOWN, karo_PressContentKey, con);
  naAddUIReaction(con->window, NA_UI_COMMAND_KEY_UP, karo_ReleaseContentKey, con);
  naAddUIReaction(contentSpace, NA_UI_COMMAND_MOUSE_MOVED, karo_MoveContentMouse, con);
  naAddUIReaction(contentSpace, NA_UI_COMMAND_MOUSE_DOWN, karo_PressContentMouse, con);
  naAddUIReaction(contentSpace, NA_UI_COMMAND_MOUSE_UP, karo_ReleaseContentMouse, con);
  naAddUIReaction(contentSpace, NA_UI_COMMAND_TRANSFORMED, karo_TransformContent, con);
  
  naAddUIReaction(contentSpace, NA_UI_COMMAND_MOUSE_ENTERED, karo_EnterWindow, con);
  naAddUIReaction(contentSpace, NA_UI_COMMAND_MOUSE_EXITED, karo_ExitWindow, con);
  
  naAddUIReaction(con->window, NA_UI_COMMAND_PRESSED, karo_ActivateWindow, con);
  // Changing the window boundary and moving the window on the screen.
  naAddUIReaction(con->window, NA_UI_COMMAND_RESHAPE, karo_ReshapeGraphicalView, con);
  naAddUIReaction(con->window, NA_UI_COMMAND_CLOSES, karo_CloseWindow, con);

  const KaroWork* work = karoGetZoneWorkConst(zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(work);

  naSubscribe(
    doc,
    karoGetDocumentTopic(),
    urlChanged,
    con,
    karo_UpdateWindowControllerUrlWithMessage);

  naSubscribe(
    doc,
    karoGetDocumentTopic(),
    canvasChanged,
    con,
    karo_UpdateWindowControllerWithMessage);

  naSubscribe(
    doc,
    karoGetDocumentTopic(),
    symbolChanged,
    con,
    karo_UpdateWindowControllerWithMessage);

  naSubscribe(
    karoGetZoneToolStatus(zone),
    karoGetToolStatusTopic(),
    toolSelectionChanged,
    con,
    karo_PerformWindowControllerActionWithMessage);

  naSubscribe(
    karoGetZoneToolStatus(zone),
    karoGetToolStatusTopic(),
    visualHelperChanged,
    con,
    karo_UpdateWindowControllerWithMessage);

  naSubscribe(
    karoGetZoneToolStatus(zone),
    karoGetToolStatusTopic(),
    colorSelectionChanged,
    con,
    karo_PerformWindowControllerActionWithMessage);

  naSubscribe(
    karoGetApplicationUIManager(),
    karoGetUIManagerTopic(),
    graphicsEngineChanged,
    con,
    rebuildGraphicalViewWithMessage);

  naSubscribe(
    karoGetApplicationUIManager(),
    karoGetUIManagerTopic(),
    visualRepresentationChanged,
    con,
    karo_UpdateWindowControllerWithMessage);

  naSubscribe(
    work,
    karoGetWorkTopic(),
    contentChanged,
    con,
    karo_UpdateWindowControllerWithMessage);

  naSubscribe(
    work,
    karoGetWorkTopic(),
    actionPositionsChanged,
    con,
    karo_UpdateWindowControllerWithMessage);

  naSubscribe(
    zone,
    karoGetZoneTopic(),
    cursorChanged,
    con,
    karo_UpdateWindowControllerWithMessage);

  naSubscribe(
    zone,
    karoGetZoneTopic(),
    transformationChanged,
    con,
    karo_UpdateWindowControllerWithMessage);

  rebuildGraphicalView(con);

  return con;
}



KARO_DEF void karoDeallocWindowController(KaroWindowController* con) {
  naUnsubscribeAllOfReceyver(con);
  releaseGraphicalView(con);
  naDelete(con->window);
  naFree(con);
}



KARO_DEF void karoUpdateWindowController(KaroWindowController* con) {
  if(con->openGLSpace) {
    naRefreshUIElement(con->openGLSpace, 0.);
  }else if(con->metalSpace) {
    naRefreshUIElement(con->metalSpace, 0.);
  }

  // Set the appropriate mouse cursor.
  if(!karoHasZoneValidMouse(con->zone)) {
    karoActivateMouseCursor(KARO_CURSOR_DEFAULT);
  }else{
    KaroTool tool = karoGetZoneTool(con->zone);
    switch(tool) {
    case KARO_TOOL_ARROW:
      karoActivateMouseCursor(KARO_CURSOR_CROSSHAIR);
      break;
//      case KARO_TOOL_CURVE:
//        karoActivateMouseCursor(KARO_CURSOR_CROSSHAIR);
//        break;
    case KARO_TOOL_DIAMOND:
      karoActivateMouseCursor(KARO_CURSOR_CROSSHAIR);
      break;
    case KARO_TOOL_DRAW:
      karoActivateMouseCursor(KARO_CURSOR_CROSSHAIR);
      break;
    case KARO_TOOL_ERASER:
      karoActivateMouseCursor(KARO_CURSOR_RECTANGLE);
      break;
    case KARO_TOOL_HAND:
      karoActivateMouseCursor(KARO_CURSOR_HAND);
      break;
    case KARO_TOOL_HEXAGON:
      karoActivateMouseCursor(KARO_CURSOR_CROSSHAIR);
      break;
    case KARO_TOOL_LINE:
      karoActivateMouseCursor(KARO_CURSOR_CROSSHAIR);
      break;
    case KARO_TOOL_PAINT:
      karoActivateMouseCursor(KARO_CURSOR_RECTANGLE);
      break;
    case KARO_TOOL_RECTANGLE:
      karoActivateMouseCursor(KARO_CURSOR_CROSSHAIR);
      break;
    case KARO_TOOL_SELECTION:
      karoActivateMouseCursor(KARO_CURSOR_CROSSHAIR);
      break;
    case KARO_TOOL_TEXT:
      karoActivateMouseCursor(KARO_CURSOR_TEXT);
      break;
    default:
      karoActivateMouseCursor(KARO_CURSOR_DEFAULT);
      break;
    }
  }
}



KARO_DEF NARect karoGetWindowControllerRect(KaroWindowController* con) {
  return naGetUIElementRect(con->window);
}

KARO_DEF void karoSetWindowControllerRect(KaroWindowController* con, NARect rect) {
  naSetUIElementRect(con->window, rect);
}

KARO_DEF double karoGetWindowControllerResolutionScale(KaroWindowController* con) {
  return naGetUIElementUIScale(con->window);
}

KARO_DEF void karoAscendWindowControllerWindow(const KaroWindowController* con) {
  naShowWindow(con->window);
}

void karoMarkWindowControllerChanged(KaroWindowController* con, NABool changed) {
  naMarkWindowChanged(con->window, changed);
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
