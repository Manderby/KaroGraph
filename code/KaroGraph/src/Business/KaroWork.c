
#include "KaroWork.h"

#include "NAApp/NAApp.h"
#include "NAStruct/NAArray.h"
#include "NAStruct/NAList.h"
#include "NAStruct/NATree.h"
#include "NAUtility/NAFile.h"
#include "NAUtility/NAJSON.h"
#include "NAUtility/NANotifier.h"
#include "NAVisual/NAImage.h"

#include "../Application/KaroApplication.h"
#include "../Application/KaroCommand.h"
#include "../Application/KaroModalInfo.h"
#include "../Application/KaroPreferences.h"
#include "../Application/KaroTranslator.h"
#include "../Application/KaroWorkManager.h"
#include "../Data/Assets/KaroAsset.h"
#include "../Data/KaroDocumentError.h"
#include "../Presentation/OutputContexts/KaroOutputContext.h"
#include "../Presentation/KaroImageSet.h"
#include "../Presentation/ToolsControllers/KaroToolsController.h"
#include "../Presentation/KaroUIManager.h"
#include "../Presentation/KaroUIMetrics.h"
#include "Chunk/KaroCellData.h"
#include "Elements/KaroElement.h"
#include "Elements/KaroJoin.h"
#include "Zone/KaroToolAction.h"
#include "Zone/KaroZone.h"
#include "KaroCanvas.h"
#include "KaroDocument.h"
#include "KaroExporter.h"
#include "KaroLayer.h"
#include "KaroSubLayer.h"
#include "KaroSymbolData.h"
#include "KaroToolStatus.h"



#define KARO_FLAG_WORK_SELECTION_FLOATING  0x01

#define KARO_DOCUMENT_PREDEFINED_SYMBOL_COUNT 25



static size_t karo_workTopic = 0;
size_t karoGetWorkTopic() {
  if(!karo_workTopic) {karo_workTopic = naRegisterTopic(WORK_SIGNALS_COUNT);}
  return karo_workTopic;
}



struct KaroWork{
  KaroDocument* doc;
  KaroModalInfo* modalInfo;
  KaroLayer* layer;
  KaroLayer* selection;
  NAList zones;
  NAPos floatingShift;
  uint32 flags;
  NAImageSet* symbolImageSet[KARO_DOCUMENT_SYMBOL_COUNT];
  NAImageSet* symbolImageSetSelected[KARO_DOCUMENT_SYMBOL_COUNT];
  NAImageSet* symbolImageSetMedium[KARO_DOCUMENT_SYMBOL_COUNT];
  NAImageSet* symbolImageSetMediumSelected[KARO_DOCUMENT_SYMBOL_COUNT];
  NAPos lastActionPos;
  
  NAList commands;
  NAListIterator nextCommand;
  NAListIterator lastSaveState;
};



KaroWork* karoAllocWork(const NAUTF8Char* baseName) {
  KaroWork* work = naAlloc(KaroWork);

  work->doc = karoAllocDocument(baseName);

  work->modalInfo = karoAllocModalInfo();
  work->layer = karoCreateLayer(karoGetDocumentContentMutable(work->doc));
  work->selection = karoCreateLayer(NA_NULL);
  naInitList(&work->zones);
  work->floatingShift = naMakePos(0., 0.);
  work->flags = 0;

  // Setting the symbols
  for(size_t i = 0; i < KARO_DOCUMENT_SYMBOL_COUNT; ++i) {
    work->symbolImageSet[i] = NA_NULL;
    work->symbolImageSetSelected[i] = NA_NULL;
    work->symbolImageSetMedium[i] = NA_NULL;
    work->symbolImageSetMediumSelected[i] = NA_NULL;
  }
  
  karoRebuildWorkSymbolImages(work);

  work->lastActionPos = naMakePos(0., 0.);
  
  naInitList(&work->commands);
  work->nextCommand = naMakeListModifier(&work->commands);
  work->lastSaveState = naMakeListAccessor(&work->commands);

  karoSetModalInfoInteractionStatus(work->modalInfo, KARO_INTERACTION_STATUS_WORK_READY);

  return work;
}



void karoDeallocWork(KaroWork* work) {
  naClearListIterator(&work->nextCommand);
  naClearListIterator(&work->lastSaveState);
  
  naClearList(&work->commands, (NAMutator)naDelete);
  
  for(size_t i = 0; i < KARO_DOCUMENT_SYMBOL_COUNT; ++i) {
    if(work->symbolImageSet[i]) {naRelease(work->symbolImageSet[i]);}
    if(work->symbolImageSetSelected[i]) {naRelease(work->symbolImageSetSelected[i]);}
    if(work->symbolImageSetMedium[i]) {naRelease(work->symbolImageSetMedium[i]);}
    if(work->symbolImageSetMediumSelected[i]) {naRelease(work->symbolImageSetMediumSelected[i]);}
  }
  
  #if NA_DEBUG
    if(!naIsListEmpty(&work->zones))
      karoError("There are still zones defined for this work");
  #endif
  naClearList(&work->zones, NA_NULL);
  
  naRelease(work->selection);
  naRelease(work->layer);
  karoDeallocModalInfo(work->modalInfo);
  karoDeallocDocument(work->doc);

  naFree(work);
}



void karoSetWorkInteractionStatus(KaroWork* work, KaroInteractionStatus status) {
  karoSetModalInfoInteractionStatus(work->modalInfo, status);
}


void karoSetWorkmodalInfoProgress(KaroWork* work, const NAString* infoText) {
  karoSetModalInfoProgress(work->modalInfo, infoText);
}


void karoSetWorkProgress(KaroWork* work, const NAUTF8Char* infoText) {
  NAString* newString = naNewStringWithFormat("%s", infoText);
  karoSetModalInfoProgress(work->modalInfo, newString);
  naDelete(newString);
}




void karoUpdateWorkSymbolImage(KaroWork* work, KaroSymbolId id) {
  const KaroDocument* doc = karoGetWorkDocumentConst(work);
  
  if(work->symbolImageSet[id]) {naRelease(work->symbolImageSet[id]);}
  if(work->symbolImageSetSelected[id]) {naRelease(work->symbolImageSetSelected[id]);}
  if(work->symbolImageSetMedium[id]) {naRelease(work->symbolImageSetMedium[id]);}
  if(work->symbolImageSetMediumSelected[id]) {naRelease(work->symbolImageSetMediumSelected[id]);}

  double factor = KARO_MAIN_UI_RESOLUTION_FACTOR;

  KaroToolsSize toolsSize = karoGetPrefsToolsSize();

  // The projection shifts the drawing towards the bottom left. This is
  // because the buttons are 1 pt smaller in width such that they have an odd
  // number of points.
  NARect projectionRect = naMakeRect(
    naMakePos(
      -(double)(KARO_TOOLS_BUTTON_BASE / 2) + .5,
      -(double)(KARO_TOOLS_BUTTON_BASE / 2) + .5),
    naMakeSize(
      KARO_TOOLS_BUTTON_BASE,
      KARO_TOOLS_BUTTON_BASE));

  NAImage* symbolImage = karoCreateSymbolDataImage(
    karoGetDocumentSymbolDataConst(doc, id),
    factor,
    toolsSize,
    projectionRect);
  work->symbolImageSet[id] = karoCreateImageSetWithSymbolImage(symbolImage, toolsSize);
  work->symbolImageSetSelected[id] = karoCreateImageSetWithSelectedSymbolImage(symbolImage, toolsSize);
  naRelease(symbolImage);
  
  if(toolsSize == KARO_TOOLS_SIZE_MEDIUM) {
    work->symbolImageSetMedium[id] = naRetain(work->symbolImageSet[id]);
    work->symbolImageSetMediumSelected[id] = naRetain(work->symbolImageSetSelected[id]);
  }else{
    NAImage* symbolImageMedium = karoCreateSymbolDataImage(
      karoGetDocumentSymbolDataConst(doc, id),
      factor,
      KARO_TOOLS_SIZE_MEDIUM,
      projectionRect);
    work->symbolImageSetMedium[id] = karoCreateImageSetWithSymbolImage(symbolImageMedium, KARO_TOOLS_SIZE_MEDIUM);
    work->symbolImageSetMediumSelected[id] = karoCreateImageSetWithSelectedSymbolImage(symbolImageMedium, KARO_TOOLS_SIZE_MEDIUM);
    naRelease(symbolImageMedium);
  }
}



