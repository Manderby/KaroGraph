
#include "KaroCanvasController.h"

#include "NAApp/NAApp.h"
#include "NAUtility/NANotifier.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroCommand.h"
#include "../../Application/KaroMath.h"
#include "../../Application/KaroModalInfo.h"
#include "../../Application/KaroPreferences.h"
#include "../../Application/KaroTranslator.h"
#include "../../Business/Zone/KaroZone.h"
#include "../../Business/KaroCanvas.h"
#include "../../Business/KaroDocument.h"
#include "../../Business/KaroExporter.h"
#include "../../Business/KaroWork.h"
#include "../../Data/Assets/KaroAsset.h"
#include "../KaroUIManager.h"
#include "../KaroUIMetrics.h"



struct KaroCanvasController{
  KaroZone* zone;

  // UI elements:

  NASpace* space;

  NASpace* headerSpace;
  NASpace* backgroundSpace1;
  NASpace* backgroundSpace2;
  NASpace* backgroundSpace3;
  NASpace* backgroundSpace4;
  NASpace* footerSpace;
  
  NALabel* titleLabel;

  NALabel* gridTypeTitleLabel;
  
  NALabel* portraitLabel;
  NAButton* portraitRectanglesButton;
  NAButton* portraitCombsButton;
  NAButton* portraitTrianglesButton;
  NAButton* portraitDotsButton;
  NAButton* portraitCheckersButton;

  NALabel* squareLabel;
  NAButton* squareRectanglesButton;
  NAButton* squareDiamondsButton;
  NAButton* squareDotsButton;
  NAButton* squareCheckersButton;

  NALabel* landscapeLabel;
  NAButton* landscapeRectanglesButton;
  NAButton* landscapeCombsButton;
  NAButton* landscapeTrianglesButton;
  NAButton* landscapeDotsButton;
  NAButton* landscapeCheckersButton;

  NALabel* subDivisionsTitleLabel;
  NACheckBox* showSubDivisionsCheckBox;
  NASlider* subDivisionsSlider;
  NALabel* subDivisionsLabel;

  NALabel* gridSpacingTitleLabel;
  NASlider* gridSpacingSlider;
  NATextField* gridSpacingTextField;
  NASelect* gridSpacingSelect;
  NAMenuItem* gridSpacingUnitPt;
  NAMenuItem* gridSpacingUnitmm;
  NAMenuItem* gridSpacingUnitMil;

  NALabel* gridLinesWidthTitleLabel;
  NASlider* gridLinesWidthSlider;
  NATextField* gridLinesWidthTextField;
  NASelect* gridLinesWidthSelect;
  NAMenuItem* gridLinesWidthUnitPt;
  NAMenuItem* gridLinesWidthUnitmm;
  NAMenuItem* gridLinesWidthUnitMil;

  NALabel* pagesTitleLabel;
  NACheckBox* showPageBoundariesCheckBox;
  NAButton* pageLayoutButton;

  NAButton* doneButton;
};



KARO_HDEF void karo_UpdateCanvasControllerWithMessage(NAMessage message) {
  karoUpdateCanvasController(message.reciever);
}



KARO_HDEF void karo_PressCanvasStateButton(NAReaction reaction) {
  KaroCanvasController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  KaroDocument* doc = karoGetWorkDocumentMutable(work);
  const KaroCanvas* oldCanvas = karoGetDocumentCanvas(doc);
  KaroCanvas* newCanvas = karoNewCanvasWithCanvas(oldCanvas);

  NABool didChange = NA_FALSE;

  // Portrait
  if(reaction.uiElement == con->portraitRectanglesButton) {
    didChange |= karoSetCanvasAspect(newCanvas, KARO_RASTER_ASPECT_PORTRAIT);
    didChange |= karoSetCanvasGridType(newCanvas, KARO_GRID_TYPE_RECTANGLES);
  }else if(reaction.uiElement == con->portraitCombsButton) {
    didChange |= karoSetCanvasAspect(newCanvas, KARO_RASTER_ASPECT_PORTRAIT);
    didChange |= karoSetCanvasGridType(newCanvas, KARO_GRID_TYPE_COMBS);
  }else if(reaction.uiElement == con->portraitTrianglesButton) {
    didChange |= karoSetCanvasAspect(newCanvas, KARO_RASTER_ASPECT_PORTRAIT);
    didChange |= karoSetCanvasGridType(newCanvas, KARO_GRID_TYPE_TRIANGLES);
  }else if(reaction.uiElement == con->portraitDotsButton) {
    didChange |= karoSetCanvasAspect(newCanvas, KARO_RASTER_ASPECT_PORTRAIT);
    didChange |= karoSetCanvasGridType(newCanvas, KARO_GRID_TYPE_DOTS);
  }else if(reaction.uiElement == con->portraitCheckersButton) {
    didChange |= karoSetCanvasAspect(newCanvas, KARO_RASTER_ASPECT_PORTRAIT);
    didChange |= karoSetCanvasGridType(newCanvas, KARO_GRID_TYPE_CHECKERS);
  }else if(reaction.uiElement == con->squareRectanglesButton) {
    didChange |= karoSetCanvasAspect(newCanvas, KARO_RASTER_ASPECT_SQUARE);
    didChange |= karoSetCanvasGridType(newCanvas, KARO_GRID_TYPE_RECTANGLES);
  
  // Square
  }else if(reaction.uiElement == con->squareDiamondsButton) {
    didChange |= karoSetCanvasAspect(newCanvas, KARO_RASTER_ASPECT_SQUARE);
    didChange |= karoSetCanvasGridType(newCanvas, KARO_GRID_TYPE_DIAMONDS);
  }else if(reaction.uiElement == con->squareDotsButton) {
    didChange |= karoSetCanvasAspect(newCanvas, KARO_RASTER_ASPECT_SQUARE);
    didChange |= karoSetCanvasGridType(newCanvas, KARO_GRID_TYPE_DOTS);
  }else if(reaction.uiElement == con->squareCheckersButton) {
    didChange |= karoSetCanvasAspect(newCanvas, KARO_RASTER_ASPECT_SQUARE);
    didChange |= karoSetCanvasGridType(newCanvas, KARO_GRID_TYPE_CHECKERS);
  
  // Landscape
  }else if(reaction.uiElement == con->landscapeRectanglesButton) {
    didChange |= karoSetCanvasAspect(newCanvas, KARO_RASTER_ASPECT_LANDSCAPE);
    didChange |= karoSetCanvasGridType(newCanvas, KARO_GRID_TYPE_RECTANGLES);
  }else if(reaction.uiElement == con->landscapeCombsButton) {
    didChange |= karoSetCanvasAspect(newCanvas, KARO_RASTER_ASPECT_LANDSCAPE);
    didChange |= karoSetCanvasGridType(newCanvas, KARO_GRID_TYPE_COMBS);
  }else if(reaction.uiElement == con->landscapeTrianglesButton) {
    didChange |= karoSetCanvasAspect(newCanvas, KARO_RASTER_ASPECT_LANDSCAPE);
    didChange |= karoSetCanvasGridType(newCanvas, KARO_GRID_TYPE_TRIANGLES);
  }else if(reaction.uiElement == con->landscapeDotsButton) {
    didChange |= karoSetCanvasAspect(newCanvas, KARO_RASTER_ASPECT_LANDSCAPE);
    didChange |= karoSetCanvasGridType(newCanvas, KARO_GRID_TYPE_DOTS);
  }else if(reaction.uiElement == con->landscapeCheckersButton) {
    didChange |= karoSetCanvasAspect(newCanvas, KARO_RASTER_ASPECT_LANDSCAPE);
    didChange |= karoSetCanvasGridType(newCanvas, KARO_GRID_TYPE_CHECKERS);
  }
  
  if(didChange) {
    karoCommitWorkCommand(work, karoNewSetCanvasCmd(doc, newCanvas));
  }else{
    karoUpdateCanvasController(con);
  }
}



