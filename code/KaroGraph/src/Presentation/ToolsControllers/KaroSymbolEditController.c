
#include "KaroSymbolEditController.h"

#include "NAApp/NAApp.h"
#include "NAApp/NAPreferences.h"
#include "NAUtility/NANotifier.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroCommand.h"
#include "../../Application/KaroPreferences.h"
#include "../../Application/KaroTranslator.h"
#include "../../Business/Zone/KaroZone.h"
#include "../../Business/KaroCanvas.h"
#include "../../Business/KaroDocument.h"
#include "../../Business/KaroExporter.h"
#include "../../Business/KaroSymbolData.h"
#include "../../Business/KaroToolStatus.h"
#include "../../Business/KaroWork.h"
#include "../OutputContexts/KaroOpenGLContext.h"
#include "../OutputContexts/KaroOutputContext.h"
#include "../KaroUIManager.h"
#include "../KaroUIMetrics.h"
#include "KaroToolsController.h"



struct KaroSymbolEditController{
  KaroZone* zone;

  NASpace* space;
  NALabel* titleLabel;
  
  NASpace* buttonsSpace;
  NAButton* symbolButtons[KARO_DOCUMENT_SYMBOL_COUNT];

  NASpace* headerSpace;
  NASpace* footerSpace;

  NALabel* nameLabel;
  NATextField* nameTextField;

  NALabel* codeLabel;
  NATextBox* codeTextBox;

  NALabel* asciiLabel;
  NATextField* asciiTextField;

  NACheckBox* invertBlackCheckBox;
  NACheckBox* largeCheckBox;
  
  KaroOutputContext* openGLContext;
  KaroOutputContext* metalContext;
  NAOpenGLSpace* symbolPreviewOpenGL;
  NAMetalSpace* symbolPreviewMetal;

  NAButton* doneButton;
};



KARO_HDEF void karo_UpdateSymbolEditControllerWithMessage(NAMessage message) {
  karoUpdateSymbolEditController(message.reciever);
}



static void karo_PressSymbolEditButton(NAReaction reaction) {
  KaroSymbolEditController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroToolStatus* toolStatus = karoGetZoneToolStatus(con->zone);
  for(size_t i = 0; i < KARO_DOCUMENT_SYMBOL_COUNT; ++i) {
    if(reaction.uiElement == con->symbolButtons[i]) {
      karoSetToolStatusSymbolId(toolStatus, (KaroSymbolId)i);
      break;
    }
  }
}