void karoRebuildWorkSymbolImages(KaroWork* work) {
  for(KaroSymbolId i = 0; i < KARO_DOCUMENT_SYMBOL_COUNT; ++i) {
    karoUpdateWorkSymbolImage(work, i);
  }
}



NARecti64 karoGetWorkBounds(const KaroWork* work) {
  return karoGetLayerBounds(work->layer);
}




NASize karoGetWorkPrintableArea(const KaroWork* work) {
  return karoGetDocumentPrintableArea(work->doc, karoGetApplicationPageBounds());
}




void karoIncreaseDocumentCmd(void* controller);
void karoDecreaseDocumentCmd(void* controller);



void karoFinishWorkToolActions(KaroWork* work) {
  karoCommitWorkChanges(work);
  naForeachListMutable(&work->zones, (NAMutator)karoStopZoneToolAction);
}



void karoCancelWorkToolActions(KaroWork* work) {
  karoDiscardWorkChanges(work);
  naForeachListMutable(&work->zones, (NAMutator)karoStopZoneToolAction);
}



void karoCondenseWorkZoneTools(KaroWork* work) {
  NAListIterator iter = naMakeListMutator(&work->zones);
  while(naIterateList(&iter)) {
    KaroZone* zone = naGetListCurMutable(&iter);

    karoSetZoneInteractionStatus(zone, KARO_INTERACTION_STATUS_CONDENSED);
  }
  naClearListIterator(&iter);
}



void karoDeleteWorkSelectedContents(KaroWork* work) {
  if(karoIsWorkSelectionFloating(work)) {
    // The selected content is floating, delete it. Only delete the overlay.
    karoDiscardLayerPlusChanges(work->layer);
  }else if(karoHasWorkSelection(work)) {
    // A selection is present. Delete the underlying contents.
    // todo: make sure, there are no active changes in selection
    karoEraseLayerSelected(work->layer, work->selection);
  }else{
    // nothing is selected
    return;
  }

  karoClearWorkSelection(work);
  karoCommitWorkChanges(work);
}



KARO_DEF const KaroDocument* karoGetWorkDocumentConst(const KaroWork* work) {
  return work->doc;
}
KARO_DEF KaroDocument* karoGetWorkDocumentMutable(KaroWork* work) {
  return work->doc;
}



KARO_DEF const KaroLayer* karoGetWorkLayerConst(const KaroWork* work) {
  return work->layer;
}
KARO_DEF KaroLayer* karoGetWorkLayerMutable(KaroWork* work) {
  return work->layer;
}



KARO_DEF const KaroLayer* karoGetWorkSelectionConst(const KaroWork* work) {
  return work->selection;
}
KARO_DEF KaroLayer* karoGetWorkSelectionMutable(KaroWork* work) {
  return work->selection;
}



KARO_DEF const KaroModalInfo* karoGetWorkModalInfo(const KaroWork* work) {
  const KaroModalInfo* appModalInfo = karoGetApplicationModalInfo();
  return (karoGetModalInfoInteractionStatus(appModalInfo) == KARO_INTERACTION_STATUS_APPLICATION_READY) ? work->modalInfo : appModalInfo;
}



NABool karoHasWorkSelection(const KaroWork* work) {
  return !karoIsLayerEmpty(work->selection);
}



NABool karoIsWorkSelectionFloating(const KaroWork* work) {
  return naGetFlagu32(work->flags, KARO_FLAG_WORK_SELECTION_FLOATING);
}



KARO_DEF const NAImageSet* karoGetWorkSymbolImageSetConst(const KaroWork* work, KaroSymbolId id) {
  return work->symbolImageSet[id];
}
KARO_DEF const NAImageSet* karoGetWorkSymbolImageSetSelectedConst(const KaroWork* work, KaroSymbolId id) {
  return work->symbolImageSetSelected[id];
}
KARO_DEF const NAImageSet* karoGetWorkSymbolImageSetMediumConst(const KaroWork* work, KaroSymbolId id) {
  return work->symbolImageSetMedium[id];
}
KARO_DEF const NAImageSet* karoGetWorkSymbolImageSetMediumSelectedConst(const KaroWork* work, KaroSymbolId id) {
  return work->symbolImageSetMediumSelected[id];
}



void karoCommitWorkChanges(KaroWork* work) {
  NABool hasSomethingToCommit = NA_FALSE;
  if(karoHasLayerChanges(work->layer)) {hasSomethingToCommit = NA_TRUE;}
  if(karoHasLayerChanges(work->selection)) {hasSomethingToCommit = NA_TRUE;}

  if(hasSomethingToCommit) {
    karoInvalidateLayerAlternateObjects(work->layer);
    karoInvalidateLayerAlternateObjects(work->selection);

    karoCombineLayerChanges(work->layer);
    karoCombineLayerChanges(work->selection);
    
    KaroCommand* makroCmd = karoNewMacroCmd();
    karoAddSubCommand(makroCmd, karoNewSubmitLayerContentCmd(work, work->layer));
    karoAddSubCommand(makroCmd, karoNewSubmitLayerContentCmd(work, work->selection));
    karoCommitWorkCommand(work, makroCmd);

    naSetFlagu32(&work->flags, KARO_FLAG_WORK_SELECTION_FLOATING, NA_FALSE);
  }
}



void karoDiscardWorkChanges(KaroWork* work) {
  naSetFlagu32(&work->flags, KARO_FLAG_WORK_SELECTION_FLOATING, NA_FALSE);
}



void karoSelectWorkInRect(KaroWork* work, NARect rect, NABool recursive) {
  karoDiscardLayerChanges(work->selection);
  karoTick();
  karoSelectLayerInRect(work->layer, rect, work->selection, NA_TRUE, recursive);
}



void karoDeselectWorkInRect(KaroWork* work, NARect rect, NABool recursive) {
  karoDiscardLayerChanges(work->selection);
  karoTick();
  karoSelectLayerInRect(work->layer, rect, work->selection, NA_FALSE, recursive);
}



void karoMakeWorkSelectionFloating(KaroWork* work, NABool keepOld) {
  karoMakeLayerSelectionFloating(work->layer, work->selection, keepOld);
  naSetFlagu32(&work->flags, KARO_FLAG_WORK_SELECTION_FLOATING, NA_TRUE);
  work->floatingShift = naMakePos(0., 0.);
  karoShiftLayerFloating(work->layer, work->selection, work->floatingShift);
}