KARO_HDEF void karo_PressCanvasDoneButton(NAReaction reaction) {
  KaroCanvasController* con = reaction.controller;
  if(!con->zone) {return;}

  NABool autoClose = karoGetPrefsAutoCloseTools();
  karoSetZoneInteractionStatus(con->zone, autoClose ? KARO_INTERACTION_STATUS_CONDENSED : KARO_INTERACTION_STATUS_EXPANDED);
  karoAscendZoneWindow(con->zone);
}



KARO_HDEF void karo_ChangeFlag(NAReaction reaction) {
  KaroCanvasController* con = reaction.controller;
  if(!con->zone) {return;}
  
  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  KaroDocument* doc = karoGetWorkDocumentMutable(work);
  KaroCanvas* newCanvas = karoNewCanvasWithCanvas(karoGetDocumentCanvas(doc));

  if(reaction.uiElement == con->showSubDivisionsCheckBox) {
    karoSetCanvasGridSubdivisionsVisible(
      newCanvas,
      naGetCheckBoxState(con->showSubDivisionsCheckBox));
    karoCommitWorkCommand(work, karoNewSetCanvasCmd(doc, newCanvas));
  }else if(reaction.uiElement == con->showPageBoundariesCheckBox) {
    karoSetCanvasPageBoundariesVisible(
      newCanvas,
      naGetCheckBoxState(con->showPageBoundariesCheckBox));
    karoCommitWorkCommand(work, karoNewSetCanvasCmd(doc, newCanvas));
  }
}



KARO_HDEF void karo_ChangeSubdivisionsTemporary(NAReaction reaction) {
  KaroCanvasController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  const KaroCanvas* oldCanvas = karoGetDocumentCanvas(karoGetWorkDocumentConst(work));
  
  size_t value = (size_t)naGetDoubleInteger(naRound(naGetSliderValue(con->subDivisionsSlider)));
  
  KaroCanvas* tempCanvas = karoNewCanvasWithCanvas(oldCanvas);
  karoSetCanvasGridSubDivisionsCount(tempCanvas, value);
  karoSetWorkCanvasTemporary(work, tempCanvas);
  
  // The slider does not trigger the main loop. Therefore, the notifier must
  // run manually.
  naRunNotifier();
}



KARO_DEF void karo_ChangeSubdivisionsFinished(NAReaction reaction) {
  KaroCanvasController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  KaroDocument* doc = karoGetWorkDocumentMutable(work);
  const KaroCanvas* oldCanvas = karoGetDocumentCanvas(doc);
  
  size_t value = (size_t)naGetDoubleInteger(naRound(naGetSliderValue(con->subDivisionsSlider)));
  size_t oldValue = (size_t)naGetDoubleInteger(naRound(naGetSliderStaticValue(con->subDivisionsSlider)));

  if(oldValue != value) {
    // Reset the temp value from before.
    KaroCanvas* tempCanvas = karoNewCanvasWithCanvas(oldCanvas);
    karoSetCanvasGridSubDivisionsCount(tempCanvas, oldValue);
    karoSetWorkCanvasTemporary(work, tempCanvas);
    // Then, set the real new value.
    KaroCanvas* newCanvas = karoNewCanvasWithCanvas(tempCanvas);
    karoSetCanvasGridSubDivisionsCount(newCanvas, value);
    karoCommitWorkCommand(work, karoNewSetCanvasCmd(doc, newCanvas));
  }
}




KARO_DEF void karoPressPageLayout(NAReaction reaction) {
  NA_UNUSED(reaction);
  karoOpenPageLayout();
}


KARO_HDEF void karo_ChangeGridSpacingTemporary(NAReaction reaction) {
  KaroCanvasController* con = reaction.controller;
  if(!con->zone) {return;}
  
  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  const KaroCanvas* oldCanvas = karoGetDocumentCanvas(karoGetWorkDocumentConst(work));
  KaroLengthUnit unit = karoGetCanvasGridSpacingUnit(oldCanvas);

  double value = karoUnitToPt(naGetSliderValue(con->gridSpacingSlider), unit) * .5;
  
  KaroCanvas* tempCanvas = karoNewCanvasWithCanvas(oldCanvas);
  karoSetCanvasGridSpacing(tempCanvas, value);
  karoSetWorkCanvasTemporary(work, tempCanvas);
  
  // The slider does not trigger the main loop. Therefore, the notifier must
  // run manually.
  naRunNotifier();
}



KARO_HDEF void karo_ChangeGridSpacingFinished(NAReaction reaction) {
  KaroCanvasController* con = reaction.controller;
  if(!con->zone) {return;}
  
  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  KaroDocument* doc = karoGetWorkDocumentMutable(work);
  const KaroCanvas* oldCanvas = karoGetDocumentCanvas(doc);
  KaroLengthUnit unit = karoGetCanvasGridSpacingUnit(oldCanvas);

  double value = karoUnitToPt(naGetSliderValue(con->gridSpacingSlider), unit) * .5;
  double oldValue = karoUnitToPt(naGetSliderStaticValue(con->gridSpacingSlider), unit) * .5;
  
  if(oldValue != value) {
    // Reset the temp value from before.
    KaroCanvas* tempCanvas = karoNewCanvasWithCanvas(oldCanvas);
    karoSetCanvasGridSpacing(tempCanvas, oldValue);
    karoSetWorkCanvasTemporary(work, tempCanvas);
    // Then, set the real new value.
    KaroCanvas* newCanvas = karoNewCanvasWithCanvas(tempCanvas);
    karoSetCanvasGridSpacing(newCanvas, value);
    karoCommitWorkCommand(work, karoNewSetCanvasCmd(doc, newCanvas));
  }
}



