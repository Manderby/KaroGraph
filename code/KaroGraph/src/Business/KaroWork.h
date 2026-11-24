
#ifndef KARO_WORK_INCLUDED
#define KARO_WORK_INCLUDED

#include "../Application/KaroCommon.h"

#include "NAMath/NACoord.h"
#include "NAUtility/NAString.h"

#include "../Presentation/KaroColorIds.h"

KARO_PROTOTYPE(NAImageSet);
KARO_PROTOTYPE(KaroCanvas);
KARO_PROTOTYPE(KaroCellData);
KARO_PROTOTYPE(KaroCommand);
KARO_PROTOTYPE(KaroDocument);
KARO_PROTOTYPE(KaroElement);
KARO_PROTOTYPE(KaroExporter);
KARO_PROTOTYPE(KaroLayer);
KARO_PROTOTYPE(KaroModalInfo);
KARO_PROTOTYPE(KaroSubLayer);
KARO_PROTOTYPE(KaroSymbol);
KARO_PROTOTYPE(KaroWorkManager);
KARO_PROTOTYPE(KaroUIManager);
KARO_PROTOTYPE(KaroZone);


typedef enum {
  contentChanged,
  actionPositionsChanged,
  undoStackChanged,
  WORK_SIGNALS_COUNT
} KaroWorkSignal;

size_t karoGetWorkTopic(void);



typedef struct KaroWork KaroWork;

// Takes ownership of baseName
KaroWork* karoAllocWork(const NAUTF8Char* baseName);
void karoDeallocWork(KaroWork* work);

void karoSetWorkInteractionStatus(KaroWork* work, KaroInteractionStatus status);
void karoSetWorkmodalInfoProgress(KaroWork* work, const NAString* infoText);
void karoSetWorkProgress(KaroWork* work, const NAUTF8Char* infoText);

KARO_API const KaroDocument* karoGetWorkDocumentConst(const KaroWork* work);
KARO_API KaroDocument* karoGetWorkDocumentMutable(KaroWork* work);
KARO_API const KaroLayer* karoGetWorkLayerConst(const KaroWork* work);
KARO_API KaroLayer* karoGetWorkLayerMutable(KaroWork* work);
KARO_API const KaroLayer* karoGetWorkSelectionConst(const KaroWork* work);
KARO_API KaroLayer* karoGetWorkSelectionMutable(KaroWork* work);
KARO_API const KaroModalInfo* karoGetWorkModalInfo(const KaroWork* work);

NARecti64 karoGetWorkBounds(const KaroWork* work);
NASize karoGetWorkPrintableArea(const KaroWork* work);

void karoUpdateWorkSymbolImage(KaroWork* work, KaroSymbolId symbolId);
void karoRebuildWorkSymbolImages(KaroWork* work);

void karoFinishWorkToolActions(KaroWork* work);
void karoCancelWorkToolActions(KaroWork* work);

void karoCondenseWorkZoneTools(KaroWork* work);

void karoDeleteWorkSelectedContents(KaroWork* work);

NABool karoHasWorkSelection(const KaroWork* work);
NABool karoIsWorkSelectionFloating(const KaroWork* work);

KARO_API const NAImageSet* karoGetWorkSymbolImageSetConst(const KaroWork* work, KaroSymbolId id);
KARO_API const NAImageSet* karoGetWorkSymbolImageSetSelectedConst(const KaroWork* work, KaroSymbolId id);
KARO_API const NAImageSet* karoGetWorkSymbolImageSetMediumConst(const KaroWork* work, KaroSymbolId id);
KARO_API const NAImageSet* karoGetWorkSymbolImageSetMediumSelectedConst(const KaroWork* work, KaroSymbolId id);

void karoCommitWorkChanges(KaroWork* work);
void karoDiscardWorkChanges(KaroWork* work);

void karoSelectWorkInRect(KaroWork* work, NARect rect, NABool recursive);
void karoDeselectWorkInRect(KaroWork* work, NARect rect, NABool recursive);
void karoMakeWorkSelectionFloating(KaroWork* work, NABool keepOld);
void karoDragWorkFloatingSelectionAbsoluteByShift(KaroWork* work, NAPos shift);
void karoDragWorkFloatingSelectionRelativeByShift(KaroWork* work, NAPosi32 shift);
void karoClearWorkSelection(KaroWork* work);

void karoSetWorkLastActionPos(KaroWork* work, NAPos pos);

void karoSetWorkCellData(KaroWork* work, KaroCellData data, NAPos startPos, NAPos endPos, NAPos anchorpos, NABool large);
void karoSetWorkArrow(KaroWork* work, KaroElement* closeelem, NAPos pos, NAPos end, KaroArrowHead defaultArrowHead);
void karoEraseWorkIn(KaroWork* work, NARect rect);
void karoPaintWorkIn(KaroWork* work, NARect rect, KaroLineThickness thickness, KaroColorId colorId, NABool paintthickness);

void karoSetWorkLine(KaroWork* work, NAPos start, NAPos end, KaroArrowHead startArrow, KaroArrowHead endArrow, KaroElement* startelem, KaroElement* endelem, KaroLineThickness thickness, KaroColorId color, NABool round);
//void karoSetWorkCurve(KaroWork* work, NAPos start, NAPos end, NABool startArrow, NABool endArrow, KaroElement* startelem, KaroElement* endelem, KaroLineThickness thickness, KaroColorId color);
void karoSetWorkRectangle(KaroWork* work, NARect rect, NABool filled, NABool rounded, KaroLineThickness thickness, KaroColorId color);
void karoSetWorkDiamond(KaroWork* work, NAPos start, NAPos end, NABool filled, NABool squared, KaroLineThickness thickness, KaroColorId color);
void karoSetWorkHexagon(KaroWork* work, NAPos start, NAPos end, NABool filled, NABool squared, KaroLineThickness thickness, KaroColorId color);

void karoInceptWorkSubLayer(KaroWork* work, KaroSubLayer* subLayer);

void karoCommitWorkCommand(KaroWork* work, KaroCommand* command);
void karoPerformWorkUndo(KaroWork* work);
void karoPerformWorkRedo(KaroWork* work);

NABool karoHasWorkUndoItems(const KaroWork* work);
NABool karoHasWorkRedoItems(const KaroWork* work);
KARO_API NABool karoIsWorkAtSavePoint(const KaroWork* work);

KARO_API KaroPagination karoGetWorkExportPagination(const KaroWork* work);
KARO_API void karoSetWorkCanvasTemporary(const KaroWork* work, KaroCanvas* canvas);
KARO_API void karoSetWorkExporterTemporary(const KaroWork* work, KaroExporter* exporter);

KARO_API KaroZone* karoSpawnWorkZone(
  KaroWork* work,
  KaroUIManager* uiManager);
KARO_API void karoCloseWorkZone(
  KaroWork* work,
  KaroZone* zone,
  KaroWorkManager* workManager,
  KaroUIManager* uiManager);
KARO_API void karoPresentWork(
  KaroWork* work,
  KaroUIManager* uiManager);
KARO_API NABool karoIsWorkZoneLast(
  KaroWork* work,
  KaroZone* zone);
KARO_API NABool karoEnsureWorkClosingSafe(
  KaroWork* work);
KARO_API size_t karoGetWorkZoneCount(
  KaroWork* work);

KARO_API NABool karoSaveWork(KaroWork* work);
KARO_API NABool karoSaveWorkWithPanel(KaroWork* work);
KARO_API NABool karoOpenWork(const NAUTF8Char* url);
KARO_API NABool karoOpenWorkWithPanel();

#endif // KARO_WORK_INCLUDED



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