void karoDragWorkFloatingSelectionAbsoluteByShift(KaroWork* work, NAPos shift) {
  karoDiscardLayerPlusChanges(work->layer);
  work->floatingShift = shift;
  karoShiftLayerFloating(work->layer, work->selection, work->floatingShift);
}



void karoDragWorkFloatingSelectionRelativeByShift(KaroWork* work, NAPosi32 shift) {
  karoDiscardLayerPlusChanges(work->layer);
  work->floatingShift.x += shift.x;
  work->floatingShift.y += shift.y;
  karoShiftLayerFloating(work->layer, work->selection, work->floatingShift);

  naPublish(
    work,
    karoGetWorkTopic(),
    contentChanged,
    NA_NULL);
}



void karoClearWorkSelection(KaroWork* work) {
  karoEraseLayer(work->selection);
}



void karoSetWorkLastActionPos(KaroWork* work, NAPos pos) {
  work->lastActionPos = pos;
}



void karoSetWorkCellData(KaroWork* work, KaroCellData data, NAPos startPos, NAPos endPos, NAPos anchorpos, NABool large) {
  karoRefLayerCellDataLine(work->layer, data, startPos, endPos, anchorpos, large, NA_TRUE);

  naPublish(
    work,
    karoGetWorkTopic(),
    contentChanged,
    NA_NULL);
}



void karoSetWorkArrow(KaroWork* work, KaroElement* closeelem, NAPos pos, NAPos end, KaroArrowHead defaultArrowHead) {
  if(karoGetElementType(closeelem) == KARO_ELEMENT_EDGE) {
    karoChangeLayerEdgeArrows(work->layer, (KaroEdge*)closeelem, pos, end, defaultArrowHead);

    naPublish(
      work,
      karoGetWorkTopic(),
      contentChanged,
      NA_NULL);
  }
}



void karoEraseWorkIn(KaroWork* work, NARect rect) {
  karoEraseLayerInRect(work->layer, rect);
}



void karoPaintWorkIn(KaroWork* work, NARect rect, KaroLineThickness thickness, KaroColorId colorId, NABool paintthickness) {
  karoPaintLayerInRect(work->layer, rect, thickness, colorId, paintthickness);
}



void karoSetWorkLine(KaroWork* work, NAPos start, NAPos end, KaroArrowHead startArrow, KaroArrowHead endArrow, KaroElement* startelem, KaroElement* endelem, KaroLineThickness thickness, KaroColorId color, NABool round) {
  NA_UNUSED(startelem);
  NA_UNUSED(endelem);
  KaroSubLayer* plus = karoGetLayerPlus(work->layer);
  
  if(round) {
    start = karoMakePosWithSubPos(start);
    end = karoMakePosWithSubPos(end);
  }

  NAPos startPos = naMakePos(start.x, start.y);
  NAPos endPos = naMakePos(end.x, end.y);

  if(!naEqualPos(startPos, endPos)) {
    KaroJoin* join1;
    if(startelem && karoGetElementType(startelem) == KARO_ELEMENT_JOIN) {
      join1 = (KaroJoin*)startelem;
    }else{
      join1 = karoCreateSubLayerJoin(plus, startPos);
    }

    KaroJoin* join2;
    if(endelem && karoGetElementType(endelem) == KARO_ELEMENT_JOIN) {
      join2 = (KaroJoin*)endelem;
    }else{
      join2 = karoCreateSubLayerJoin(plus, endPos);
    }

    karoCreateSubLayerEdge(
      plus,
      join1,
      join2,
      color,
      thickness,
      startArrow,
      endArrow,
      (startArrow != KARO_ARROW_HEAD_NONE) ? KARO_ARROW_1_DIRECTION_IN : 0);

    naPublish(
      work,
      karoGetWorkTopic(),
      contentChanged,
      NA_NULL);
  }
}



//void karoSetWorkCurve(KaroWork* work, NAPos start, NAPos end, NABool startArrow, NABool endArrow, KaroElement* startelem, KaroElement* endelem, KaroLineThickness thickness, KaroColorId color) {
//  NA_UNUSED(startelem);
//  NA_UNUSED(endelem);
//  KaroSubLayer* plus = karoGetLayerPlus(work->layer);
//  
//  start = karoMakePosWithSubPos(start);
//  end = karoMakePosWithSubPos(end);
//
//  NAPos startPos = naMakePos(start.x, start.y);
//  NAPos endPos = naMakePos(end.x, end.y);
//
//  if(!naEqualPos(startPos, endPos)) {
//    KaroJoin* join1;
//    if(karoGetElementType(startelem) == KARO_ELEMENT_JOIN) {
//      join1 = (KaroJoin*)startelem;
//    }else{
//      join1 = karoCreateSubLayerJoin(plus, startPos);
//    }
//
//    KaroHandle* handle1 = karoCreateSubLayerHandle(plus, naMakePos(startPos.x + 20., startPos.y));
//
//    KaroJoin* join2;
//    if(karoGetElementType(endelem) == KARO_ELEMENT_JOIN) {
//      join2 = (KaroJoin*)endelem;
//    }else{
//      join2 = karoCreateSubLayerJoin(plus, naMakePos(startPos.x + 20, startPos.y - 20));
//    }
//
//    KaroHandle* handle2 = karoCreateSubLayerHandle(plus, naMakePos(endPos.x, endPos.y));
//
//    int64 flags = 0;
//    if(startArrow) {flags |= KARO_EDGE_FLAG_ARROW_1_IN;}
//    if(endArrow) {flags |= KARO_EDGE_FLAG_ARROW_2_OUT;}
//
//    karoCreateSubLayerCurve(plus, join1, handle1, handle2, join2, color, thickness, flags);
//    naPublish(
//      work,
//      karoGetWorkTopic(),
//      contentChanged,
//      NA_NULL);
//  }
//}



void karoSetWorkRectangle(KaroWork* work, NARect rect, NABool filled, NABool rounded, KaroLineThickness thickness, KaroColorId color) {
  NA_UNUSED(filled);
  NA_UNUSED(rounded);
  KaroSubLayer* plus = karoGetLayerPlus(work->layer);

  NARecti64 rectInt = naMakeRecti64Combination(
    karoMakePosi64WithPosRound(rect.pos),
    karoMakePosi64WithPos(naMakePos(rect.pos.x + rect.size.width, rect.pos.y + rect.size.height)));

  if(rectInt.size.width <= 1 || rectInt.size.height <= 1) {
    if(!(rectInt.size.width <= 1 && rectInt.size.height <= 1)) {
      karoSetWorkLine(
        work,
        naMakePos((double)rectInt.pos.x, (double)rectInt.pos.y),
        naMakePos((double)naGetRecti64MaxX(rectInt),
        (double)naGetRecti64MaxY(rectInt)),
        NA_FALSE, NA_FALSE,
        NA_NULL, NA_NULL,
        thickness, color, NA_TRUE);
    }
  }else{
    NAPos pos1 = naMakePos((double)rectInt.pos.x, (double)rectInt.pos.y);
    NAPos pos2 = naMakePos((double)naGetRecti64MaxX(rectInt), (double)rectInt.pos.y);
    NAPos pos3 = naMakePos((double)naGetRecti64MaxX(rectInt), (double)naGetRecti64MaxY(rectInt));
    NAPos pos4 = naMakePos((double)rectInt.pos.x, (double)naGetRecti64MaxY(rectInt));
    KaroJoin* join1 = karoCreateSubLayerJoin(plus, pos1);
    KaroJoin* join1b = karoCreateSubLayerJoin(plus, pos1);
    KaroJoin* join2 = karoCreateSubLayerJoin(plus, pos2);
    KaroJoin* join2b = karoCreateSubLayerJoin(plus, pos2);
    KaroJoin* join3 = karoCreateSubLayerJoin(plus, pos3);
    KaroJoin* join3b = karoCreateSubLayerJoin(plus, pos3);
    KaroJoin* join4 = karoCreateSubLayerJoin(plus, pos4);
    KaroJoin* join4b = karoCreateSubLayerJoin(plus, pos4);
    karoCreateSubLayerEdge(plus, join1, join2b, color, thickness, KARO_ARROW_HEAD_NONE, KARO_ARROW_HEAD_NONE, 0);
    karoCreateSubLayerEdge(plus, join2, join3b, color, thickness, KARO_ARROW_HEAD_NONE, KARO_ARROW_HEAD_NONE, 0);
    karoCreateSubLayerEdge(plus, join3, join4b, color, thickness, KARO_ARROW_HEAD_NONE, KARO_ARROW_HEAD_NONE, 0);
    karoCreateSubLayerEdge(plus, join4, join1b, color, thickness, KARO_ARROW_HEAD_NONE, KARO_ARROW_HEAD_NONE, 0);
  }
  naPublish(
    work,
    karoGetWorkTopic(),
    contentChanged,
    NA_NULL);
}