void karoDrawSymbolContent(const KaroZone* zone, KaroSymbolId symbolId, NASize viewSize, KaroOutputContext* context) {
  if(!zone) {return;}

  NARect canvasRect = naMakeRectS(0, 0, viewSize.width, viewSize.height);

  karoActivateOutputContext(context, canvasRect);

  const KaroWork* work = karoGetZoneWorkConst(zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(work);
  const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
  KaroRasterAspect aspect = karoGetCanvasRasterAspect(canvas);
  double scaleFactor = karoGetOutputContextScaleFactor(context);

  double magnification = 8.;

  karoSetOutputContextZoom(context, magnification * scaleFactor);
  NASize hakaSize = karoGetRasterAspectHakaSize(aspect, KARO_HAKA_SPACING_BASE);

  float backingColor[4] = {1.f, 1.f, 1.f, 1.f};

  karoStartOutputContextPage(
    context,
    naMakeRectS(
      -(viewSize.width / magnification) * .5,
      -(viewSize.height / magnification) * .5,
      (viewSize.width / magnification),
      (viewSize.height / magnification)),
    backingColor);
  
  karoSetOutputContextStrokeColorId(context, KARO_COLOR_TRANSPARENT);

  // Draw boundary quads
  karoSetOutputContextFillColorId(context, KARO_COLOR_SYMBOL_EDIT_OUTER_FOCUS);
  karoDrawRect(context, naMakeBorder2D(
    -21.,
    21.,
    -18,
    18.));
  karoSetOutputContextFillColorId(context, KARO_COLOR_WHITE);
  karoDrawRect(context, naMakeBorder2D(
    -hakaSize.width,
    hakaSize.width,
    -hakaSize.height,
    hakaSize.height));
  karoSetOutputContextFillColorId(context, KARO_COLOR_SYMBOL_EDIT_INNER_FOCUS);
  karoDrawRect(context, naMakeBorder2D(
    -.5 * hakaSize.width,
    .5 * hakaSize.width,
    -.5 * hakaSize.height,
    .5 * hakaSize.height));

  // Draw the gridlines
  KaroCanvas* drawCanvas = karoNewCanvasWithCanvas(canvas);
  karoSetCanvasGridSubdivisionsVisible(drawCanvas, NA_FALSE);
  karoSetCanvasGridSpacing(drawCanvas, KARO_HAKA_SPACING_BASE);
  NAPos shift = naMakePos(0, 0);
  if(karoGetCanvasGridType(drawCanvas) == KARO_GRID_TYPE_RECTANGLES) {
    shift = naMakePos(hakaSize.width, hakaSize.height);
  }
  if(karoGetCanvasGridType(drawCanvas) == KARO_GRID_TYPE_DIAMONDS) {
    shift = naMakePos(hakaSize.width, 0);
  }

  // Draw the transparency checkerboard
  karoSetOutputContextFillColorId(context, KARO_COLOR_TRANSPARENCY_CHECKERBOARD);
  for(int32 y = -18; y <= 18; ++y) {
    for(int32 x = -21; x <= 21; ++x) {
      if((x + y) % 2) {continue;}
      karoDrawRect(context, naMakeBorder2D(
        x - .5,
        x + .5,
        y - .5,
        y + .5));
    }
  }

  karoStartOutputContextGroup(context, shift, 0., naMakeSize(1., 1.));
  karoDrawCanvasGrid(context, drawCanvas, naMakeRectS(-4 * hakaSize.width, -4 * hakaSize.height, 8 * hakaSize.width, 8 * hakaSize.height), KARO_RULER_OPACITY_DEFAULT, .5);
  naDelete(drawCanvas);
  karoEndOutputContextGroup(context);
  
  // Draw the symbol
  const KaroSymbolData* symbol = karoGetDocumentSymbolDataConst(doc, symbolId);
  karoSetOutputContextSilhouette(context, 0.);
  karoDrawSymbolData(symbol, context, NA_FALSE);

  karoEndOutputContextPage(context);
  
  karoDeactivateOutputContext(context);
}



KARO_HDEF void karo_PressSymbolEditDoneButton(NAReaction reaction) {
  KaroSymbolEditController* con = reaction.controller;

  if (reaction.uiElement == con->doneButton) {
    karoPressToolsDoneButton();
  }
}



KARO_HDEF void karoDrawPreview(NAReaction reaction) {
  KaroSymbolEditController* con = reaction.controller;

  KaroGraphicsEngine graphicsEngine = karoGetPrefsGraphicsEngine();
  if(reaction.uiElement == con->symbolPreviewOpenGL && graphicsEngine != KARO_GRAPHICS_ENGINE_OPENGL)
    return;
  #if NA_OS == NA_OS_MAC_OS_X
    if(reaction.uiElement == con->symbolPreviewMetal && graphicsEngine != KARO_GRAPHICS_ENGINE_METAL)
      return;
  #endif

  if(!con->zone) {return;}

  KaroToolStatus* toolStatus = karoGetZoneToolStatus(con->zone);
  KaroSymbolId symbolId = karoGetToolStatusSymbolId(toolStatus);

  if(graphicsEngine == KARO_GRAPHICS_ENGINE_OPENGL) {
    NARect openGLRect = naGetUIElementRect(con->symbolPreviewOpenGL);
    karoDrawSymbolContent(con->zone, symbolId, openGLRect.size, con->openGLContext);
    naSwapOpenGLSpaceBuffer(con->symbolPreviewOpenGL);
  }
  #if NA_OS == NA_OS_MAC_OS_X
    if(graphicsEngine == KARO_GRAPHICS_ENGINE_METAL) {
      NARect metalRect = naGetUIElementRect(con->symbolPreviewMetal);
      karoDrawSymbolContent(con->zone, symbolId, metalRect.size, con->metalContext);
    }
  #endif
}



KARO_HDEF void karoEditSymbolEditTextField(NAReaction reaction) {
  KaroSymbolEditController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroToolStatus* toolStatus = karoGetZoneToolStatus(con->zone);
  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(work);
  KaroSymbolId symbolId = karoGetToolStatusSymbolId(toolStatus);
  
  const KaroSymbolData* oldSymbolData = karoGetDocumentSymbolDataConst(doc, symbolId);

  if(reaction.uiElement == con->nameTextField) {
    NAString* newString = naNewStringWithTextFieldText(con->nameTextField);

    if(!naEqualStringToUTF8CString(newString, karoGetSymbolDataName(oldSymbolData), NA_TRUE)) {
      KaroSymbolData* newSymbolData = karoNewSymbolDataWithData(oldSymbolData);
      karoSetSymbolDataName(newSymbolData, naGetStringUTF8Pointer(newString));
      karoCommitWorkCommand(work, karoNewSetSymbolDataCmd(work, symbolId, newSymbolData));
    }
    naDelete(newString);
    
  }else if(reaction.uiElement == con->asciiTextField) {
    NAString* newString = naNewStringWithTextFieldText(con->asciiTextField);
    NAUTF8Char newAscii = '\0';
    if(!naIsStringEmpty(newString)) {newAscii = naGetStringChar(newString, 0);}
    if(newAscii < 32 || newAscii >= 127) {newAscii = KARO_DEFAULT_ASCII;}

    if(newAscii != karoGetSymbolDataAscii(oldSymbolData)) {
      KaroSymbolData* newSymbolData = karoNewSymbolDataWithData(oldSymbolData);
      karoSetSymbolDataAscii(newSymbolData, newAscii);
      karoCommitWorkCommand(work, karoNewSetSymbolDataCmd(work, symbolId, newSymbolData));
    }
    naDelete(newString);
    
  }
}



KARO_HDEF void karoEditSymbolCode(NAReaction reaction) {
  KaroSymbolEditController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroToolStatus* toolStatus = karoGetZoneToolStatus(con->zone);
  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(work);
  KaroSymbolId symbolId = karoGetToolStatusSymbolId(toolStatus);
  const KaroSymbolData* oldSymbolData = karoGetDocumentSymbolDataConst(doc, symbolId);

  NAString* newString = naNewStringWithTextBoxText(con->codeTextBox);

  if(!naEqualStringToString(newString, karoGetSymbolDataCode(oldSymbolData), NA_TRUE)) {
    KaroSymbolData* newSymbolData = karoNewSymbolDataWithData(oldSymbolData);
    karoSetSymbolDataCode(newSymbolData, naGetStringUTF8Pointer(newString));
    karoCommitWorkCommand(work, karoNewSetSymbolDataCmd(work, symbolId, newSymbolData));
  }
  naDelete(newString);
}



KARO_HDEF void karoPressSymbolEditCheckBox(NAReaction reaction) {
  KaroSymbolEditController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroToolStatus* toolStatus = karoGetZoneToolStatus(con->zone);
  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(work);
  KaroSymbolId symbolId = karoGetToolStatusSymbolId(toolStatus);
  const KaroSymbolData* oldSymbolData = karoGetDocumentSymbolDataConst(doc, symbolId);

  if(reaction.uiElement == con->invertBlackCheckBox) {
    NABool invertBlack = naGetCheckBoxState(con->invertBlackCheckBox);

    if(invertBlack != karoGetSymbolDataInvertBlack(oldSymbolData)) {
      KaroSymbolData* newSymbolData = karoNewSymbolDataWithData(oldSymbolData);
      karoSetSymbolDataInvertBlack(newSymbolData, invertBlack);
      karoCommitWorkCommand(work, karoNewSetSymbolDataCmd(work, symbolId, newSymbolData));
    }

  }else if(reaction.uiElement == con->largeCheckBox) {
    NABool large = naGetCheckBoxState(con->largeCheckBox);

    if(large != karoGetSymbolDataLarge(oldSymbolData)) {
      KaroSymbolData* newSymbolData = karoNewSymbolDataWithData(oldSymbolData);
      karoSetSymbolDataLarge(newSymbolData, large);
      karoCommitWorkCommand(work, karoNewSetSymbolDataCmd(work, symbolId, newSymbolData));
    }
  }
}



static KARO_HDEF void karo_ReshapeSymbolEditController(
  KaroSymbolEditController* con)
{
  KaroUIMetrics uiMetrics = karoGetUIMetrics(karoGetPrefsToolsSize());

  double pixelReduction = 1.;
  NABorder2D buttonPadding = naMakeBorder2D(
    (double)uiMetrics.largeMargin,
    (double)uiMetrics.largeMargin - pixelReduction,
    (double)uiMetrics.largeMargin,
    (double)uiMetrics.largeMargin - pixelReduction);

  double leftColumnWidth = karoGetUIMetricColumnWidth(3);
  double rightFieldWidth = karoGetUIMetricColumnWidth(12);
  double textBoxWidth = karoGetUIMetricColumnWidth(16);
  double smallTextFieldWidth = karoGetUIMetricColumnWidth(2);
  double lineHeight = karoGetUIMetricLineHeight();
  double interMargin = karoGetUIMetricInterMargin();
  double interElemMargin = karoGetUIMetricInterElemMargin();
  NABorder2D titlePadding = karoGetUIMetricTitlePadding();
  NABorder2D sectionPadding = karoGetUIMetricSectionPadding();
  NABorder2D sectionPadding2 = sectionPadding;
  sectionPadding2.begin1 = interMargin - sectionPadding.end1;
  NABorder2D zeroPadding = karoGetUIMetricZeroPadding();
  double buttonWidth = karoGetUIMetricDefaultButtonWidth();
  double buttonMargin = karoGetBaseButtonMargin() - pixelReduction;



  KaroGraphicsEngine graphicsEngine = karoGetPrefsGraphicsEngine();

  naSetSpaceLayoutDirections(con->buttonsSpace, NA_LAYOUT_DIRECTIONS_LRBT);

//  naDebugUIElementLayout(con->space);

  naBeginLayout(con->space, zeroPadding);
    naAddLayoutSection(KARO_TOOLS_BUTTON_BASE, titlePadding);
      naSetLayoutSectionSpace(con->headerSpace);
      naAddLayoutElement(con->titleLabel, 0., NA_LAYOUT_GROW);

    naAddLayoutSection(NA_LAYOUT_GROW, zeroPadding);
            
      naBeginSubLayout(con->buttonsSpace, buttonPadding, 0, NA_LAYOUT_GROW);
        for(size_t y = 0; y < 10; y++) {
          naAddLayoutSection(
            NA_LAYOUT_MIN,
            naMakeBorder2D(0, 0, y ? buttonMargin : 0, 0));
          for(size_t x = 0; x < 5; x++) {
            size_t index = y * 5 + x;
            naAddLayoutElement(
              con->symbolButtons[index],
              x ? buttonMargin : 0,
              KARO_TOOLS_BUTTON_BASE);
          naSetLayoutElementContentSize(
            KARO_TOOLS_BUTTON_BASE,
            KARO_TOOLS_BUTTON_BASE);
          }
        }
      naEndLayout();

      naBeginSubLayout(NA_NULL, sectionPadding, 0, NA_LAYOUT_GROW);
        naAddLayoutSection((double)uiMetrics.lineHeight, zeroPadding);
          naAddLayoutElement(con->nameLabel, 0., leftColumnWidth);
          naAddLayoutElement(con->nameTextField, interElemMargin, rightFieldWidth);
        naAddLayoutSection((double)uiMetrics.lineHeight, zeroPadding);
          naAddLayoutElement(con->invertBlackCheckBox, leftColumnWidth + interElemMargin, NA_LAYOUT_GROW);
        naAddLayoutSection((double)uiMetrics.lineHeight, zeroPadding);
          naAddLayoutElement(con->largeCheckBox, leftColumnWidth + interElemMargin, NA_LAYOUT_GROW);
        naAddLayoutSection((double)uiMetrics.lineHeight, zeroPadding);
          naAddLayoutElement(con->asciiLabel,  0., leftColumnWidth);
          naAddLayoutElement(con->asciiTextField, interElemMargin, smallTextFieldWidth);
        naAddLayoutSection(NA_LAYOUT_GROW, naMakeBorder2D(0., 0., 6., 0.));
          if(graphicsEngine == KARO_GRAPHICS_ENGINE_OPENGL) {
            naAddLayoutElement(con->symbolPreviewOpenGL, 0., NA_LAYOUT_GROW);
            naSetLayoutElementContentSize(NA_LAYOUT_GROW, NA_LAYOUT_GROW);
          }else{
            naAddLayoutElement(con->symbolPreviewMetal, 0., NA_LAYOUT_GROW);
            naSetLayoutElementContentSize(NA_LAYOUT_GROW, NA_LAYOUT_GROW);
          }
      naEndLayout();
      
      naBeginSubLayout(NA_NULL, sectionPadding2, 0, NA_LAYOUT_GROW);
        naAddLayoutSection(lineHeight, zeroPadding);
          naAddLayoutElement(con->codeLabel, 0., NA_LAYOUT_GROW);
          naSetLayoutElementSecondaryAlignment(NA_ALIGNMENT_BEGIN);
        naAddLayoutSection(NA_LAYOUT_GROW, zeroPadding);
          naAddLayoutElement(con->codeTextBox, 0, textBoxWidth);
            naSetLayoutElementContentSize(textBoxWidth, NA_LAYOUT_GROW);
            naSetLayoutElementSecondaryAlignment(NA_ALIGNMENT_BEGIN);
      naEndLayout();

    naAddLayoutSection((double)uiMetrics.lineHeight, sectionPadding);
    naSetLayoutSectionSpace(con->footerSpace);
      naAddLayoutElement(con->doneButton, 0., NA_LAYOUT_GROW);
      naSetLayoutElementContentSize(buttonWidth, NA_LAYOUT_MIN);
  naEndLayout();
}  



KARO_DEF KaroSymbolEditController* karoAllocSymbolEditController() {
  KaroSymbolEditController* con = naAlloc(KaroSymbolEditController);

  con->zone = NA_NULL;
  con->space = naNewSpace();
  
  con->buttonsSpace = naNewSpace();
//  naSetSpaceAlternateBackground(con->buttonsSpace, NA_TRUE);

  for(size_t y = 0; y < 10; y++) {
    for(size_t x = 0; x < 5; x++) {
      size_t index = y * 5 + x;
      con->symbolButtons[index] = naNewImageStateButton(NA_NULL, NA_NULL);
      naAddUIReaction(con->symbolButtons[index], NA_UI_COMMAND_PRESSED, karo_PressSymbolEditButton, con);
    }
  }

  con->headerSpace = naNewSpace();
  naSetSpaceAlternateBackground(con->headerSpace, NA_TRUE);
  con->footerSpace = naNewSpace();
  naSetSpaceAlternateBackground(con->footerSpace, NA_FALSE);

  NAFont* titleFont = naCreateFontWithPreset(NA_FONT_KIND_TITLE, NA_FONT_SIZE_DEFAULT);

  con->titleLabel = naNewLabel(NA_NULL);
  naSetLabelFont(con->titleLabel, titleFont);
  naSetLabelTextAlignment(con->titleLabel, NA_ALIGNMENT_CENTER);
  naSetLabelSelectable(con->titleLabel, NA_FALSE);

  naRelease(titleFont);

  con->nameLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->nameLabel, NA_ALIGNMENT_END);
  con->nameTextField = naNewTextField();

  con->codeLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->codeLabel, NA_ALIGNMENT_BEGIN);
  con->codeTextBox = naNewTextBox();
  NAFont* monoFont = naCreateFontWithPreset(NA_FONT_KIND_MONOSPACE, NA_FONT_SIZE_SMALL);
  naSetTextBoxFont(con->codeTextBox, monoFont);
  naRelease(monoFont);
  
  con->asciiLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->asciiLabel, NA_ALIGNMENT_END);
  con->asciiTextField = naNewTextField();

  con->invertBlackCheckBox = naNewCheckBox(NA_NULL);
  con->largeCheckBox = naNewCheckBox(NA_NULL);

  con->symbolPreviewOpenGL = naNewOpenGLSpace(NA_NULL, NA_NULL);
  #if NA_OS == NA_OS_MAC_OS_X
    con->symbolPreviewMetal = naNewMetalSpace();
    // Even if the technology is not available, we just continue.
  #endif // NA_OS == NA_OS_MAC_OS_X

  con->openGLContext = karoAllocOutputContext(
    KARO_DRAW_TARGET_OPENGL,
    naGetOpenGLSpaceSystemContext(con->symbolPreviewOpenGL),
    NA_FALSE);

  #if NA_OS == NA_OS_MAC_OS_X
    con->metalContext = karoAllocOutputContext(
      KARO_DRAW_TARGET_METAL,
      naGetMetalSpaceSystemContext(con->symbolPreviewMetal),
      NA_FALSE);
  #else
    con->metalContext = NA_NULL;
  #endif

  con->doneButton = naNewTextPushButton(NA_NULL);

  naAddUIReaction(con->nameTextField, NA_UI_COMMAND_EDIT_FINISHED, karoEditSymbolEditTextField, con);
  naAddUIReaction(con->codeTextBox, NA_UI_COMMAND_EDITED, karoEditSymbolCode, con);
  naAddUIReaction(con->asciiTextField, NA_UI_COMMAND_EDIT_FINISHED, karoEditSymbolEditTextField, con);
  naAddUIReaction(con->invertBlackCheckBox, NA_UI_COMMAND_PRESSED, karoPressSymbolEditCheckBox, con);
  naAddUIReaction(con->largeCheckBox, NA_UI_COMMAND_PRESSED, karoPressSymbolEditCheckBox, con);
  naAddUIReaction(con->symbolPreviewOpenGL, NA_UI_COMMAND_REDRAW, karoDrawPreview, con);
  #if NA_OS == NA_OS_MAC_OS_X
    naAddUIReaction(con->symbolPreviewMetal, NA_UI_COMMAND_REDRAW, karoDrawPreview, con);
  #endif

  naAddUIReaction(con->doneButton, NA_UI_COMMAND_PRESSED, karo_PressSymbolEditDoneButton, con);

  karoLocalizeSymbolEditController(con);

  return con;
}