KARO_HDEF void karo_ChangeGridSpacingTextField(NAReaction reaction) {
  KaroCanvasController* con = reaction.controller;
  if(!con->zone) {return;}
  
  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  KaroDocument* doc = karoGetWorkDocumentMutable(work);
  const KaroCanvas* oldCanvas = karoGetDocumentCanvas(doc);
  KaroLengthUnit unit = karoGetCanvasGridSpacingUnit(oldCanvas);

  NAString* valueString = naNewStringWithTextFieldText(con->gridSpacingTextField);
  double value = atof(naGetStringUTF8Pointer(valueString));
  if(value < .01) {value = .01;}
  naDelete(valueString);
  value = karoUnitToPt(value, unit) * .5;
  
  if(karoGetCanvasGridSpacing(oldCanvas) != value) {
    KaroCanvas* newCanvas = karoNewCanvasWithCanvas(oldCanvas);
    karoSetCanvasGridSpacing(newCanvas, value);
    karoCommitWorkCommand(work, karoNewSetCanvasCmd(doc, newCanvas));
  }
}



KARO_HDEF void karo_GridSpacingUnitSelected(NAReaction reaction) {
  KaroCanvasController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  KaroDocument* doc = karoGetWorkDocumentMutable(work);
  const KaroCanvas* oldCanvas = karoGetDocumentCanvas(doc);

  KaroLengthUnit unit;
  if(reaction.uiElement == con->gridSpacingUnitPt) {
    unit = KARO_LENGTH_UNIT_POINT;
  }else if(reaction.uiElement == con->gridSpacingUnitmm) {
    unit = KARO_LENGTH_UNIT_MM;
  }else if(reaction.uiElement == con->gridSpacingUnitMil) {
    unit = KARO_LENGTH_UNIT_MIL;
  }else{
    unit = KARO_LENGTH_UNIT_POINT;
  }
  
  if(karoGetCanvasGridSpacingUnit(oldCanvas) != unit) {
    KaroCanvas* newCanvas = karoNewCanvasWithCanvas(oldCanvas);
    karoSetCanvasGridSpacingUnit(newCanvas, unit);
    karoCommitWorkCommand(work, karoNewSetCanvasCmd(doc, newCanvas));
  }
}



KARO_HDEF void karo_ChangeGridLinesWidthTemporary(NAReaction reaction) {
  KaroCanvasController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  const KaroCanvas* oldCanvas = karoGetDocumentCanvas(karoGetWorkDocumentConst(work));
  KaroLengthUnit unit = karoGetCanvasGridLinesWidthUnit(oldCanvas);
  
  double value = karoUnitToPt(naGetSliderValue(con->gridLinesWidthSlider), unit);
  
  KaroCanvas* tempCanvas = karoNewCanvasWithCanvas(oldCanvas);
  karoSetCanvasGridLinesWidth(tempCanvas, value);
  karoSetWorkCanvasTemporary(work, tempCanvas);

  // The slider does not trigger the main loop. Therefore, the notifier must
  // run manually.
  naRunNotifier();
}



KARO_HDEF void karo_ChangeGridLinesWidthFinished(NAReaction reaction) {
  KaroCanvasController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  KaroDocument* doc = karoGetWorkDocumentMutable(work);
  const KaroCanvas* oldCanvas = karoGetDocumentCanvas(doc);
  KaroLengthUnit unit = karoGetCanvasGridLinesWidthUnit(oldCanvas);

  double value = karoUnitToPt(naGetSliderValue(con->gridLinesWidthSlider), unit);
  double oldValue = karoUnitToPt(naGetSliderStaticValue(con->gridLinesWidthSlider), unit);
  
  if(oldValue != value) {
    // Reset the temp value from before.
    KaroCanvas* tempCanvas = karoNewCanvasWithCanvas(oldCanvas);
    karoSetCanvasGridLinesWidth(tempCanvas, oldValue);
    karoSetWorkCanvasTemporary(work, tempCanvas);
    // Then, set the real new value.
    KaroCanvas* newCanvas = karoNewCanvasWithCanvas(tempCanvas);
    karoSetCanvasGridLinesWidth(newCanvas, value);
    karoCommitWorkCommand(work, karoNewSetCanvasCmd(doc, newCanvas));
  }
}



KARO_HDEF void karo_ChangeGridLinesWidthTextField(NAReaction reaction) {
  KaroCanvasController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  KaroDocument* doc = karoGetWorkDocumentMutable(work);
  const KaroCanvas* oldCanvas = karoGetDocumentCanvas(doc);
  KaroLengthUnit unit = karoGetCanvasGridLinesWidthUnit(oldCanvas);

  NAString* valueString = naNewStringWithTextFieldText(con->gridLinesWidthTextField);
  double value = atof(naGetStringUTF8Pointer(valueString));
  if(value < .01) {value = .01;}
  naDelete(valueString);
  value = karoUnitToPt(value, unit);
  
  if(karoGetCanvasGridLinesWidth(oldCanvas) != value) {
    KaroCanvas* newCanvas = karoNewCanvasWithCanvas(oldCanvas);
    karoSetCanvasGridLinesWidth(newCanvas, value);
    karoCommitWorkCommand(work, karoNewSetCanvasCmd(doc, newCanvas));
  }
}



KARO_HDEF void karo_GridLinesWidthUnitSelected(NAReaction reaction) {
  KaroCanvasController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  KaroDocument* doc = karoGetWorkDocumentMutable(work);
  const KaroCanvas* oldCanvas = karoGetDocumentCanvas(doc);

  KaroLengthUnit unit;
  if(reaction.uiElement == con->gridLinesWidthUnitPt) {
    unit = KARO_LENGTH_UNIT_POINT;
  }else if(reaction.uiElement == con->gridLinesWidthUnitmm) {
    unit = KARO_LENGTH_UNIT_MM;
  }else if(reaction.uiElement == con->gridLinesWidthUnitMil) {
    unit = KARO_LENGTH_UNIT_MIL;
  }else{
    unit = KARO_LENGTH_UNIT_POINT;
  }
  
  if(karoGetCanvasGridLinesWidthUnit(oldCanvas) != unit) {
    KaroCanvas* newCanvas = karoNewCanvasWithCanvas(oldCanvas);
    karoSetCanvasGridLinesWidthUnit(newCanvas, unit);
    karoCommitWorkCommand(work, karoNewSetCanvasCmd(doc, newCanvas));
  }
}


static KARO_HDEF void karo_AddLayoutCanvasButton(NAButton* button, double margin) {
  naAddLayoutElement(button, margin, KARO_TOOLS_BUTTON_BASE);
  naSetLayoutElementContentSize(KARO_TOOLS_BUTTON_BASE, KARO_TOOLS_BUTTON_BASE);
}