void karoSetWorkDiamond(KaroWork* work, NAPos start, NAPos end, NABool filled, NABool squared, KaroLineThickness thickness, KaroColorId color) {
  NA_UNUSED(filled);
  NA_UNUSED(squared);
  KaroSubLayer* plus = karoGetLayerPlus(work->layer);

  start = karoMakePosWithSubPos(start);
  end = karoMakePosWithSubPos(end);
  

  int64 diffx = (int64)end.x - (int64)start.x;
  int64 diffy = (int64)end.y - (int64)start.y;

  if(diffx == 0 || diffy == 0) {
    if(!(diffx == 0 && diffy == 0)) {
      karoSetWorkLine(work, start, end, NA_FALSE, NA_FALSE, NA_NULL, NA_NULL, thickness, color, NA_TRUE);
    }
  }else{
    NARecti64 rect;
    if(naAbsi64(diffx) >= naAbsi64(diffy)) {
      if(end.x > start.x) {
        if(naAbsi64(diffx) % 2) {end.x += 1; diffx += 1;}
        rect = naMakeRecti64S((int64)start.x, (int64)start.y - naAbsi64(diffy), naAbsi64(diffx), 2 * naAbsi64(diffy));
      }else{
        if(naAbsi64(diffx) % 2) {end.x -= 1; diffx -= 1;}
        rect = naMakeRecti64S((int64)end.x, (int64)start.y - naAbsi64(diffy), naAbsi64(diffx), 2 * naAbsi64(diffy));
      }
    }else{
      if(end.y > start.y) {
        if(naAbsi64(diffy) % 2) {end.y += 1; diffy += 1;}
        rect = naMakeRecti64S((int64)start.x - naAbsi64(diffx), (int64)start.y, 2 * naAbsi64(diffx), naAbsi64(diffy));
      }else{
        if(naAbsi64(diffy) % 2) {end.y -= 1; diffy -= 1;}
        rect = naMakeRecti64S((int64)start.x - naAbsi64(diffx), (int64)end.y, 2 * naAbsi64(diffx), naAbsi64(diffy));
      }
    }

    NAPosi64 centerPos = naGetRecti64Center(rect);
    NAPos pos1 = naMakePos((double)centerPos.x, (double)rect.pos.y);
    NAPos pos2 = naMakePos((double)naGetRecti64EndX(rect), (double)centerPos.y);
    NAPos pos3 = naMakePos((double)centerPos.x, (double)naGetRecti64EndY(rect));
    NAPos pos4 = naMakePos((double)rect.pos.x, (double)centerPos.y);
    KaroJoin* join1 = karoCreateSubLayerJoin(plus, pos1);
    KaroJoin* join1b = karoCreateSubLayerJoin(plus, pos1);
    KaroJoin* join2 = karoCreateSubLayerJoin(plus, pos2);
    KaroJoin* join2b = karoCreateSubLayerJoin(plus, pos2);
    KaroJoin* join3 = karoCreateSubLayerJoin(plus, pos3);
    KaroJoin* join3b = karoCreateSubLayerJoin(plus, pos3);
    KaroJoin* join4 = karoCreateSubLayerJoin(plus, pos4);
    KaroJoin* join4b = karoCreateSubLayerJoin(plus, pos4);
    karoCreateSubLayerEdge(plus, join1, join2b, color, thickness, KARO_ARROW_HEAD_NONE, KARO_ARROW_HEAD_NONE, 0);
    karoCreateSubLayerEdge(plus, join2, join3b, color, thickness, KARO_ARROW_HEAD_NONE, KARO_ARROW_HEAD_NONE, 0);
    karoCreateSubLayerEdge(plus, join3, join4b, color, thickness, KARO_ARROW_HEAD_NONE, KARO_ARROW_HEAD_NONE, 0);
    karoCreateSubLayerEdge(plus, join4, join1b, color, thickness, KARO_ARROW_HEAD_NONE, KARO_ARROW_HEAD_NONE, 0);
  }
  naPublish(
    work,
    karoGetWorkTopic(),
    contentChanged,
    NA_NULL);
}