KARO_DEF void karoDeallocSymbolEditController(KaroSymbolEditController* con) {
  NASpace* openGLParentSpace = naGetUIElementParentMutable(con->symbolPreviewOpenGL);
  if(openGLParentSpace) {
    naRemoveSpaceChild(openGLParentSpace, con->symbolPreviewOpenGL);
    naDelete(con->symbolPreviewOpenGL);
  }
  NASpace* metalParentSpace = naGetUIElementParentMutable(con->symbolPreviewMetal);
  if(metalParentSpace) {
    naRemoveSpaceChild(metalParentSpace, con->symbolPreviewMetal);
    naDelete(con->symbolPreviewMetal);
  }
  
  naDelete(con->space);

  if(con->openGLContext)
    karoDeallocOutputContext(con->openGLContext);
  if(con->metalContext)
    karoDeallocOutputContext(con->metalContext);
  
  naFree(con);
}



KARO_API void karoRebuildSymbolEditControllerSymbolButtons(KaroSymbolEditController* con) {
  const KaroWork* work = karoGetZoneWorkConst(con->zone);
  for(size_t i = 0; i < KARO_DOCUMENT_SYMBOL_COUNT; ++i) {
    naSetButtonImage(
      con->symbolButtons[i],
      karoGetWorkSymbolImageSetMediumConst(work, (KaroSymbolId)i));
    naSetButtonImage2(
      con->symbolButtons[i],
      karoGetWorkSymbolImageSetMediumSelectedConst(work, (KaroSymbolId)i));
  }
}