static KARO_HDEF void karo_ReshapeCanvasController(
  KaroCanvasController* con)
{
  double leftColumnWidth = karoGetUIMetricColumnWidth(7);
  double lineHeight = karoGetUIMetricLineHeightExtended();
  double interMargin = karoGetUIMetricInterMargin();
  double interElemMargin = karoGetUIMetricInterElemMargin();
  NABorder2D titlePadding = karoGetUIMetricTitlePadding();
  NABorder2D sectionPadding = karoGetUIMetricSectionPadding();
  NABorder2D zeroPadding = karoGetUIMetricZeroPadding();
  double buttonWidth = karoGetUIMetricDefaultButtonWidth();

  double smallLabelWidth = karoGetUIMetricColumnWidth(6);
  double sliderWidth = karoGetUIMetricColumnWidth(10);
  double elementWidth = karoGetUIMetricColumnWidth(4);
  double fullWidth = karoGetUIMetricColumnWidth(14);

  double pixelReduction = 1;
  double buttonMargin = karoGetBaseButtonMargin() - pixelReduction;

//  naDebugUIElementLayout(con->space);

  naBeginLayout(con->space, zeroPadding);
  
    naAddLayoutSection(KARO_TOOLS_BUTTON_BASE, titlePadding);
      naSetLayoutSectionSpace(con->headerSpace);
      naAddLayoutElement(con->titleLabel, 0, NA_LAYOUT_GROW);
      
    naAddLayoutSection(NA_LAYOUT_MIN, sectionPadding);
      naSetLayoutSectionSpace(con->backgroundSpace1);
      naAddLayoutElement(con->gridTypeTitleLabel, 0, leftColumnWidth);
      naBeginSubLayout(NA_NULL, zeroPadding, interMargin, NA_LAYOUT_GROW);
        naAddLayoutSection(NA_LAYOUT_MIN, zeroPadding);
          karo_AddLayoutCanvasButton(con->portraitRectanglesButton, 0.);
          karo_AddLayoutCanvasButton(con->portraitCombsButton,      buttonMargin);
          karo_AddLayoutCanvasButton(con->portraitTrianglesButton,  buttonMargin);
          karo_AddLayoutCanvasButton(con->portraitDotsButton,       buttonMargin);
          karo_AddLayoutCanvasButton(con->portraitCheckersButton,   buttonMargin);
        naAddLayoutSection(NA_LAYOUT_MIN, zeroPadding);
          karo_AddLayoutCanvasButton(con->squareRectanglesButton, 0.);
          karo_AddLayoutCanvasButton(con->squareDiamondsButton,   buttonMargin);
          karo_AddLayoutCanvasButton(NA_NULL,                     buttonMargin);
          karo_AddLayoutCanvasButton(con->squareDotsButton,       buttonMargin);
          karo_AddLayoutCanvasButton(con->squareCheckersButton,   buttonMargin);
        naAddLayoutSection(NA_LAYOUT_MIN, zeroPadding);
          karo_AddLayoutCanvasButton(con->landscapeRectanglesButton, 0.);
          karo_AddLayoutCanvasButton(con->landscapeCombsButton,      buttonMargin);
          karo_AddLayoutCanvasButton(con->landscapeTrianglesButton,  buttonMargin);
          karo_AddLayoutCanvasButton(con->landscapeDotsButton,       buttonMargin);
          karo_AddLayoutCanvasButton(con->landscapeCheckersButton,   buttonMargin);
      naEndLayout();
      naBeginSubLayout(NA_NULL, zeroPadding, 0, NA_LAYOUT_GROW);
        naAddLayoutSection(NA_LAYOUT_GROW, zeroPadding);
          naAddLayoutElement(con->portraitLabel, interMargin, smallLabelWidth);
        naAddLayoutSection(NA_LAYOUT_GROW, zeroPadding);
          naAddLayoutElement(con->squareLabel, interMargin, smallLabelWidth);
        naAddLayoutSection(NA_LAYOUT_GROW, zeroPadding);
          naAddLayoutElement(con->landscapeLabel, interMargin, smallLabelWidth);
      naEndLayout();
      
    naAddLayoutSection(NA_LAYOUT_MIN, sectionPadding);
      naSetLayoutSectionSpace(con->backgroundSpace2);
      naAddLayoutElement(con->subDivisionsTitleLabel, 0, leftColumnWidth);
      naBeginSubLayout(NA_NULL, zeroPadding, interMargin, NA_LAYOUT_GROW);
        naAddLayoutSection(lineHeight, zeroPadding);
          naAddLayoutElement(con->showSubDivisionsCheckBox, 0, fullWidth);
        naAddLayoutSection(lineHeight, zeroPadding);
          naAddLayoutElement(con->subDivisionsSlider, 0, sliderWidth);
          naAddLayoutElement(con->subDivisionsLabel, interElemMargin, elementWidth);
      naEndLayout();
      
    naAddLayoutSection(NA_LAYOUT_MIN, sectionPadding);
      naSetLayoutSectionSpace(con->backgroundSpace3);
      naBeginSubLayout(NA_NULL, zeroPadding, 0, NA_LAYOUT_GROW);
        naAddLayoutSection(lineHeight, zeroPadding);
          naAddLayoutElement(con->gridSpacingTitleLabel, 0., leftColumnWidth);
          naAddLayoutElement(con->gridSpacingSlider, interMargin, sliderWidth);
          naAddLayoutElement(con->gridSpacingTextField, interElemMargin, elementWidth);
          naAddLayoutElement(con->gridSpacingSelect, interElemMargin, elementWidth);
        naAddLayoutSection(lineHeight, zeroPadding);
          naAddLayoutElement(con->gridLinesWidthTitleLabel, 0., leftColumnWidth);
          naAddLayoutElement(con->gridLinesWidthSlider, interMargin, sliderWidth);
          naAddLayoutElement(con->gridLinesWidthTextField, interElemMargin, elementWidth);
          naAddLayoutElement(con->gridLinesWidthSelect, interElemMargin, elementWidth);
      naEndLayout();
      
    naAddLayoutSection(NA_LAYOUT_MIN, sectionPadding);
    naSetLayoutSectionSpace(con->backgroundSpace4);
      naAddLayoutElement(con->pagesTitleLabel, 0, leftColumnWidth);
      naBeginSubLayout(NA_NULL, zeroPadding, interMargin, NA_LAYOUT_GROW);
        naAddLayoutSection(lineHeight, zeroPadding);
          naAddLayoutElement(con->showPageBoundariesCheckBox, 0, fullWidth);
        naAddLayoutSection(lineHeight, zeroPadding);
          naAddLayoutElement(con->pageLayoutButton, 0, fullWidth);
      naEndLayout();
      
    naAddLayoutSection(NA_LAYOUT_MIN, sectionPadding);
//    naSetLayoutSectionSpace(con->footerSpace);
      naAddLayoutElement(con->doneButton, 0., NA_LAYOUT_GROW);
      naSetLayoutElementContentSize(buttonWidth, NA_LAYOUT_MIN);
  naEndLayout();
}