void karoSetWorkHexagon(KaroWork* work, NAPos start, NAPos end, NABool filled, NABool squared, KaroLineThickness thickness, KaroColorId color) {
  NA_UNUSED(filled);
  NA_UNUSED(squared);
  NA_UNUSED(start);
  KaroSubLayer* plus = karoGetLayerPlus(work->layer);

  start = karoMakePosWithSubPos(start);
  end = karoMakePosWithSubPos(end);

  int64 diffx = (int64)end.x - (int64)start.x;
  int64 diffy = (int64)end.y - (int64)start.y;

  if(diffx == 0 || diffy == 0) {
    if(!(diffx == 0 && diffy == 0)) {
      karoSetWorkLine(work, start, end, NA_FALSE, NA_FALSE, NA_NULL, NA_NULL, thickness, color, NA_TRUE);
    }
  }else{
    NABool horizontal;
    
    NARecti64 rect;
    if(naAbsi64(diffx) >= naAbsi64(diffy)) {
      horizontal = NA_TRUE;
      if(end.x > start.x) {
        rect = naMakeRecti64SE((int64)start.x, (int64)start.y - naAbsi64(diffy), naAbsi64(diffx), 2 * naAbsi64(diffy));
      }else{
        rect = naMakeRecti64SE((int64)end.x, (int64)start.y - naAbsi64(diffy), naAbsi64(diffx), 2 * naAbsi64(diffy));
      }
    }else{
      horizontal = NA_FALSE;
      if(end.y > start.y) {
        rect = naMakeRecti64SE((int64)start.x - naAbsi64(diffx), (int64)start.y, 2 * naAbsi64(diffx), naAbsi64(diffy));
      }else{
        rect = naMakeRecti64SE((int64)start.x - naAbsi64(diffx), (int64)end.y, 2 * naAbsi64(diffx), naAbsi64(diffy));
      }
    }
    rect = naMakeRecti64Positive(rect);

    NAPos pos1;
    NAPos pos2;
    NAPos pos3;
    NAPos pos4;
    NAPos pos5;
    NAPos pos6;

    NAPosi64 centerPos = naGetRecti64Center(rect);
    if(horizontal) {
      int64 side = (int64)naRound(0.25 * naAbs((double)diffx));
      pos1 = naMakePos((double)rect.pos.x, (double)centerPos.y);
      pos2 = naMakePos((double)(rect.pos.x + side), (double)rect.pos.y);
      pos3 = naMakePos((double)(naGetRecti64EndX(rect) - side), (double)rect.pos.y);
      pos4 = naMakePos((double)naGetRecti64EndX(rect), (double)centerPos.y);
      pos5 = naMakePos((double)naGetRecti64EndX(rect) - side, (double)naGetRecti64EndY(rect));
      pos6 = naMakePos((double)(rect.pos.x + side), (double)naGetRecti64EndY(rect));
    }else{
      int64 side = (int64)naRound(0.25 * naAbs((double)diffy));
      pos1 = naMakePos((double)centerPos.x, (double)rect.pos.y);
      pos2 = naMakePos((double)rect.pos.x, (double)(rect.pos.y + side));
      pos3 = naMakePos((double)rect.pos.x, (double)(naGetRecti64EndY(rect) - side));
      pos4 = naMakePos((double)centerPos.x, (double)naGetRecti64EndY(rect));
      pos5 = naMakePos((double)naGetRecti64EndX(rect), (double)(naGetRecti64EndY(rect) - side));
      pos6 = naMakePos((double)naGetRecti64EndX(rect), (double)(rect.pos.y + side));
    }
    KaroJoin* join1 = karoCreateSubLayerJoin(plus, pos1);
    KaroJoin* join1b = karoCreateSubLayerJoin(plus, pos1);
    KaroJoin* join2 = karoCreateSubLayerJoin(plus, pos2);
    KaroJoin* join2b = karoCreateSubLayerJoin(plus, pos2);
    KaroJoin* join3 = karoCreateSubLayerJoin(plus, pos3);
    KaroJoin* join3b = karoCreateSubLayerJoin(plus, pos3);
    KaroJoin* join4 = karoCreateSubLayerJoin(plus, pos4);
    KaroJoin* join4b = karoCreateSubLayerJoin(plus, pos4);
    KaroJoin* join5 = karoCreateSubLayerJoin(plus, pos5);
    KaroJoin* join5b = karoCreateSubLayerJoin(plus, pos5);
    KaroJoin* join6 = karoCreateSubLayerJoin(plus, pos6);
    KaroJoin* join6b = karoCreateSubLayerJoin(plus, pos6);
    karoCreateSubLayerEdge(plus, join1, join2b, color, thickness, KARO_ARROW_HEAD_NONE, KARO_ARROW_HEAD_NONE, 0);
    karoCreateSubLayerEdge(plus, join2, join3b, color, thickness, KARO_ARROW_HEAD_NONE, KARO_ARROW_HEAD_NONE, 0);
    karoCreateSubLayerEdge(plus, join3, join4b, color, thickness, KARO_ARROW_HEAD_NONE, KARO_ARROW_HEAD_NONE, 0);
    karoCreateSubLayerEdge(plus, join4, join5b, color, thickness, KARO_ARROW_HEAD_NONE, KARO_ARROW_HEAD_NONE, 0);
    karoCreateSubLayerEdge(plus, join5, join6b, color, thickness, KARO_ARROW_HEAD_NONE, KARO_ARROW_HEAD_NONE, 0);
    karoCreateSubLayerEdge(plus, join6, join1b, color, thickness, KARO_ARROW_HEAD_NONE, KARO_ARROW_HEAD_NONE, 0);
  }

  naPublish(
    work,
    karoGetWorkTopic(),
    contentChanged,
    NA_NULL);
}



void karoInceptWorkSubLayer(KaroWork* work, KaroSubLayer* subLayer) {
  #ifndef NDEBUG
    if(karoIsSubLayerActive(subLayer))
      karoError("Can not incept an active subLayer");
  #endif
  karoFinishWorkToolActions(work);
  karoClearWorkSelection(work);

  NARecti64 subLayerRect = karoGetSubLayerContentRect(subLayer);
  NAPosi64 contentcenter;
  if(naIsRecti64Empty(subLayerRect)) {
    contentcenter = naMakePosi64Zero();
  }else{
    contentcenter = naGetRecti64Center(subLayerRect);
  }
  NAPos shift = naMakePos(work->lastActionPos.x - contentcenter.x, work->lastActionPos.y - contentcenter.y);
  karoSetLayerPlus(work->layer, subLayer, shift);

  naPublish(
    work,
    karoGetWorkTopic(),
    contentChanged,
    NA_NULL);

  karoCommitWorkChanges(work);
}



KARO_HDEF void karo_MarkWorkChanged(KaroWork* work, NABool changed) {
  NAListIterator it = naMakeListMutator(&work->zones);
  while(naIterateList(&it)) {
    KaroZone* zone = naGetListCurMutable(&it);
    karoMarkZoneChanged(zone, changed);
  }
  naClearListIterator(&it);
}



void karoCommitWorkCommand(KaroWork* work, KaroCommand* command) {
  // Remove all commands which come after the current command.
  while(!naIsListAtInitial(&work->nextCommand)) {
    if(naEqualListIterator(&work->nextCommand, &work->lastSaveState)) {
      // Reinitialize the lastSaveState to be non-existent.
      naClearListIterator(&work->lastSaveState);
      work->lastSaveState = naMakeListAccessor(&work->commands);
    }
    KaroCommand* removeCmd = naRemoveListCurMutable(&work->nextCommand, NA_TRUE);
    naDelete(removeCmd);
  }
  
  // Execute the command
  command->executeCallback(command, CommandDo);
  
  // Add the command to the list.
  naAddListBeforeMutable(&work->nextCommand, command);
  
  karo_MarkWorkChanged(work, NA_TRUE);
  
  naPublish(
    work,
    karoGetWorkTopic(),
    undoStackChanged,
    NA_NULL);
}



void karoPerformWorkUndo(KaroWork* work) {
  karoFinishWorkToolActions(work);

  naIterateListBack(&work->nextCommand);
  if(!naIsListAtInitial(&work->nextCommand)) {
    KaroCommand* command = naGetListCurMutable(&work->nextCommand);
    command->executeCallback(command, CommandUndo);
    if(command->translationID != KaroTranslationIDNull) {
      karoFlashStatusStrings(karoTranslate(command->translationID), karoTranslate(KaroMenuItemUndo));
    }

    karo_MarkWorkChanged(work, !karoIsWorkAtSavePoint(work));

    naPublish(
      work,
      karoGetWorkTopic(),
      contentChanged,
      NA_NULL);

    naPublish(
      work,
      karoGetWorkTopic(),
      undoStackChanged,
      NA_NULL);

  }else{
    naIterateList(&work->nextCommand);
  }
}



void karoPerformWorkRedo(KaroWork* work) {
  karoCancelWorkToolActions(work);

  if(!naIsListAtInitial(&work->nextCommand)) {
    KaroCommand* command = naGetListCurMutable(&work->nextCommand);
    command->executeCallback(command, CommandRedo);
    if(command->translationID != KaroTranslationIDNull) {
      karoFlashStatusStrings(karoTranslate(command->translationID), karoTranslate(KaroMenuItemRedo));
    }
    naIterateList(&work->nextCommand);

    karo_MarkWorkChanged(work, !karoIsWorkAtSavePoint(work));
  }

  naPublish(
    work,
    karoGetWorkTopic(),
    contentChanged,
    NA_NULL);
    
  naPublish(
    work,
    karoGetWorkTopic(),
    undoStackChanged,
    NA_NULL);
}