KARO_API void karoRebuildSymbolEditControllerAppearance(KaroSymbolEditController* con) {
  if(!con->zone)
    return;

  karo_ReshapeSymbolEditController(con);

  karoRebuildSymbolEditControllerSymbolButtons(con);
}



KARO_DEF void karoLocalizeSymbolEditController(KaroSymbolEditController* con) {
  naSetLabelText(con->titleLabel, karoTranslate(KaroButtonSymbolEditorToolTip));

  naSetLabelText(con->nameLabel, karoTranslate(KaroSymbolEditNameLabel));
  naSetLabelText(con->codeLabel, karoTranslate(KaroSymbolEditCodeLabel));
  naSetLabelText(con->asciiLabel, karoTranslate(KaroSymbolEditAsciiLabel));

  naSetCheckBoxText(con->invertBlackCheckBox, karoTranslate(KaroSymbolEditInvertBlack));
  naSetCheckBoxText(con->largeCheckBox, karoTranslate(KaroSymbolEditSymbolLarge));

  naSetButtonText(con->doneButton, karoTranslate(KaroButtonDone));
}



KARO_DEF void karoUpdateSymbolEditController(KaroSymbolEditController* con) {
  if(!con->zone) {return;}

  KaroToolStatus* toolStatus = karoGetZoneToolStatus(con->zone);
  const KaroWork* work = karoGetZoneWorkConst(con->zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(work);
  KaroGraphicsEngine graphicsEngine = karoGetPrefsGraphicsEngine();

  KaroCanvas* canvas = karoNewCanvasWithCanvas(karoGetDocumentCanvas(doc));
  karoSetCanvasGridSpacing(canvas, KARO_HAKA_SPACING_BASE);
  karoSetCanvasGridSpacingUnit(canvas, KARO_LENGTH_UNIT_POINT);
  karoSetCanvasGridLinesWidth(canvas, KARO_HAKA_GRIDLINE_WIDTH_DEFAULT);
  karoSetCanvasGridLinesWidthUnit(canvas, KARO_LENGTH_UNIT_POINT);

  KaroExporter* exporter = karoNewExporterWithExporter(karoGetDocumentExporter(doc));

  karoRebuildSymbolEditControllerSymbolButtons(con);
  for(size_t i = 0; i < KARO_DOCUMENT_SYMBOL_COUNT; ++i) {
    naSetButtonState(
      con->symbolButtons[i],
      karoGetToolStatusSymbolId(toolStatus) == i);
  }

  const KaroSymbolData* symbolData = karoGetDocumentSymbolDataConst(doc, karoGetToolStatusSymbolId(toolStatus));
  NAUTF8Char asciistr[2] = "X";
  asciistr[0] = karoGetSymbolDataAscii(symbolData);
  naSetTextFieldText(con->nameTextField, karoGetSymbolDataName(symbolData));
  
  const NAString* code = karoGetSymbolDataCode(symbolData);
  naSetTextBoxText(con->codeTextBox, naGetStringUTF8Pointer(code));

  naSetTextFieldText(con->asciiTextField, asciistr);
  naSetCheckBoxState(con->invertBlackCheckBox, karoGetSymbolDataInvertBlack(symbolData));
  naSetCheckBoxState(con->largeCheckBox, karoGetSymbolDataLarge(symbolData));

  if(graphicsEngine == KARO_GRAPHICS_ENGINE_OPENGL) {
    naSetOpenGLSpaceVisible(con->symbolPreviewOpenGL, NA_TRUE);
    #if NA_OS == NA_OS_MAC_OS_X
      naSetMetalSpaceVisible(con->symbolPreviewMetal, NA_FALSE);
    #endif
    karoSetOutputContextEnvironmentSettings(con->openGLContext, canvas, exporter);
    karoSetOutputContextScaleFactor(
      con->openGLContext,
      naGetUIElementUIScale(con->symbolPreviewOpenGL));
    naRefreshUIElement(con->symbolPreviewOpenGL, 0);
  }
  #if NA_OS == NA_OS_MAC_OS_X
    if(graphicsEngine == KARO_GRAPHICS_ENGINE_METAL) {
      naSetOpenGLSpaceVisible(con->symbolPreviewOpenGL, NA_FALSE);
      naSetMetalSpaceVisible(con->symbolPreviewMetal, NA_TRUE);
      karoSetOutputContextEnvironmentSettings(con->metalContext, canvas, exporter);
      karoSetOutputContextScaleFactor(
        con->metalContext,
        naGetUIElementUIScale(con->symbolPreviewMetal));
      naRefreshUIElement(con->symbolPreviewMetal, 0);
    }
  #endif
  
  naDelete(canvas);
  naDelete(exporter);
}



KARO_DEF NASpace* karoGetSymbolEditControllerSpace(KaroSymbolEditController* con) {
  return con->space;
}



KARO_DEF void karoSetSymbolEditControllerZone(KaroSymbolEditController* con, KaroZone* zone) {
  if(con->zone != zone) {
    con->zone = zone;
    
    naUnsubscribeAllOfReceyver(con);
    
    if(con->zone) {
      naSubscribe(
        karoGetWorkDocumentConst(karoGetZoneWorkConst(con->zone)),
        karoGetDocumentTopic(),
        symbolChanged,
        con,
        karo_UpdateSymbolEditControllerWithMessage);
      naSubscribe(
        karoGetZoneToolStatus(con->zone),
        karoGetToolStatusTopic(),
        symbolSelectionChanged,
        con,
        karo_UpdateSymbolEditControllerWithMessage);
    }

    karoUpdateSymbolEditController(con);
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