KARO_DEF KaroCanvasController* karoAllocCanvasController() {
  KaroCanvasController* con = naAlloc(KaroCanvasController);

  con->zone = NA_NULL;

  con->space = naNewSpace();

  con->headerSpace = naNewSpace();
  naSetSpaceAlternateBackground(con->headerSpace, NA_TRUE);
  con->backgroundSpace1 = naNewSpace();
  naSetSpaceAlternateBackground(con->backgroundSpace1, NA_FALSE);
  con->backgroundSpace2 = naNewSpace();
  naSetSpaceAlternateBackground(con->backgroundSpace2, NA_TRUE);
  con->backgroundSpace3 = naNewSpace();
  naSetSpaceAlternateBackground(con->backgroundSpace3, NA_FALSE);
  con->backgroundSpace4 = naNewSpace();
  naSetSpaceAlternateBackground(con->backgroundSpace4, NA_TRUE);
  con->footerSpace = naNewSpace();
  naSetSpaceAlternateBackground(con->footerSpace, NA_FALSE);


  NAFont* titleFont = naCreateFontWithPreset(NA_FONT_KIND_TITLE, NA_FONT_SIZE_DEFAULT);

  con->titleLabel = naNewLabel(NA_NULL);
  naSetLabelFont(con->titleLabel, titleFont);
  naSetLabelTextAlignment(con->titleLabel, NA_ALIGNMENT_CENTER);
  naSetLabelSelectable(con->titleLabel, NA_FALSE);

  naRelease(titleFont);



  NAFont* smallFont = naCreateFontWithPreset(NA_FONT_KIND_SYSTEM, NA_FONT_SIZE_SMALL);

  con->gridTypeTitleLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->gridTypeTitleLabel, NA_ALIGNMENT_END);

  con->portraitLabel = naNewLabel(NA_NULL);
  naSetLabelEnabled(con->portraitLabel, NA_FALSE);
  naSetLabelFont(con->portraitLabel, smallFont);

  con->portraitRectanglesButton = naNewImageStateButton(
    karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_RECTANGLES, NA_FALSE),
    karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_RECTANGLES, NA_TRUE));
  con->portraitCombsButton = naNewImageStateButton(
    karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_COMBS, NA_FALSE),
    karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_COMBS, NA_TRUE));
  con->portraitTrianglesButton = naNewImageStateButton(
    karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_TRIANGLES, NA_FALSE),
    karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_TRIANGLES, NA_TRUE));
  con->portraitDotsButton = naNewImageStateButton(
    karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_DOTS, NA_FALSE),
    karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_DOTS, NA_TRUE));
  con->portraitCheckersButton = naNewImageStateButton(
    karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_CHECKERS, NA_FALSE),
    karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_CHECKERS, NA_TRUE));

  con->squareLabel = naNewLabel(NA_NULL);
  naSetLabelEnabled(con->squareLabel, NA_FALSE);
  naSetLabelFont(con->squareLabel, smallFont);

  con->squareRectanglesButton = naNewImageStateButton(
    karoGetGridImageSet(KARO_GRID_ASSET_SQUARE_RECTANGLES, NA_FALSE),
    karoGetGridImageSet(KARO_GRID_ASSET_SQUARE_RECTANGLES, NA_TRUE));
  con->squareDiamondsButton = naNewImageStateButton(
    karoGetGridImageSet(KARO_GRID_ASSET_SQUARE_DIAMONDS, NA_FALSE),
    karoGetGridImageSet(KARO_GRID_ASSET_SQUARE_DIAMONDS, NA_TRUE));
  con->squareDotsButton = naNewImageStateButton(
    karoGetGridImageSet(KARO_GRID_ASSET_SQUARE_DOTS, NA_FALSE),
    karoGetGridImageSet(KARO_GRID_ASSET_SQUARE_DOTS, NA_TRUE));
  con->squareCheckersButton = naNewImageStateButton(
    karoGetGridImageSet(KARO_GRID_ASSET_SQUARE_CHECKERS, NA_FALSE),
    karoGetGridImageSet(KARO_GRID_ASSET_SQUARE_CHECKERS, NA_TRUE));

  con->landscapeLabel = naNewLabel(NA_NULL);
  naSetLabelEnabled(con->landscapeLabel, NA_FALSE);
  naSetLabelFont(con->landscapeLabel, smallFont);

  con->landscapeRectanglesButton = naNewImageStateButton(
    karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_RECTANGLES, NA_FALSE),
    karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_RECTANGLES, NA_TRUE));
  con->landscapeCombsButton = naNewImageStateButton(
    karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_COMBS, NA_FALSE),
    karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_COMBS, NA_TRUE));
  con->landscapeTrianglesButton = naNewImageStateButton(
    karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_TRIANGLES, NA_FALSE),
    karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_TRIANGLES, NA_TRUE));
  con->landscapeDotsButton = naNewImageStateButton(
    karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_DOTS, NA_FALSE),
    karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_DOTS, NA_TRUE));
  con->landscapeCheckersButton = naNewImageStateButton(
    karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_CHECKERS, NA_FALSE),
    karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_CHECKERS, NA_TRUE));

  naRelease(smallFont);

  // subdivisions
  con->subDivisionsTitleLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->subDivisionsTitleLabel, NA_ALIGNMENT_END);
  con->showSubDivisionsCheckBox = naNewCheckBox(NA_NULL);
  con->subDivisionsSlider = naNewSlider();
  naSetSliderRange(
    con->subDivisionsSlider,
    KARO_GRID_SUBDIVISIONS_MIN,
    KARO_GRID_SUBDIVISIONS_MAX,
    (KARO_GRID_SUBDIVISIONS_MAX - KARO_GRID_SUBDIVISIONS_MIN) + 1);
  con->subDivisionsLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->subDivisionsLabel, NA_ALIGNMENT_BEGIN);

  // grid spacing
  con->gridSpacingTitleLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->gridSpacingTitleLabel, NA_ALIGNMENT_END);
  con->gridSpacingSlider = naNewSlider();
  con->gridSpacingTextField = naNewTextField();
  naSetTextFieldTextAlignment(con->gridSpacingTextField, NA_ALIGNMENT_END);
  con->gridSpacingSelect = naNewSelect();
  con->gridSpacingUnitPt = naNewMenuItem(karo_unit_length_titles[KARO_LENGTH_UNIT_POINT], NA_NULL);
  con->gridSpacingUnitmm = naNewMenuItem(karo_unit_length_titles[KARO_LENGTH_UNIT_MM], NA_NULL);
  con->gridSpacingUnitMil = naNewMenuItem(karo_unit_length_titles[KARO_LENGTH_UNIT_MIL], NA_NULL);
  naAddSelectMenuItem(con->gridSpacingSelect, con->gridSpacingUnitPt, NA_NULL);
  naAddSelectMenuItem(con->gridSpacingSelect, con->gridSpacingUnitmm, NA_NULL);
  naAddSelectMenuItem(con->gridSpacingSelect, con->gridSpacingUnitMil, NA_NULL);

  con->gridLinesWidthTitleLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->gridLinesWidthTitleLabel, NA_ALIGNMENT_END);
  con->gridLinesWidthSlider = naNewSlider();
  con->gridLinesWidthTextField = naNewTextField();
  naSetTextFieldTextAlignment(con->gridLinesWidthTextField, NA_ALIGNMENT_END);
  con->gridLinesWidthSelect = naNewSelect();
  con->gridLinesWidthUnitPt = naNewMenuItem(karo_unit_length_titles[KARO_LENGTH_UNIT_POINT], NA_NULL);
  con->gridLinesWidthUnitmm = naNewMenuItem(karo_unit_length_titles[KARO_LENGTH_UNIT_MM], NA_NULL);
  con->gridLinesWidthUnitMil = naNewMenuItem(karo_unit_length_titles[KARO_LENGTH_UNIT_MIL], NA_NULL);
  naAddSelectMenuItem(con->gridLinesWidthSelect, con->gridLinesWidthUnitPt, NA_NULL);
  naAddSelectMenuItem(con->gridLinesWidthSelect, con->gridLinesWidthUnitmm, NA_NULL);
  naAddSelectMenuItem(con->gridLinesWidthSelect, con->gridLinesWidthUnitMil, NA_NULL);

  // page bounderies
  con->pagesTitleLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->pagesTitleLabel, NA_ALIGNMENT_END);
  con->showPageBoundariesCheckBox = naNewCheckBox(NA_NULL);
  con->pageLayoutButton = naNewTextPushButton(NA_NULL);

  // footer
  con->doneButton = naNewTextPushButton(NA_NULL);



  // Add reactions
  
  naAddUIReaction(con->portraitRectanglesButton, NA_UI_COMMAND_PRESSED, karo_PressCanvasStateButton, con);
  naAddUIReaction(con->portraitCombsButton, NA_UI_COMMAND_PRESSED, karo_PressCanvasStateButton, con);
  naAddUIReaction(con->portraitTrianglesButton, NA_UI_COMMAND_PRESSED, karo_PressCanvasStateButton, con);
  naAddUIReaction(con->portraitDotsButton, NA_UI_COMMAND_PRESSED, karo_PressCanvasStateButton, con);
  naAddUIReaction(con->portraitCheckersButton, NA_UI_COMMAND_PRESSED, karo_PressCanvasStateButton, con);

  naAddUIReaction(con->squareRectanglesButton, NA_UI_COMMAND_PRESSED, karo_PressCanvasStateButton, con);
  naAddUIReaction(con->squareDiamondsButton, NA_UI_COMMAND_PRESSED, karo_PressCanvasStateButton, con);
  naAddUIReaction(con->squareDotsButton, NA_UI_COMMAND_PRESSED, karo_PressCanvasStateButton, con);
  naAddUIReaction(con->squareCheckersButton, NA_UI_COMMAND_PRESSED, karo_PressCanvasStateButton, con);

  naAddUIReaction(con->landscapeRectanglesButton, NA_UI_COMMAND_PRESSED, karo_PressCanvasStateButton, con);
  naAddUIReaction(con->landscapeCombsButton, NA_UI_COMMAND_PRESSED, karo_PressCanvasStateButton, con);
  naAddUIReaction(con->landscapeTrianglesButton, NA_UI_COMMAND_PRESSED, karo_PressCanvasStateButton, con);
  naAddUIReaction(con->landscapeDotsButton, NA_UI_COMMAND_PRESSED, karo_PressCanvasStateButton, con);
  naAddUIReaction(con->landscapeCheckersButton, NA_UI_COMMAND_PRESSED, karo_PressCanvasStateButton, con);

  naAddUIReaction(con->showSubDivisionsCheckBox, NA_UI_COMMAND_PRESSED, karo_ChangeFlag, con);
  naAddUIReaction(con->subDivisionsSlider, NA_UI_COMMAND_EDITED, karo_ChangeSubdivisionsTemporary, con);
  naAddUIReaction(con->subDivisionsSlider, NA_UI_COMMAND_EDIT_FINISHED, karo_ChangeSubdivisionsFinished, con);

  naAddUIReaction(con->gridSpacingSlider, NA_UI_COMMAND_EDITED, karo_ChangeGridSpacingTemporary, con);
  naAddUIReaction(con->gridSpacingSlider, NA_UI_COMMAND_EDIT_FINISHED, karo_ChangeGridSpacingFinished, con);
  naAddUIReaction(con->gridSpacingTextField, NA_UI_COMMAND_EDIT_FINISHED, karo_ChangeGridSpacingTextField, con);
  naAddUIReaction(con->gridSpacingUnitPt, NA_UI_COMMAND_PRESSED, karo_GridSpacingUnitSelected, con);
  naAddUIReaction(con->gridSpacingUnitmm, NA_UI_COMMAND_PRESSED, karo_GridSpacingUnitSelected, con);
  naAddUIReaction(con->gridSpacingUnitMil, NA_UI_COMMAND_PRESSED, karo_GridSpacingUnitSelected, con);

  naAddUIReaction(con->gridLinesWidthSlider, NA_UI_COMMAND_EDITED, karo_ChangeGridLinesWidthTemporary, con);
  naAddUIReaction(con->gridLinesWidthSlider, NA_UI_COMMAND_EDIT_FINISHED, karo_ChangeGridLinesWidthFinished, con);
  naAddUIReaction(con->gridLinesWidthTextField, NA_UI_COMMAND_EDIT_FINISHED, karo_ChangeGridLinesWidthTextField, con);
  naAddUIReaction(con->gridLinesWidthUnitPt, NA_UI_COMMAND_PRESSED, karo_GridLinesWidthUnitSelected, con);
  naAddUIReaction(con->gridLinesWidthUnitmm, NA_UI_COMMAND_PRESSED, karo_GridLinesWidthUnitSelected, con);
  naAddUIReaction(con->gridLinesWidthUnitMil, NA_UI_COMMAND_PRESSED, karo_GridLinesWidthUnitSelected, con);

  naAddUIReaction(con->showPageBoundariesCheckBox, NA_UI_COMMAND_PRESSED, karo_ChangeFlag, con);
  naAddUIReaction(con->pageLayoutButton, NA_UI_COMMAND_PRESSED, karoPressPageLayout, con);

  naAddUIReaction(con->doneButton, NA_UI_COMMAND_PRESSED, karo_PressCanvasDoneButton, con);

  karoLocalizeCanvasController(con);

  return con;
}