NABool karoHasWorkUndoItems(const KaroWork* work) {
  return !naIsListEmpty(&work->commands) && !naIsListAtFirst(&work->nextCommand);
}



NABool karoHasWorkRedoItems(const KaroWork* work) {
  return !naIsListAtInitial(&work->nextCommand);
}



KARO_DEF NABool karoIsWorkAtSavePoint(const KaroWork* work) {
  NABool isAtBottom = NA_FALSE;
  NABool isAtSavePoint = NA_FALSE;
  NAListIterator testIt = naMakeListAccessor(&work->commands);
  
  naLocateListIterator(&testIt, &work->nextCommand);
  naIterateListBack(&testIt);
  if(naIsListAtInitial(&testIt)) {
    isAtBottom = NA_TRUE;
  }
  if(naEqualListIterator(&testIt, &work->lastSaveState)) {
    isAtSavePoint = NA_TRUE;
  }
  
  naClearListIterator(&testIt);
  return isAtBottom || isAtSavePoint;
}



KARO_DEF KaroPagination karoGetWorkExportPagination(const KaroWork* work) {
  const KaroExporter* exporter = karoGetDocumentExporter(work->doc);
  return karoGetExporterPagination(exporter);
}



KARO_DEF void karoSetWorkCanvasTemporary(const KaroWork* work, KaroCanvas* canvas) {
  karoSetDocumentCanvas(work->doc, canvas);
}
KARO_DEF void karoSetWorkExporterTemporary(const KaroWork* work, KaroExporter* exporter) {
  karoSetDocumentExporter(work->doc, exporter);
}



KARO_DEF KaroZone* karoSpawnWorkZone(KaroWork* work, KaroUIManager* uiManager) {
  KaroZone* zone = karoAllocZone(work, uiManager);
  naAddListLastMutable(&work->zones, zone);
  return zone;
}



KARO_HDEF void karo_KillWorkZone(KaroWork* work, KaroZone* zone, KaroUIManager* uiManager) {
  NAListIterator it = naMakeListModifier(&work->zones);
  naLocateListData(&it, zone);
  if(naIsListAtInitial(&it)) {
    #if NA_DEBUG
      karoError("Zone is not from this work");
    #endif
  } else {
    naRemoveListCurMutable(&it, NA_FALSE);\
  }
  naClearListIterator(&it);
  
  karoDeallocZone(zone, uiManager);
}



KARO_DEF void karoCloseWorkZone(
  KaroWork* work,
  KaroZone* zone,
  KaroWorkManager* workManager,
  KaroUIManager* uiManager)
{
  if(zone) {
    karo_KillWorkZone(work, zone, uiManager);
    // Reaching here, the zone does not exist anymore.
    
    // Find a new zone to be the current zone of the uiManager.
    if(karoGetUIManagerCurZoneConst(uiManager) == zone) {
      if(!naIsListEmpty(&work->zones)) {
        KaroZone* nextZone = naGetListFirstMutable(&work->zones);
        karoSetUIManagerCurZone(uiManager, nextZone);
      }else{
        KaroWork* nextWork = karoGetWorkManagerNextWork(workManager, work);
        if(nextWork) {
          NAListIterator it = naMakeListMutator(&nextWork->zones);
          while(naIterateList(&it)) {
            KaroZone* nextZone = naGetListCurMutable(&it);
            karoSetUIManagerCurZone(uiManager, nextZone);
            karoAscendZoneWindow(nextZone);
          }
          naClearListIterator(&it);
        }else{
          karoSetUIManagerCurZone(uiManager, NA_NULL);
        }
      }
    }

  }else{
    // We repeat until there is no more zone left.
    while(NA_TRUE) {
      if(naIsListEmpty(&work->zones)) { break; }
      zone = naGetListFirstMutable(&work->zones);
      karoCloseWorkZone(work, zone, workManager, uiManager);
    }
  }
}



KARO_DEF void karoPresentWork(KaroWork* work, KaroUIManager* uiManager) {
  NAListIterator it = naMakeListMutator(&work->zones);
  while(naIterateList(&it)) {
    KaroZone* zone = naGetListCurMutable(&it);
    karoAscendZoneWindow(zone);
  }
  naClearListIterator(&it);
  karoSetUIManagerCurZone(uiManager, naGetListFirstMutable(&work->zones));
}



KARO_DEF NABool karoIsWorkZoneLast(KaroWork* work, KaroZone* zone) {
  #if NA_DEBUG
    NAListIterator it = naMakeListAccessor(&work->zones);
    naLocateListData(&it, zone);
    if(naIsListAtInitial(&it))
      karoError("Zone is not from this work");
    naClearListIterator(&it);
  #else
    NA_UNUSED(zone);
  #endif
  
  return naGetListCount(&work->zones) == 1;
}

KARO_API NABool karoEnsureWorkClosingSafe(
  KaroWork* work)
{
  NABool isUnsaved = !karoIsWorkAtSavePoint(work);
  if(isUnsaved) {
    size_t response = naPresentOptionBox(
      karoTranslate(KaroSaveDocumentQuestion),
      "",
      karoTranslate(KaroButtonSave),
      karoTranslate(KaroButtonDiscard),
      karoTranslate(KaroButtonCancel));
      
    if(response == 0) {
      return karoSaveWork(work);
    }else if(response == 1) {
      return NA_TRUE;
    } else {
      return NA_FALSE;
    }
  }
  return NA_TRUE;
}

KARO_API size_t karoGetWorkZoneCount(KaroWork* work) {
  return naGetListCount(&work->zones);
}



typedef struct ZoneSetup ZoneSetup;
struct ZoneSetup {
  NAPos center;
  double zoom;
  NARect windowPosition;
  KaroToolStatus* toolStatus;
};

typedef struct WorkSetup WorkSetup;
struct WorkSetup {
  ZoneSetup* zoneSetups;
  size_t zoneSetupCount;
};

KARO_HDEF NAJSONRuleSet* karo_registerRulesetPos(NAJSONWorker* worker) {
  NAJSONRuleSet* ruleSet = naRegisterJSONRuleSet(worker);
  naAddJSONRule(ruleSet, "x", naNewJSONRuleDouble(offsetof(NAPos, x)));
  naAddJSONRule(ruleSet, "y", naNewJSONRuleDouble(offsetof(NAPos, y)));
  return ruleSet;
}

KARO_HDEF NAJSONRuleSet* karo_registerRulesetSize(NAJSONWorker* worker) {
  NAJSONRuleSet* ruleSet = naRegisterJSONRuleSet(worker);
  naAddJSONRule(ruleSet, "width", naNewJSONRuleDouble(offsetof(NASize, width)));
  naAddJSONRule(ruleSet, "height", naNewJSONRuleDouble(offsetof(NASize, height)));
  return ruleSet;
}

KARO_HDEF NAJSONRuleSet* karo_registerRulesetRect(NAJSONWorker* worker, NAJSONRuleSet* ruleSetPos, NAJSONRuleSet* ruleSetSize) {
  NAJSONRuleSet* ruleSet = naRegisterJSONRuleSet(worker);
  naAddJSONRule(ruleSet, "pos", naNewJSONRuleObject(ruleSetPos, offsetof(NARect, pos)));
  naAddJSONRule(ruleSet, "size", naNewJSONRuleObject(ruleSetSize, offsetof(NARect, size)));
  return ruleSet;
}

KARO_HDEF NAJSONRuleSet* karo_registerRulesetWorkSetup(NAJSONWorker* worker) {
  NAJSONRuleSet* ruleSetPos = karo_registerRulesetPos(worker);
  NAJSONRuleSet* ruleSetSize = karo_registerRulesetSize(worker);
  NAJSONRuleSet* ruleSetRect = karo_registerRulesetRect(worker, ruleSetPos, ruleSetSize);
  NAJSONRuleSet* ruleSetToolStatus = karo_registerRulesetToolStatus(worker);
  
  NAJSONRuleSet* ruleSetZoneSetup = naRegisterJSONRuleSet(worker);
  naAddJSONRule(ruleSetZoneSetup, "center", naNewJSONRuleObject(ruleSetPos, offsetof(ZoneSetup, center)));
  naAddJSONRule(ruleSetZoneSetup, "zoom", naNewJSONRuleDouble(offsetof(ZoneSetup, zoom)));
  naAddJSONRule(ruleSetZoneSetup, "windowPosition", naNewJSONRuleObject(ruleSetRect, offsetof(ZoneSetup, windowPosition)));
  naAddJSONRule(ruleSetZoneSetup, "toolStatus", naNewJSONRulePointerObject(offsetof(ZoneSetup, toolStatus), 100, ruleSetToolStatus));

  NAJSONRuleSet* ruleSet = naRegisterJSONRuleSet(worker);
//  naAddJSONRule(ruleSet, "", naNewJSONRuleFixedArray(0, setupCount, sizeof(ZoneSetup), naNewJSONRuleObject(ruleSetZoneSetup, 0)));
  
  naAddJSONRule(ruleSet, "", naNewJSONRuleDynamicArray(offsetof(WorkSetup, zoneSetups), offsetof(WorkSetup, zoneSetupCount), sizeof(ZoneSetup), naNewJSONRuleObject(ruleSetZoneSetup, 0)));
  
  return ruleSet;
}

#define KARO_WINDOW_SETUP_PREFS_PREFIX "windowSetup_%s"

KARO_DEF void karoStoreWorkSideInformation(KaroWork* work) {
  WorkSetup workSetup;
  workSetup.zoneSetupCount = naGetListCount(&work->zones);
  workSetup.zoneSetups = naMalloc(sizeof(ZoneSetup) * workSetup.zoneSetupCount);

  NAListIterator it = naMakeListMutator(&work->zones);
  size_t i = 0;
  while(naIterateList(&it)) {
    KaroZone* zone = naGetListCurMutable(&it);
    workSetup.zoneSetups[i].center = karoGetZoneCenter(zone);
    workSetup.zoneSetups[i].zoom = karoGetZoneZoom(zone);
    workSetup.zoneSetups[i].windowPosition = karoGetZoneViewRect(zone);
    workSetup.zoneSetups[i].toolStatus = karoGetZoneToolStatus(zone);
    i++;
  }
  naClearListIterator(&it);

  NAJSONWorker* worker = naAllocateJSONWorker();
  karo_registerRulesetWorkSetup(worker);
  
  NABuffer* buffer = naCreateBufferWithJSON(worker, &workSetup, NA_FALSE);
  NAString* jsonString = naNewStringWithBufferExtraction(buffer, naGetBufferRange(buffer));

//  printf("%s\n", naGetStringUTF8Pointer(jsonString));
  
  NAUTF8Char* prefKey = naAllocSprintf(NA_TRUE, KARO_WINDOW_SETUP_PREFS_PREFIX,
    karoGetDocumentBaseName(karoGetWorkDocumentConst(work)));
  naSetPreferencesString(prefKey, jsonString);

  naDelete(jsonString);
  naRelease(buffer);
  
  naDeallocateJSONWorker(worker);
  naFree(workSetup.zoneSetups);
}



//OSType FileTypeCreator = 'KARO';

KARO_DEF NABool karoSaveWork(KaroWork* work) {
  if(karoIsWorkAtSavePoint(work))
    return NA_TRUE;

  KaroDocument* doc = karoGetWorkDocumentMutable(work);
  const NAUTF8Char* url = karoGetDocumentUrl(doc);
  if(!url) {
    return karoSaveWorkWithPanel(work);
  }

  karoStoreWorkSideInformation(work);

  karoSetWorkProgress(work, karoTranslate(KaroProgressSavingDocument));

  NABool writeSuccessful = NA_TRUE;

//    // Create the file with the correct file attributes but empty.
//    NSFileManager* manager = [NSFileManager defaultManager];
//    writeSuccessful = [manager createFileAtPath:[absoluteUrl path] contents:nil attributes:[NSDictionary dictionaryWithObjectsAndKeys:
//      typeName, NSFileType,
//      [NSNumber numberWithUnsignedLong:FileTypeCreator], NSFileHFSCreatorCode,
//      [NSNumber numberWithUnsignedLong:0644], NSFilePosixPermissions,
//      nil]
//    ];

  if(writeSuccessful) {
    NABuffer* fileBuf = karoCreateSerializedDocument(doc);
    naFixBufferRange(fileBuf);

    // Write the contents to the newly create file.
    NAFile* outFile = naCreateFileWritingUrl(
      url,
      NA_FILEMODE_DEFAULT);
    if(naIsFileOpen(outFile)) {
      naWriteBufferToFile(fileBuf, outFile);
    }else{
      naPresentAlertBox(NA_ALERT_BOX_ERROR, karoTranslate(KaroFileSaveErrorUrlUnusable), karoTranslate(KaroFileSaveErrorUrlUnusableExplanation));
      karoSetDocumentUrl(doc, NA_NULL);
      writeSuccessful = NA_FALSE;
    }
    naRelease(outFile);
    naRelease(fileBuf);
  }

  karoSetWorkInteractionStatus(work, KARO_INTERACTION_STATUS_WORK_READY);
  
  if(writeSuccessful) {
  naLocateListLast(&work->lastSaveState);
  karo_MarkWorkChanged(work, NA_FALSE);
  }
  
  return writeSuccessful;
}



KARO_HDEF NABool karo_SaveWorkAsCallback(
  NABool doPerform,
  const NAArray* urls,
  const void* data)
{
  #if NA_DEBUG
    if(naGetArrayCount(urls) != 1)
      naError("Only one url is allowed");
  #endif
  const NAUTF8Char* const * url = naGetArrayElementConst(urls, 0);

  if(karoGetApplicationWorkWithUrl(*url) != NA_NULL) {
    naPresentAlertBox(NA_ALERT_BOX_ERROR, karoTranslate(KaroFileSaveErrorDocAlreadyOpen), "");
    return NA_FALSE;
  }

  KaroWork* work = (KaroWork*)data;
  if(doPerform) {
    KaroDocument* doc = karoGetWorkDocumentMutable(work);
    karoSetDocumentUrl(doc, *url);
    return karoSaveWork(work);
  }
  return NA_FALSE;
}



KARO_DEF NABool karoSaveWorkWithPanel(KaroWork* work) {
  return naPresentFilePanel(
    NA_FALSE,
    karoGetDocumentBaseName(work->doc),
    "karo",
    karo_SaveWorkAsCallback,
    work);
}