KARO_DEF void karoDeallocCanvasController(KaroCanvasController* con) {
  naDelete(con->space);
  naFree(con);
}



KARO_DEF void karoLocalizeCanvasController(KaroCanvasController* con) {
  naSetLabelText(con->titleLabel, karoTranslate(KaroButtonCanvasToolTip));

  naSetLabelText(con->gridTypeTitleLabel, karoTranslate(KaroCanvasGridType));
  naSetLabelText(con->portraitLabel, karoTranslate(KaroCanvasPortraitLabel));
  naSetLabelText(con->squareLabel, karoTranslate(KaroCanvasSquareLabel));
  naSetLabelText(con->landscapeLabel, karoTranslate(KaroCanvasLandscapeLabel));

  naSetLabelText(con->subDivisionsTitleLabel, karoTranslate(KaroCanvasSubdivisions));
  naSetCheckBoxText(con->showSubDivisionsCheckBox, karoTranslate(KaroCanvasShowSubdivisions));
  naSetLabelText(con->gridSpacingTitleLabel, karoTranslate(KaroCanvasGridSpacingLabel));
  naSetLabelText(con->gridLinesWidthTitleLabel, karoTranslate(KaroCanvasGridLinesWidthLabel));

  naSetLabelText(con->pagesTitleLabel, karoTranslate(KaroCanvasPagesLabel));
  naSetCheckBoxText(con->showPageBoundariesCheckBox, karoTranslate(KaroCanvasShowPageBoundariesLabel));
  naSetButtonText(con->pageLayoutButton, karoTranslate(KaroCanvasPageSetup));

  naSetButtonText(con->doneButton, karoTranslate(KaroButtonDone));
}