uint32 karoDocErrorLocStrings[KARO_DOCERROR_COUNT] = {
  [KARO_DOCERROR_INVALID_KARO_DOC]           = KaroInvalidKaroDoc,
  [KARO_DOCERROR_INVALID_ENCODING]           = KaroInvalidEncoding,
  [KARO_DOCERROR_NEWER_VERSION]              = KaroNewerVersion,
          
  [KARO_DOCERROR_EXPECTED_TOKEN]             = KaroExpectedToken,
  [KARO_DOCERROR_UNKNOWN_GROUP]              = KaroUnknownGroup,
  [KARO_DOCERROR_NO_MORE_DATA]               = KaroNoMoreData,
  [KARO_DOCERROR_WRONG_END]                  = KaroWrongEnd,
  [KARO_DOCERROR_UNEXPECTED_KEY]             = KaroUnexpectedKey,

  [KARO_DOCERROR_UNREAD_CONTENTS]            = KaroUnreadContents,

  [KARO_DOCERROR_NO_PAGE_TABLE]              = KaroNoPageTable,
  [KARO_DOCERROR_NO_PAGES_FOUND]             = KaroNoPageTable,
  [KARO_DOCERROR_VERSION_ONLY_1ST_PAGE_READ] = KaroOnlyFirstPageRead,
  [KARO_DOCERROR_INVALID_PAGE_SIZE]          = KaroInvalidPageSize,
  [KARO_DOCERROR_PAGESIZE_MUST_BE_LESS_127]  = KaroPageSizeMustBeLess127,
  [KARO_DOCERROR_INVALID_BLOCK_COUNT]        = KaroInvalidBlockCount,
  [KARO_DOCERROR_ONLY_SINGLE_BLOCK_READ]     = KaroOnlySingleBlockRead,
  [KARO_DOCERROR_INVALID_BLOCK_OFFSET]       = KaroInvalidBlockOffset,
  [KARO_DOCERROR_INVALID_BLOCK_SIZE]         = KaroInvalidBlockSize,
  [KARO_DOCERROR_ERASED_INVALID_CONTENTS]    = KaroErasedInvalidContents,
  [KARO_DOCERROR_NO_DATA]                    = KaroNoData,
};


KARO_DEF NABool karoOpenWork(const NAUTF8Char* url) {

  KaroWork* existingWork = karoGetApplicationWorkWithUrl(url);
  if(existingWork) {
    karoPresentWork(existingWork, karoGetApplicationUIManager());
    return NA_TRUE;
  }

  KaroWork* work = karoSpawnApplicationWork();
  KaroDocument* doc = karoGetWorkDocumentMutable(work);
  karoSetDocumentUrl(doc, url);
  karoSetWorkProgress(work, karoTranslate(KaroProgressOpeningDocument));



  // /////////////////
  // Read the window setup
  NAJSONWorker* worker = naAllocateJSONWorker();
  karo_registerRulesetWorkSetup(worker);
   
  NAUTF8Char* prefKey = naAllocSprintf(NA_TRUE, KARO_WINDOW_SETUP_PREFS_PREFIX,
    karoGetDocumentBaseName(doc));
  NAString* jsonString = naNewPreferencesString(prefKey);
//  printf("%s\n", naGetStringUTF8Pointer(jsonString));

  if(naIsStringEmpty(jsonString)) {
    // Spawn a default zone.
    karoSpawnWorkZone(work, karoGetApplicationUIManager());
  }else{
    // Load the zones from the stored json content.
    WorkSetup workSetup;
    naParseJSONBuffer(worker, &workSetup, naGetStringUTF8Pointer(jsonString), naGetStringByteSize(jsonString) + 1);

    for(size_t i = 0; i < workSetup.zoneSetupCount; ++i) {
      KaroZone* zone = karoSpawnWorkZone(work, karoGetApplicationUIManager());
      karoSetZoneCenter(zone, workSetup.zoneSetups[i].center);
      karoSetZoneZoom(zone, workSetup.zoneSetups[i].zoom);
      karoSetZoneViewRect(zone, workSetup.zoneSetups[i].windowPosition);
      karoSetZoneToolStatus(zone, workSetup.zoneSetups[i].toolStatus);

      naFree(workSetup.zoneSetups[i].toolStatus);
    }
    
    naFree(workSetup.zoneSetups);
  }
  naDelete(jsonString);
  naDeallocateJSONWorker(worker);


  
  // /////////////////
  // Read the document.
  
  NAList errorList;
  NABool fatal = NA_FALSE;
  naInitList(&errorList);
  
  NABuffer* fileBuf = naCreateBufferWithInputUrl(url);
  
  if(naIsBufferEmpty(fileBuf)) {
    // This is a quick fix. The buffer should take care of empty files himself.
    naPresentAlertBox(
      NA_ALERT_BOX_WARNING,
      karoTranslate(KaroFileOpeningErrors),
      "");
    fatal = NA_TRUE;
  }else{
    karoDeserializeDocument(doc, fileBuf, &errorList);
    
    // Handling all errors or warnings which had occured during reading.
    if(!(naIsListEmpty(&errorList))) {
      NAString* errorString = naNewString();
      
      NAListIterator iter = naMakeListAccessor(&errorList);
      while(naIterateList(&iter)) {
        const KaroDocumentError* error = naGetListCurConst(&iter);
        fatal |= karoIsDocumentErrorFatal(error);

        const NAUTF8Char* errorformatstr = karoTranslate(karoDocErrorLocStrings[karoGetDocumentErrorMessage(error)]);
        size_t lineNum = karoGetDocumentErrorLineNum(error);
        if(karoGetDocumentErrorArgument(error)) {
          NAString* errorstr = naNewStringWithFormat(errorformatstr, naGetStringUTF8Pointer(karoGetDocumentErrorArgument(error)));
          naAppendStringFormat(errorString, "Line %u: %s\n", (size_t)lineNum, naGetStringUTF8Pointer(errorstr));
          naDelete(errorstr);
        }else{
          naAppendStringFormat(errorString, "Line %u: %s\n", (size_t)lineNum, errorformatstr);
        }
      }
      naClearListIterator(&iter);

      naPresentAlertBox(
        NA_ALERT_BOX_WARNING,
        karoTranslate(KaroFileOpeningErrors),
        naGetStringUTF8Pointer(errorString));

      naDelete(errorString);
    }
  }

  naClearList(&errorList, (NAMutator)naDeallocDocumentError);
  naRelease(fileBuf);
  
  if(fatal) {
    
      karoCloseApplicationWork(work);
  
      return NA_FALSE;

  }else{

    karoRebuildWorkSymbolImages(work);

    naPublish(
      work,
      karoGetWorkTopic(),
      contentChanged,
      NA_NULL);

    karoSetWorkInteractionStatus(work, KARO_INTERACTION_STATUS_WORK_READY);
    karoSetUIManagerCurZone(karoGetApplicationUIManager(), naGetListFirstMutable(&work->zones));

    return NA_TRUE;
  }
}





KARO_HDEF NABool karo_OpenWorkCallback(
  NABool doPerform,
  const NAArray* urls,
  const void* data)
{
  NA_UNUSED(data);
  if(doPerform) {
    NABool retValue = NA_TRUE;
    NAArrayIterator it = naMakeArrayAccessor(urls);
    while(naIterateArray(&it, 1)) {
      const NAUTF8Char* const * url = naGetArrayCurConst(&it);
      retValue &= karoOpenWork(*url);
    }
    naClearArrayIterator(&it);
    return retValue;
  }
  return NA_FALSE;
}



KARO_DEF NABool karoOpenWorkWithPanel() {
  return naPresentFilePanel(
    NA_TRUE,
    "",
    "",
    karo_OpenWorkCallback,
    NA_NULL);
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