KARO_DEF void karoUpdateCanvasController(KaroCanvasController* con) {
  if(!con->zone || !naGetUIElementParent(con->space))
    return;

  const KaroWork* work = karoGetZoneWorkConst(con->zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(work);
  const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
  KaroRasterAspect aspect = karoGetCanvasRasterAspect(canvas);
  KaroGridType gridType = karoGetCanvasGridType(canvas);
  double gridSpacing = karoGetCanvasGridSpacing(canvas);
  KaroLengthUnit gridSpacingUnit = karoGetCanvasGridSpacingUnit(canvas);
  double gridLinesWidth = karoGetCanvasGridLinesWidth(canvas);
  KaroLengthUnit gridLinesWidthUnit = karoGetCanvasGridLinesWidthUnit(canvas);
  NABool subDivisionsVisible = karoGetCanvasGridSubdivisionsVisible(canvas);
  size_t subDivisionsCount = karoGetCanvasGridSubDivisionsCount(canvas);
  NABool pageBoundariesVisible = karoGetCanvasPageBoundariesVisible(canvas);

  naSetButtonState(con->portraitRectanglesButton,
    aspect == KARO_RASTER_ASPECT_PORTRAIT  && gridType == KARO_GRID_TYPE_RECTANGLES);
  naSetButtonState(con->portraitCombsButton,
    aspect == KARO_RASTER_ASPECT_PORTRAIT  && gridType == KARO_GRID_TYPE_COMBS);
  naSetButtonState(con->portraitTrianglesButton,
    aspect == KARO_RASTER_ASPECT_PORTRAIT  && gridType == KARO_GRID_TYPE_TRIANGLES);
  naSetButtonState(con->portraitDotsButton,
    aspect == KARO_RASTER_ASPECT_PORTRAIT  && gridType == KARO_GRID_TYPE_DOTS);
  naSetButtonState(con->portraitCheckersButton,
    aspect == KARO_RASTER_ASPECT_PORTRAIT  && gridType == KARO_GRID_TYPE_CHECKERS);
  naSetButtonState(con->squareRectanglesButton,
    aspect == KARO_RASTER_ASPECT_SQUARE    && gridType == KARO_GRID_TYPE_RECTANGLES);
  naSetButtonState(con->squareDiamondsButton,
    aspect == KARO_RASTER_ASPECT_SQUARE    && gridType == KARO_GRID_TYPE_DIAMONDS);
  naSetButtonState(con->squareDotsButton,
    aspect == KARO_RASTER_ASPECT_SQUARE    && gridType == KARO_GRID_TYPE_DOTS);
  naSetButtonState(con->squareCheckersButton,
    aspect == KARO_RASTER_ASPECT_SQUARE    && gridType == KARO_GRID_TYPE_CHECKERS);
  naSetButtonState(con->landscapeRectanglesButton,
    aspect == KARO_RASTER_ASPECT_LANDSCAPE && gridType == KARO_GRID_TYPE_RECTANGLES);
  naSetButtonState(con->landscapeCombsButton,
    aspect == KARO_RASTER_ASPECT_LANDSCAPE && gridType == KARO_GRID_TYPE_COMBS);
  naSetButtonState(con->landscapeTrianglesButton,
    aspect == KARO_RASTER_ASPECT_LANDSCAPE && gridType == KARO_GRID_TYPE_TRIANGLES);
  naSetButtonState(con->landscapeDotsButton,
    aspect == KARO_RASTER_ASPECT_LANDSCAPE && gridType == KARO_GRID_TYPE_DOTS);
  naSetButtonState(con->landscapeCheckersButton,
    aspect == KARO_RASTER_ASPECT_LANDSCAPE && gridType == KARO_GRID_TYPE_CHECKERS);
  
  naSetCheckBoxState(con->showSubDivisionsCheckBox, subDivisionsVisible);
  naSetLabelEnabled(con->subDivisionsLabel, subDivisionsVisible);
  naSetSliderEnabled(con->subDivisionsSlider, subDivisionsVisible);
  
  naSetSliderValue(con->subDivisionsSlider, (double)subDivisionsCount);
  if(gridType == KARO_GRID_TYPE_CHECKERS) {
    NAString* valueString = naNewStringWithFormat("%d", (int)subDivisionsCount * 2);
    naSetLabelText(con->subDivisionsLabel, naGetStringUTF8Pointer(valueString));
    naDelete(valueString);
  }else{
    NAString* valueString = naNewStringWithFormat("%d", (int)subDivisionsCount);
    naSetLabelText(con->subDivisionsLabel, naGetStringUTF8Pointer(valueString));
    naDelete(valueString);
  }
 
  gridSpacing = karoPtToUnit(gridSpacing * 2, gridSpacingUnit);
  
  switch(gridSpacingUnit) {
  case KARO_LENGTH_UNIT_POINT:
    naSetSliderRange(con->gridSpacingSlider, 2., 30., 15);
    naSetSelectItemSelected(con->gridSpacingSelect, con->gridSpacingUnitPt);
    break;
  case KARO_LENGTH_UNIT_MM:
    naSetSliderRange(con->gridSpacingSlider, 1., 10., 10);
    naSetSelectItemSelected(con->gridSpacingSelect, con->gridSpacingUnitmm);
    break;
  case KARO_LENGTH_UNIT_MIL:
    naSetSliderRange(con->gridSpacingSlider, 30., 420., 14);
    naSetSelectItemSelected(con->gridSpacingSelect, con->gridSpacingUnitMil);
    break;
  default:
    break;
  }
  naSetSliderValue(con->gridSpacingSlider, gridSpacing);
  NAString* valueString = naNewStringWithFormat("%.1f", gridSpacing);
  naSetTextFieldText(con->gridSpacingTextField, naGetStringUTF8Pointer(valueString));
  naDelete(valueString);

  gridLinesWidth = karoPtToUnit(gridLinesWidth, gridLinesWidthUnit);

  switch(gridLinesWidthUnit) {
  case KARO_LENGTH_UNIT_POINT:
    naSetSelectItemSelected(con->gridLinesWidthSelect, con->gridLinesWidthUnitPt);
    naSetSliderRange(con->gridLinesWidthSlider, .2, 3., 15);
    break;
  case KARO_LENGTH_UNIT_MM:
    naSetSelectItemSelected(con->gridLinesWidthSelect, con->gridLinesWidthUnitmm);
    naSetSliderRange(con->gridLinesWidthSlider, .1, 1., 10);
    break;
  case KARO_LENGTH_UNIT_MIL:
    naSetSliderRange(con->gridLinesWidthSlider, 4., 40., 13);
    naSetSelectItemSelected(con->gridLinesWidthSelect, con->gridLinesWidthUnitMil);
    break;
  default:
    break;
  }
  naSetSliderValue(con->gridLinesWidthSlider, gridLinesWidth);
  valueString = naNewStringWithFormat("%.1f", gridLinesWidth);
  naSetTextFieldText(con->gridLinesWidthTextField, naGetStringUTF8Pointer(valueString));
  naDelete(valueString);
  
  naSetCheckBoxState(con->showPageBoundariesCheckBox, pageBoundariesVisible);
}



KARO_DEF void karoRebuildCanvasControllerAppearance(KaroCanvasController* con) {
  karo_ReshapeCanvasController(con);

  naSetButtonImage (con->portraitRectanglesButton, karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_RECTANGLES, NA_FALSE));
  naSetButtonImage2(con->portraitRectanglesButton, karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_RECTANGLES, NA_TRUE));
  naSetButtonImage (con->portraitCombsButton,      karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_COMBS, NA_FALSE));
  naSetButtonImage2(con->portraitCombsButton,      karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_COMBS, NA_TRUE));
  naSetButtonImage (con->portraitTrianglesButton,  karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_TRIANGLES, NA_FALSE));
  naSetButtonImage2(con->portraitTrianglesButton,  karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_TRIANGLES, NA_TRUE));
  naSetButtonImage (con->portraitDotsButton,       karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_DOTS, NA_FALSE));
  naSetButtonImage2(con->portraitDotsButton,       karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_DOTS, NA_TRUE));
  naSetButtonImage (con->portraitCheckersButton,   karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_CHECKERS, NA_FALSE));
  naSetButtonImage2(con->portraitCheckersButton,   karoGetGridImageSet(KARO_GRID_ASSET_PORTRAIT_CHECKERS, NA_TRUE));

  naSetButtonImage (con->squareRectanglesButton, karoGetGridImageSet(KARO_GRID_ASSET_SQUARE_RECTANGLES, NA_FALSE));
  naSetButtonImage2(con->squareRectanglesButton, karoGetGridImageSet(KARO_GRID_ASSET_SQUARE_RECTANGLES, NA_TRUE));
  naSetButtonImage (con->squareDiamondsButton,   karoGetGridImageSet(KARO_GRID_ASSET_SQUARE_DIAMONDS, NA_FALSE));
  naSetButtonImage2(con->squareDiamondsButton,   karoGetGridImageSet(KARO_GRID_ASSET_SQUARE_DIAMONDS, NA_TRUE));
  naSetButtonImage (con->squareDotsButton,       karoGetGridImageSet(KARO_GRID_ASSET_SQUARE_DOTS, NA_FALSE));
  naSetButtonImage2(con->squareDotsButton,       karoGetGridImageSet(KARO_GRID_ASSET_SQUARE_DOTS, NA_TRUE));
  naSetButtonImage (con->squareCheckersButton,   karoGetGridImageSet(KARO_GRID_ASSET_SQUARE_CHECKERS, NA_FALSE));
  naSetButtonImage2(con->squareCheckersButton,   karoGetGridImageSet(KARO_GRID_ASSET_SQUARE_CHECKERS, NA_TRUE));

  naSetButtonImage (con->landscapeRectanglesButton, karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_RECTANGLES, NA_FALSE));
  naSetButtonImage2(con->landscapeRectanglesButton, karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_RECTANGLES, NA_TRUE));
  naSetButtonImage (con->landscapeCombsButton,      karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_COMBS, NA_FALSE));
  naSetButtonImage2(con->landscapeCombsButton,      karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_COMBS, NA_TRUE));
  naSetButtonImage (con->landscapeTrianglesButton,  karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_TRIANGLES, NA_FALSE));
  naSetButtonImage2(con->landscapeTrianglesButton,  karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_TRIANGLES, NA_TRUE));
  naSetButtonImage (con->landscapeDotsButton,       karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_DOTS, NA_FALSE));
  naSetButtonImage2(con->landscapeDotsButton,       karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_DOTS, NA_TRUE));
  naSetButtonImage (con->landscapeCheckersButton,   karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_CHECKERS, NA_FALSE));
  naSetButtonImage2(con->landscapeCheckersButton,   karoGetGridImageSet(KARO_GRID_ASSET_LANDSCAPE_CHECKERS, NA_TRUE));

}



KARO_DEF NASpace* karoGetCanvasControllerSpace(KaroCanvasController* con) {
  return con->space;
}



KARO_API void karoSetCanvasControllerZone(KaroCanvasController* con, KaroZone* zone) {
  if(con->zone != zone) {
    con->zone = zone;
    
    naUnsubscribeAllOfReceyver(con);
    
    if(con->zone) {
      naSubscribe(
        karoGetWorkDocumentConst(karoGetZoneWorkConst(con->zone)),
        karoGetDocumentTopic(),
        canvasChanged,
        con,
        karo_UpdateCanvasControllerWithMessage);
    }

    karoUpdateCanvasController(con);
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
