
#include "KaroExportController.h"

#include "NAApp/NAApp.h"
#include "NAApp/NAPreferences.h"
#include "NAStruct/NAArray.h"
#include "NAUtility/NAFile.h"
#include "NAUtility/NANotifier.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroCommand.h"
#include "../../Application/KaroPreferences.h"
#include "../../Application/KaroTranslator.h"
#include "../../Business/Zone/KaroZone.h"
#include "../../Business/KaroCanvas.h"
#include "../../Business/KaroDocument.h"
#include "../../Business/KaroExporter.h"
#include "../../Business/KaroLayer.h"
#include "../../Business/KaroWork.h"
#include "../../Data/Assets/KaroAsset.h"
#include "../OutputContexts/KaroOutputContext.h"
#include "../KaroUIManager.h"
#include "../KaroUIMetrics.h"



struct KaroExportController{
  KaroZone* zone;

  // UI elements:

  NASpace* space;
   
  NASpace* headerSpace;
  NALabel* titleLabel;

  NASpace* formatButtonsSpace;
  NAButton* txtButton;
  NAButton* epsButton;
  NAButton* svgButton;
  NAButton* pdfButton;
  NAButton* printButton;

  NASpace* gridSettingsSpace;
  NACheckBox* borderCheckBox;
  NACheckBox* gridCheckBox;
  NACheckBox* symmetricCheckBox;

  NASpace* distanceSettingsSpace;
  NALabel* marginLabel;
  NASlider* marginSlider;
  NATextField* marginTextField;
  NALabel* paddingXLabel;
  NASlider* paddingXSlider;
  NATextField* paddingXTextField;
  NALabel* paddingYLabel;
  NASlider* paddingYSlider;
  NATextField* paddingYTextField;

  NASpace* fontSettingsSpace;
  NALabel* fontLabel;
  NASelect* fontPopup;
  NAMenuItem* fontAndaleMono;
  NAMenuItem* fontCourier;
  NAMenuItem* fontCourierNew;
  NAMenuItem* fontMenlo;
  NAMenuItem* fontMonaco;

  NASpace* colorSettingsSpace;
  NALabel* colorspaceLabel;
  NARadio* rgbRadio;
  NARadio* cmykRadio;

  NASpace* textSettingsSpace;
  NALabel* compressHeightLabel;
  NACheckBox* compressHeightCheckBox;
  NALabel* addCommentsLabel;
  NACheckBox* addCommentsCheckBox;
  NASelect* commentsPopup;
  NAMenuItem* commentsItemDoubleSlash;
  NAMenuItem* commentsItemTripleSlash;
  NAMenuItem* commentsItemSlashStar;
  NAMenuItem* commentsItemSlashDoubleStar;
  NAMenuItem* commentsItemSlashStarExclamation;
  NAMenuItem* commentsItemHash;
  NAMenuItem* commentsItemPercent;
  NAMenuItem* commentsItemExclamation;
  NAMenuItem* commentsItemREM;
  NAMenuItem* commentsItemApostroph;

  NASpace* printSettingsSpace;
  NARadio* printFitOnOnePageRadio;
  NARadio* printOnMultiplePagesRadio;

  NATextBox* textBox;
  NAOpenGLSpace* exportPreviewOpenGL;
  NAMetalSpace* exportPreviewMetal;
  
  KaroOutputContext* textContext;
  KaroOutputContext* openGLContext;
  KaroOutputContext* metalContext;

  NASpace* footerSpace;

  NAButton* cancelButton;
  NAButton* submitButton;
};

typedef struct Karo_ExportStates Karo_ExportStates;
struct Karo_ExportStates{
  NABool borderVisibleEnabled;
  NABool borderVisible;
  NABool gridVisibleEnabled;
  NABool gridVisible;
  NABool useSymmetryEnabled;
  NABool useSymmetry;

  NABool marginEnabled;
  double margin;
  NABool paddingEnabled;
  double paddingX;
  double paddingY;
  
  NABool colorSpaceVisible;
  NABool useCMYK;
  NABool paginationSpaceVisible;
  KaroPagination pagination;
  
  KaroMonospaceFont font;
  NABool textSpaceVisible;
  NABool compressHeight;
  NABool addComments;
  KaroCommentType commentType;
};




static KARO_HDEF void karo_ReshapeExportController(KaroExportController* con);



KARO_HDEF void karo_UpdateExportControllerWithMessage(NAMessage message) {
  karoUpdateExportController(message.reciever);
}



Karo_ExportStates karo_GetExportStates(const KaroExporter* exporter) {
  Karo_ExportStates states;
  KaroExportFormat exportFormat = karoGetPrefsExportFormat();
  NABool borderVisible = karoGetExporterBorderVisible(exporter);
  NABool gridVisible = karoGetExporterGridVisible(exporter);
  NABool useSymmetry = karoGetExporterUseSymmetry(exporter);
  double margin = karoGetExporterMargin(exporter);
  double paddingX = karoGetExporterPaddingX(exporter);
  double paddingY = karoGetExporterPaddingY(exporter);
  KaroMonospaceFont font = karoGetExporterFont(exporter);
  NABool useCMYK = karoGetExporterUseCMYK(exporter);
  KaroPagination pagination = karoGetExporterPagination(exporter);
  NABool compressHeight = karoGetExporterCompressHeight(exporter);
  NABool addComments = karoGetExporterAddComments(exporter);
  KaroCommentType commentType = karoGetExporterCommentType(exporter);
  
  states.borderVisibleEnabled = exportFormat != KARO_EXPORT_FORMAT_PRINT;
  states.borderVisible = states.borderVisibleEnabled && borderVisible;
  states.gridVisibleEnabled = exportFormat != KARO_EXPORT_FORMAT_TXT;
  states.gridVisible = states.gridVisibleEnabled && gridVisible;
  states.useSymmetryEnabled = states.gridVisible && exportFormat != KARO_EXPORT_FORMAT_PRINT;
  states.useSymmetry = states.useSymmetryEnabled && useSymmetry;
  
  states.marginEnabled = exportFormat != KARO_EXPORT_FORMAT_PRINT;
  states.margin = states.marginEnabled ? margin : 0.;
  states.paddingEnabled = states.borderVisible || states.gridVisible;
  states.paddingX = states.paddingEnabled ? paddingX : 0.;
  states.paddingY = states.paddingEnabled ? paddingY : 0.;
   
  states.colorSpaceVisible = exportFormat != KARO_EXPORT_FORMAT_TXT && exportFormat != KARO_EXPORT_FORMAT_SVG;
  states.useCMYK = states.colorSpaceVisible && useCMYK;
  states.paginationSpaceVisible = exportFormat == KARO_EXPORT_FORMAT_PRINT;
  states.pagination = states.paginationSpaceVisible ? pagination : KARO_PAGINATION_FIT_ON_ONE_PAGE;
  
  states.font = font;
  states.textSpaceVisible = exportFormat == KARO_EXPORT_FORMAT_TXT;
  states.compressHeight = states.textSpaceVisible && compressHeight;
  states.addComments = states.textSpaceVisible && addComments;
  states.commentType = states.addComments ? commentType : KARO_COMMENT_TYPE_NONE;

  return states;
}



void computeRectsOfWorkBounds(const KaroDocument* doc, NARecti64 workBounds, NARect* marginRect, NARect* paddingRect, NARect* contentRect) {
  if(!doc) {return;}

  const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
  const KaroExporter* exporter = karoGetDocumentExporter(doc);
  Karo_ExportStates states = karo_GetExportStates(exporter);
  
  KaroRasterAspect aspect = karoGetCanvasRasterAspect(canvas);
  KaroGridType gridType = karoGetCanvasGridType(canvas);

  NASize hakaSize = karoGetRasterAspectHakaSize(aspect, karoGetCanvasGridSpacing(canvas));

  // Adjust the rect for symmetry
  if(states.useSymmetry) {
    if(aspect == KARO_RASTER_ASPECT_PORTRAIT && gridType == KARO_GRID_TYPE_COMBS) {
    }else{
      if((workBounds.pos.x % 2)) {
        workBounds.pos.x--;
        workBounds.size.width++;
      }
      if(!(workBounds.size.width % 2)) {
        workBounds.size.width++;
      }
    }
    if(aspect == KARO_RASTER_ASPECT_LANDSCAPE && gridType == KARO_GRID_TYPE_COMBS) {
    }else{
      if((workBounds.pos.y % 2)) {
        workBounds.pos.y--;
        workBounds.size.height++;
      }
      if(!(workBounds.size.height % 2)) {
        workBounds.size.height++;
      }
    }
  }
  
  // Make a continuous rect out of this.
  *contentRect = naMakeRectSE(
    workBounds.pos.x * hakaSize.width,
    workBounds.pos.y * hakaSize.height,
    (workBounds.size.width - 1) * hakaSize.width,
    (workBounds.size.height - 1) * hakaSize.height);

  // Add the padding
  naFillRectWithCopy(paddingRect, contentRect);
  paddingRect->pos.x -= states.paddingX * 2. * hakaSize.width;
  paddingRect->pos.y -= states.paddingY * 2. * hakaSize.height;
  paddingRect->size.width += states.paddingX * 4. * hakaSize.width;
  paddingRect->size.height += states.paddingY * 4. * hakaSize.height;

  // Add the margin
  naFillRectWithCopy(marginRect, paddingRect);
  marginRect->pos.x -= states.margin * 2. * hakaSize.width;
  marginRect->pos.y -= states.margin * 2. * hakaSize.height;
  marginRect->size.width += states.margin * 4. * hakaSize.width;
  marginRect->size.height += states.margin * 4. * hakaSize.height;
}



NABool karoPerformExport(NABool doPerform, const NAArray* urls, const void* data) {
  KaroExportController* con = (KaroExportController*)data;
  if(!con->zone) {return NA_FALSE;}

  #if NA_DEBUG
    if(naGetArrayCount(urls) != 1)
      naError("Only one url is allowed");
  #endif
  const NAUTF8Char* const * url = naGetArrayElementConst(urls, 0);

  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(work);
  const KaroExporter* exporter = karoGetDocumentExporter(doc);
  Karo_ExportStates states = karo_GetExportStates(exporter);
  const KaroLayer* layer = karoGetWorkLayerConst(work);
  KaroExportFormat exportFormat = karoGetPrefsExportFormat();

  NAFile* outFile = NA_NULL;
  if(doPerform) {
    outFile = naCreateFileWritingUrl(*url, NA_FILEMODE_DEFAULT);
    if(outFile) {
      NARecti64 workBounds = karoGetWorkBounds(work);
      KaroDrawTarget drawTarget;

      if       (exportFormat == KARO_EXPORT_FORMAT_PDF) {
        drawTarget = KARO_DRAW_TARGET_PDF;
      }else if (exportFormat == KARO_EXPORT_FORMAT_EPS) {
        drawTarget = KARO_DRAW_TARGET_EPS;
      }else if (exportFormat == KARO_EXPORT_FORMAT_SVG) {
        drawTarget = KARO_DRAW_TARGET_SVG;
      }else if (exportFormat == KARO_EXPORT_FORMAT_TXT) {
        drawTarget = KARO_DRAW_TARGET_TXT;
      }else{
        #ifndef NDEBUG
          karoError("Invalid export format");
        #endif
        drawTarget = KARO_DRAW_TARGET_PDF;
      }

      NARect marginRect;
      NARect paddingRect;
      NARect contentRect;
      computeRectsOfWorkBounds(doc, workBounds, &marginRect, &paddingRect, &contentRect);

      karoTick();
      KaroOutputContext* context;
      
      NABool exportCMYK = karoGetExporterUseCMYK(exporter);
      NABool errorOccured = NA_FALSE;

      if(exportFormat == KARO_EXPORT_FORMAT_PDF) {
        context = karoAllocOutputContext(
          drawTarget,
          NA_NULL,
          exportCMYK);
      }else if(exportFormat == KARO_EXPORT_FORMAT_EPS) {
        context = karoAllocOutputContext(
          drawTarget,
          NA_NULL,
          exportCMYK);
      }else if(exportFormat == KARO_EXPORT_FORMAT_SVG) {
        context = karoAllocOutputContext(
          drawTarget,
          NA_NULL,
          NA_FALSE);
      }else if(exportFormat == KARO_EXPORT_FORMAT_TXT) {
        context = karoAllocOutputContext(
          drawTarget,
          NA_NULL,
          exportCMYK);
      }else{
        #ifndef NDEBUG
          karoCrash("Invalid export format");
        #else
          errorOccured = NA_TRUE;
          context = NA_NULL;
        #endif
      }

      karoActivateOutputContext(context, marginRect);

      if(!errorOccured) {
        karoSetOutputContextEnvironmentSettings(
          context,
          karoGetDocumentCanvas(doc),
          karoGetDocumentExporter(doc));

        karoTick();
        karoStartOutputContextPage(context, naMakeRectS(0, 0, 1, 1), NA_NULL);

        if(states.gridVisible) {
          const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
          NARecti64 gridRecti64 = naMakeRecti64Combination(
            naMakePosi64((int64)naFloor(paddingRect.pos.x),
                       (int64)naFloor(paddingRect.pos.y)),
            naMakePosi64((int64)naCeil(naGetRectEndX(paddingRect)),
                       (int64)naCeil(naGetRectEndY(paddingRect))));
          karoSetOutputContextLineWidth(context, 1.);
          karoSetOutputContextClipRect(context, &paddingRect);
          karoDrawCanvasGrid(
            context,
            canvas,
            naMakeRectS((double)gridRecti64.pos.x, (double)gridRecti64.pos.y, (double)gridRecti64.size.width, (double)gridRecti64.size.height),
            exportCMYK ? 1. : KARO_RULER_OPACITY_DEFAULT,
            0.);
          karoSetOutputContextClipRect(context, NA_NULL);
        }
        
        if(states.borderVisible) {
          karoSetOutputContextFillColorId(context, KARO_COLOR_TRANSPARENT);
          karoSetOutputContextStrokeColorId(context, KARO_COLOR_GRID_STRONG);
          karoSetOutputContextLineWidth(context, 1.);

          karoDrawRect(context, naMakeBorder2D(
            paddingRect.pos.x,
            naGetRectEndX(paddingRect),
            paddingRect.pos.y,
            naGetRectEndY(paddingRect)));
        }

        karoDrawLayerInRecti(layer, NA_NULL, context, doc, NA_FALSE);
        
        karoEndOutputContextPage(context);
        karoEmitOutputContextToFile(context, outFile);

        if(!errorOccured) {
          karoDeactivateOutputContext(context);
          karoDeallocOutputContext(context);
        }
      }
    }else{
      #ifndef NDEBUG
        karoError("File can not be created");
      #endif
    }
  }
  if(outFile) {naRelease(outFile);}
  karoSetWorkInteractionStatus(work, KARO_INTERACTION_STATUS_WORK_READY);
  
  return NA_TRUE;
}



KARO_HDEF void karoPressExport(KaroExportController* con) {
  if(!con->zone) {return;}

  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(work);

  karoSetWorkProgress(work, karoTranslate(KaroProgressExportingDocument));
  karoSetWorkInteractionStatus(work, KARO_INTERACTION_STATUS_PROGRESS);

  naRunNotifier();

  KaroExportFormat exportFormat = karoGetPrefsExportFormat();
  const NAUTF8Char* allowedFileSuffix;
  switch(exportFormat) {
  case KARO_EXPORT_FORMAT_PDF: allowedFileSuffix = "pdf"; break;
  case KARO_EXPORT_FORMAT_EPS: allowedFileSuffix = "eps"; break;
  case KARO_EXPORT_FORMAT_SVG: allowedFileSuffix = "svg"; break;
  case KARO_EXPORT_FORMAT_TXT: allowedFileSuffix = "txt"; break;
  default: allowedFileSuffix = "pdf";
  }

  naPresentFilePanel(
    NA_FALSE,
    karoGetDocumentBaseName(doc),
    allowedFileSuffix,
    karoPerformExport,
    con);   

  karoSetWorkInteractionStatus(work, KARO_INTERACTION_STATUS_WORK_READY);
}


KARO_HDEF void karoPressPrint(KaroExportController* con) {
  if(!con->zone) {return;}

  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  
  karoFinishWorkToolActions(work);

  karoSetWorkProgress(work, karoTranslate(KaroProgressPrintingDocument));
  karoSetWorkInteractionStatus(work, KARO_INTERACTION_STATUS_PROGRESS);

  // This function is not returning until the print dialog disappears.
  // Therefore, the notifier must run manually.
  naRunNotifier();

  karoPrintWork(work);

  karoSetWorkInteractionStatus(work, KARO_INTERACTION_STATUS_WORK_READY);
}


KARO_HDEF void karo_PressFormatButton(NAReaction reaction) {
  KaroExportController* con = reaction.controller;

  if (reaction.uiElement == con->txtButton) {
    karoSetPrefsExportFormat(KARO_EXPORT_FORMAT_TXT);
  }else if (reaction.uiElement == con->epsButton) {
    karoSetPrefsExportFormat(KARO_EXPORT_FORMAT_EPS);
  }else if (reaction.uiElement == con->svgButton) {
    karoSetPrefsExportFormat(KARO_EXPORT_FORMAT_SVG);
  }else if (reaction.uiElement == con->pdfButton) {
    karoSetPrefsExportFormat(KARO_EXPORT_FORMAT_PDF);
  }else if (reaction.uiElement == con->printButton) {
    karoSetPrefsExportFormat(KARO_EXPORT_FORMAT_PRINT);
  }

  karo_ReshapeExportController(con);
  karoUpdateExportController(con);
}



KARO_HDEF void karoChangeExportMarginPaddingTemporary(NAReaction reaction) {
  KaroExportController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  const KaroExporter* oldExporter = karoGetDocumentExporter(karoGetWorkDocumentConst(work));
  KaroExporter* tempExporter = karoNewExporterWithExporter(oldExporter);

  if(reaction.uiElement == con->marginSlider) {
    double margin = naGetSliderValue(con->marginSlider);
    karoSetExporterMargin(tempExporter, margin);
  }else if(reaction.uiElement == con->paddingXSlider) {
    double paddingX = naGetSliderValue(con->paddingXSlider);
    karoSetExporterPaddingX(tempExporter, paddingX);
  }else if(reaction.uiElement == con->paddingYSlider) {
    double paddingY = naGetSliderValue(con->paddingYSlider);
    karoSetExporterPaddingY(tempExporter, paddingY);
  }else{
    #ifndef NDEBUG
      karoCrash("Invalid slider given");
    #endif
  }
  
  karoSetWorkExporterTemporary(work, tempExporter);

  naPublish(
    karoGetWorkDocumentMutable(work),
    karoGetDocumentTopic(),
    exporterChanged,
    NA_NULL);

  // The slider does not trigger the main loop. Therefore, the notifier must
  // run manually.
  naRunNotifier();
}



KARO_HDEF void karoChangeExportMarginPaddingFinished(NAReaction reaction) {
  KaroExportController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  KaroDocument* doc = karoGetWorkDocumentMutable(work);
  const KaroExporter* oldExporter = karoGetDocumentExporter(doc);

  double newValue = 0.;
  double oldValue = 0.;
  typedef void(*SetterFunc)(KaroExporter*, double);
  SetterFunc setterFunc = NA_NULL;

  if(reaction.uiElement == con->marginSlider) {
    newValue = naGetSliderValue(con->marginSlider);
    oldValue = naGetSliderStaticValue(con->marginSlider);
    setterFunc = karoSetExporterMargin;
  }else if(reaction.uiElement == con->paddingXSlider) {
    newValue = naGetSliderValue(con->paddingXSlider);
    oldValue = naGetSliderStaticValue(con->paddingXSlider);
    setterFunc = karoSetExporterPaddingX;
  }else if(reaction.uiElement == con->paddingYSlider) {
    newValue = naGetSliderValue(con->paddingYSlider);
    oldValue = naGetSliderStaticValue(con->paddingYSlider);
    setterFunc = karoSetExporterPaddingY;
  }else{
    #ifndef NDEBUG
      karoCrash("Invalid slider given");
    #else
      return;
    #endif
  }
  
  if(oldValue != newValue) {
    // Reset the temp value from before.
    KaroExporter* tempExporter = karoNewExporterWithExporter(oldExporter);
    setterFunc(tempExporter, oldValue);
    karoSetWorkExporterTemporary(work, tempExporter);
    // Then, set the real new value.
    KaroExporter* newExporter = karoNewExporterWithExporter(tempExporter);
    setterFunc(newExporter, newValue);
    karoCommitWorkCommand(work, karoNewSetExporterCmd(doc, newExporter));
  }
}



KARO_HDEF void karoChangeExportMarginPaddingTextField(NAReaction reaction) {
  KaroExportController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  KaroDocument* doc = karoGetWorkDocumentMutable(work);
  const KaroExporter* oldExporter = karoGetDocumentExporter(karoGetWorkDocumentConst(work));

  NAString* valueString = NA_NULL;
  double oldValue = 0.;
  typedef void(*SetterFunc)(KaroExporter*, double);
  SetterFunc setterFunc = NA_NULL;

  if(reaction.uiElement == con->marginTextField) {
    valueString = naNewStringWithTextFieldText(con->marginTextField);
    oldValue = karoGetExporterMargin(oldExporter);
    setterFunc = karoSetExporterMargin;
  }else if(reaction.uiElement == con->paddingXTextField) {
    valueString = naNewStringWithTextFieldText(con->paddingXTextField);
    oldValue = karoGetExporterPaddingX(oldExporter);
    setterFunc = karoSetExporterPaddingX;
  }else if(reaction.uiElement == con->paddingYTextField) {
    valueString = naNewStringWithTextFieldText(con->paddingYTextField);
    oldValue = karoGetExporterPaddingY(oldExporter);
    setterFunc = karoSetExporterPaddingY;
  }else{
    #ifndef NDEBUG
      karoCrash("Invalid slider given");
    #else
      return;
    #endif
  }
  double newValue = atof(naGetStringUTF8Pointer(valueString));
  naDelete(valueString);
  
  if(oldValue != newValue) {
    KaroExporter* newExporter = karoNewExporterWithExporter(oldExporter);
    setterFunc(newExporter, newValue);
    karoCommitWorkCommand(work, karoNewSetExporterCmd(doc, newExporter));
  }
}



KARO_HDEF void karoExportColorRadioPressed(NAReaction reaction) {
  KaroExportController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  KaroDocument* doc = karoGetWorkDocumentMutable(work);

  const KaroExporter* oldExporter = karoGetDocumentExporter(doc);
  NABool newUseCMYK = reaction.uiElement == con->cmykRadio;
    
  if(newUseCMYK != karoGetExporterUseCMYK(oldExporter)) {
    KaroExporter* newExporter = karoNewExporterWithExporter(oldExporter);
    karoSetExporterUseCMYK(newExporter, newUseCMYK);
    karoCommitWorkCommand(work, karoNewSetExporterCmd(doc, newExporter));
  }
}



KARO_HDEF void karoExportFontSelected(NAReaction reaction) {
  KaroExportController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroMonospaceFont font = KARO_MONOSPACE_FONT_COURIER;
  if(reaction.uiElement == con->fontAndaleMono) {
    font = KARO_MONOSPACE_FONT_ANDALE_MONO;
  }else if(reaction.uiElement == con->fontCourier) {
    font = KARO_MONOSPACE_FONT_COURIER;
  }else if(reaction.uiElement == con->fontCourierNew) {
    font = KARO_MONOSPACE_FONT_COURIER_NEW;
  }else if(reaction.uiElement == con->fontMenlo) {
    font = KARO_MONOSPACE_FONT_MENLO;
  }else if(reaction.uiElement == con->fontMonaco) {
    font = KARO_MONOSPACE_FONT_MONACO;
  }else{
    #ifndef NDEBUG
      karoCrash("Invalid uielement given");
    #endif
  }

  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  KaroDocument* doc = karoGetWorkDocumentMutable(work);
  const KaroExporter* oldExporter = karoGetDocumentExporter(doc);
  if(karoGetExporterFont(oldExporter) != font) {
    KaroExporter* newExporter = karoNewExporterWithExporter(oldExporter);
    karoSetExporterFont(newExporter, font);
    karoCommitWorkCommand(work, karoNewSetExporterCmd(doc, newExporter));
  }
}


KARO_HDEF void karoExportCheckBoxPressed(NAReaction reaction) {
  KaroExportController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  KaroDocument* doc = karoGetWorkDocumentMutable(work);
  const KaroExporter* oldExporter = karoGetDocumentExporter(doc);

  typedef void(*SetterFunc)(KaroExporter*, NABool);
  SetterFunc setterFunc = NA_NULL;
  NABool newValue = NA_TRUE;
  NABool oldValue = NA_TRUE;

  if(reaction.uiElement == con->borderCheckBox) {
    setterFunc = karoSetExporterBorderVisible;
    newValue = naGetCheckBoxState(con->borderCheckBox);
    oldValue = karoGetExporterBorderVisible(oldExporter);
  }else if(reaction.uiElement == con->gridCheckBox) {
    setterFunc = karoSetExporterGridVisible;
    newValue = naGetCheckBoxState(con->gridCheckBox);
    oldValue = karoGetExporterGridVisible(oldExporter);
  }else if(reaction.uiElement == con->symmetricCheckBox) {
    setterFunc = karoSetExporterUseSymmetry;
    newValue = naGetCheckBoxState(con->symmetricCheckBox);
    oldValue = karoGetExporterUseSymmetry(oldExporter);
  }else if(reaction.uiElement == con->compressHeightCheckBox) {
    setterFunc = karoSetExporterCompressHeight;
    newValue = naGetCheckBoxState(con->compressHeightCheckBox);
    oldValue = karoGetExporterCompressHeight(oldExporter);
  }else if(reaction.uiElement == con->addCommentsCheckBox) {
    setterFunc = karoSetExporterAddComments;
    newValue = naGetCheckBoxState(con->addCommentsCheckBox);
    oldValue = karoGetExporterAddComments(oldExporter);
  }else{
    #ifndef NDEBUG
      karoCrash("Invalid checkbox given");
    #endif
  }
  
  if(oldValue != newValue) {
    KaroExporter* newExporter = karoNewExporterWithExporter(oldExporter);
    setterFunc(newExporter, newValue);
    karoCommitWorkCommand(work, karoNewSetExporterCmd(doc, newExporter));
  }
}



KARO_HDEF void karoExportCommentSelected(NAReaction reaction) {
  KaroExportController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroCommentType newType = KARO_COMMENT_TYPE_DOUBLE_SLASH;
  if(reaction.uiElement == con->commentsItemDoubleSlash) {
    newType = KARO_COMMENT_TYPE_DOUBLE_SLASH;
  }else if(reaction.uiElement == con->commentsItemTripleSlash) {
    newType = KARO_COMMENT_TYPE_TRIPLE_SLASH;
  }else if(reaction.uiElement == con->commentsItemSlashStar) {
    newType = KARO_COMMENT_TYPE_SLASH_STAR;
  }else if(reaction.uiElement == con->commentsItemSlashDoubleStar) {
    newType = KARO_COMMENT_TYPE_SLASH_DOUBLE_STAR;
  }else if(reaction.uiElement == con->commentsItemSlashStarExclamation) {
    newType = KARO_COMMENT_TYPE_SLASH_STAR_EXCLAMATION;
  }else if(reaction.uiElement == con->commentsItemHash) {
    newType = KARO_COMMENT_TYPE_HASH;
  }else if(reaction.uiElement == con->commentsItemPercent) {
    newType = KARO_COMMENT_TYPE_PERCENT;
  }else if(reaction.uiElement == con->commentsItemExclamation) {
    newType = KARO_COMMENT_TYPE_EXCLAMATION;
  }else if(reaction.uiElement == con->commentsItemREM) {
    newType = KARO_COMMENT_TYPE_REM;
  }else if(reaction.uiElement == con->commentsItemApostroph) {
    newType = KARO_COMMENT_TYPE_APOSTROPH;

  }else{
    #ifndef NDEBUG
      karoCrash("Invalid entry given");
    #endif
  }
  
  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  KaroDocument* doc = karoGetWorkDocumentMutable(work);
  const KaroExporter* oldExporter = karoGetDocumentExporter(doc);
  if(karoGetExporterCommentType(oldExporter) != newType) {
    KaroExporter* newExporter = karoNewExporterWithExporter(oldExporter);
    karoSetExporterCommentType(newExporter, newType);
    karoCommitWorkCommand(work, karoNewSetExporterCmd(doc, newExporter));
  }
}



KARO_HDEF void karo_PrintPaginationChanged(NAReaction reaction) {
  KaroExportController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroPagination pagination = (reaction.uiElement == con->printFitOnOnePageRadio) ?
    KARO_PAGINATION_FIT_ON_ONE_PAGE :
    KARO_PAGINATION_ON_MULTIPLE_PAGES;

  KaroWork* work = karoGetZoneWorkMutable(con->zone);
  KaroDocument* doc = karoGetWorkDocumentMutable(work);
  const KaroExporter* oldExporter = karoGetDocumentExporter(doc);
  if(karoGetExporterPagination(oldExporter) != pagination) {
    KaroExporter* newExporter = karoNewExporterWithExporter(oldExporter);
    karoSetExporterPagination(newExporter, pagination);
    karoCommitWorkCommand(work, karoNewSetExporterCmd(doc, newExporter));
  }
}



void karoDrawExportedDocumentContent(
  KaroExportController* con,
  NASize viewSize,
  KaroOutputContext* context)
{
  if(!con->zone) {return;}

  NARect canvasRect = naMakeRectS(0, 0, viewSize.width, viewSize.height);

  karoActivateOutputContext(context, canvasRect);

  const KaroWork* work = karoGetZoneWorkConst(con->zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(work);
  if(!doc) {return;}

  const KaroLayer* layer = karoGetWorkLayerConst(work);
  const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
  const KaroExporter* exporter = karoGetDocumentExporter(doc);
  Karo_ExportStates states = karo_GetExportStates(exporter);

  double scaleFactor = karoGetOutputContextScaleFactor(context);

  NARecti64 workBounds = karoGetWorkBounds(work);
  NARect marginRect;
  NARect paddingRect;
  NARect contentRect;
  computeRectsOfWorkBounds(doc, workBounds, &marginRect, &paddingRect, &contentRect);

  double previewBorder = 10;
  NARect pageRect = marginRect;
  if((marginRect.size.width / marginRect.size.height) > ((viewSize.width - previewBorder) / (viewSize.height - previewBorder))) {
    double fractionX = viewSize.width / (viewSize.width - previewBorder);
    pageRect.size.width = marginRect.size.width * fractionX;
    pageRect.size.height = pageRect.size.width * (viewSize.height / viewSize.width);
    karoSetOutputContextZoom(context, (viewSize.width / marginRect.size.width) * scaleFactor);
  }else{
    double fractionY = viewSize.height / (viewSize.height - previewBorder);
    pageRect.size.height = marginRect.size.height * fractionY;
    pageRect.size.width = pageRect.size.height * (viewSize.width / viewSize.height);
    karoSetOutputContextZoom(context, (viewSize.height / marginRect.size.height) * scaleFactor);
  }
  pageRect.pos.x = marginRect.pos.x - (pageRect.size.width - marginRect.size.width) * .5;
  pageRect.pos.y = marginRect.pos.y - (pageRect.size.height - marginRect.size.height) * .5;

  karoTick();

  float backingColor[4] = {1., 1., 1., 1.};
  karoStartOutputContextPage(context, pageRect, backingColor);
  
  // Draw the background
  karoSetOutputContextStrokeColorId(context, KARO_COLOR_TRANSPARENT);
  karoSetOutputContextFillColorId(context, KARO_COLOR_EXPORT_BOUNDS);
  karoDrawRect(context, naMakeBorder2D(
    pageRect.pos.x,
    naGetRectEndX(pageRect),
    pageRect.pos.y,
    naGetRectEndY(pageRect)));
  karoSetOutputContextFillColorId(context, KARO_COLOR_WHITE);
  karoDrawRect(context, naMakeBorder2D(
    marginRect.pos.x,
    naGetRectEndX(marginRect),
    marginRect.pos.y,
    naGetRectEndY(marginRect)));

  if(states.gridVisible) {
    NARecti64 gridRecti64 = naMakeRecti64Combination(
      naMakePosi64((int64)naFloor(paddingRect.pos.x),
                 (int64)naFloor(paddingRect.pos.y)),
      naMakePosi64((int64)naCeil(naGetRectEndX(paddingRect)),
                 (int64)naCeil(naGetRectEndY(paddingRect))));
    karoSetOutputContextLineWidth(context, 1.);
    karoSetOutputContextClipRect(context, &paddingRect);
    karoDrawCanvasGrid(
      context,
      canvas,
      naMakeRectS((double)gridRecti64.pos.x, (double)gridRecti64.pos.y, (double)gridRecti64.size.width, (double)gridRecti64.size.height),
      KARO_RULER_OPACITY_DEFAULT,
      .5);
    karoSetOutputContextClipRect(context, NA_NULL);
  }

  if(states.borderVisible) {
    karoSetOutputContextFillColorId(context, KARO_COLOR_TRANSPARENT);
    karoSetOutputContextStrokeColorId(context, KARO_COLOR_GRID_STRONG);
    karoSetOutputContextLineWidth(context, 1.);
    
    karoDrawRect(context, naMakeBorder2D(
      paddingRect.pos.x,
      naGetRectEndX(paddingRect),
      paddingRect.pos.y,
      naGetRectEndY(paddingRect)));
  }

  karoDrawLayerInRecti(layer, NA_NULL, context, doc, NA_FALSE);

  // Draw a gray border such that clipped contets get overpainted.
  double farCoord = 10000.;
  karoSetOutputContextFillColorId(context, KARO_COLOR_EXPORT_BOUNDS);
  karoSetOutputContextStrokeColorId(context, KARO_COLOR_TRANSPARENT);
  karoDrawRect(context, naMakeBorder2D(
    marginRect.pos.x - farCoord,
    naGetRectEndX(marginRect) + farCoord,
    marginRect.pos.y - farCoord,
    marginRect.pos.y));
  karoDrawRect(context, naMakeBorder2D(
    marginRect.pos.x - farCoord,
    marginRect.pos.x,
    marginRect.pos.y - farCoord,
    naGetRectEndY(marginRect) + farCoord));
  karoDrawRect(context, naMakeBorder2D(
    marginRect.pos.x - farCoord,
    naGetRectEndX(marginRect) + farCoord,
    naGetRectEndY(marginRect),
    naGetRectEndY(marginRect) + farCoord));
  karoDrawRect(context, naMakeBorder2D(
    naGetRectEndX(marginRect),
    naGetRectEndX(marginRect) + farCoord,
    marginRect.pos.y - farCoord,
    naGetRectEndY(marginRect) + farCoord));

  karoEndOutputContextPage(context);
  naSwapOpenGLSpaceBuffer(con->exportPreviewOpenGL);
  
  karoDeactivateOutputContext(context);
}



void karoDrawExportedDocumentContentToText(KaroExportController* con) {
  if(!con->zone) {return;}

  const KaroWork* work = karoGetZoneWorkConst(con->zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(work);
  if(!doc) {return;}

  const KaroExporter* exporter = karoGetDocumentExporter(doc);
  Karo_ExportStates states = karo_GetExportStates(exporter);
  const KaroLayer* layer = karoGetWorkLayerConst(work);

  NARecti64 workBounds = karoGetWorkBounds(work);
  NARect marginRect;
  NARect paddingRect;
  NARect contentRect;
  computeRectsOfWorkBounds(doc, workBounds, &marginRect, &paddingRect, &contentRect);

  karoActivateOutputContext(con->textContext, marginRect);

  karoSetOutputContextComments(con->textContext, states.commentType);
  karoSetOutputContextCompressHeight(con->textContext, states.compressHeight);

  NABuffer* buffer = naCreateBuffer(NA_FALSE);

  karoTick();
  karoStartOutputContextPage(con->textContext, naMakeRectS(0, 0, 1, 1), NA_NULL);
  if(states.borderVisible) {
    karoDrawRect(con->textContext, naMakeBorder2D(
      paddingRect.pos.x,
      naGetRectEndX(paddingRect),
      naGetRectEndY(paddingRect),
      paddingRect.pos.y));
  }
  karoDrawLayerInRecti(layer, NA_NULL, con->textContext, doc, NA_FALSE);
  karoEndOutputContextPage(con->textContext);
  karoEmitOutputContextToBuffer(con->textContext, buffer);
    
  NAString* bufstring = naNewStringWithBufferExtraction(buffer, naGetBufferRange(buffer));
  naSetTextBoxText(con->textBox, naGetStringUTF8Pointer(bufstring));
  naDelete(bufstring);
  
  karoDeactivateOutputContext(con->textContext);
  
  naRelease(buffer);
}



KARO_HDEF void karoDrawExportPreview(NAReaction reaction) {
  KaroExportController* con = reaction.controller;

  KaroGraphicsEngine graphicsEngine = karoGetPrefsGraphicsEngine();
  if(reaction.uiElement == con->exportPreviewOpenGL && graphicsEngine != KARO_GRAPHICS_ENGINE_OPENGL)
    return;
  #if NA_OS == NA_OS_MAC_OS_X
    if(reaction.uiElement == con->exportPreviewMetal && graphicsEngine != KARO_GRAPHICS_ENGINE_METAL)
      return;
  #endif

  if(graphicsEngine == KARO_GRAPHICS_ENGINE_OPENGL) {
    NARect openGLRect = naGetUIElementRect(con->exportPreviewOpenGL);
    karoDrawExportedDocumentContent(con, openGLRect.size, con->openGLContext);
  }
  #if NA_OS == NA_OS_MAC_OS_X
    if(graphicsEngine == KARO_GRAPHICS_ENGINE_METAL) {
      NARect metalRect = naGetUIElementRect(con->exportPreviewMetal);
      karoDrawExportedDocumentContent(con, metalRect.size, con->metalContext);
    }
  #endif
}



void karo_PressExportCancelSubmitButton(NAReaction reaction) {
  KaroExportController* con = reaction.controller;
  if(!con->zone) {return;}

  if(reaction.uiElement == con->cancelButton) {
    NABool autoClose = karoGetPrefsAutoCloseTools();
    karoSetZoneInteractionStatus(con->zone, autoClose ? KARO_INTERACTION_STATUS_CONDENSED : KARO_INTERACTION_STATUS_EXPANDED);
    karoAscendZoneWindow(con->zone);
  }else if(reaction.uiElement == con->submitButton) {
    KaroExportFormat exportFormat = karoGetPrefsExportFormat();
    if(exportFormat == KARO_EXPORT_FORMAT_PRINT) {
      karoPressPrint(con);
    }else{
      karoPressExport(con);
    }
  }
}



static KARO_HDEF void karo_ReshapeExportController(
  KaroExportController* con)
{
  double leftColumnWidth = karoGetUIMetricColumnWidth(7);
  double lineHeight = karoGetUIMetricLineHeight();
  
//  naDebugUIElementLayout(con->space);

  KaroGraphicsEngine graphicsEngine = karoGetPrefsGraphicsEngine();
  KaroExportFormat exportFormat = karoGetPrefsExportFormat();

  double buttonWidth = karoGetUIMetricColumnWidth(7);
  double indentation = karoGetUIMetricIndentation();
  double interMargin = karoGetUIMetricInterMargin();
  double interElemMargin = karoGetUIMetricInterElemMargin();
  NABorder2D titlePadding = karoGetUIMetricTitlePadding();
  titlePadding.begin1 = 0.;
  titlePadding.end1 = 0.;
  NABorder2D sectionPadding = karoGetUIMetricSectionPadding();
  NABorder2D zeroPadding = karoGetUIMetricZeroPadding();
  double pixelReduction = 1;
  double buttonMargin = karoGetBaseButtonMargin() - pixelReduction;
  double width1 = karoGetUIMetricColumnWidth(3);
  double width2 = karoGetUIMetricColumnWidth(6);
  double width3 = karoGetUIMetricColumnWidth(9);
  double width4 = karoGetUIMetricColumnWidth(12);

  double previewWidth = 400.;
  double previewHeight = 365.;

  naBeginLayout(con->space, zeroPadding);

    naAddLayoutSection(KARO_TOOLS_BUTTON_BASE, titlePadding);
    naSetLayoutSectionSpace(con->headerSpace);
      naBeginSubLayout(NA_NULL, zeroPadding, 0, previewWidth);
        naAddLayoutSection(NA_LAYOUT_MIN, zeroPadding);
          naAddLayoutElement(NA_NULL, 0, NA_LAYOUT_GROW);
          naAddLayoutElement(con->txtButton, 0, KARO_TOOLS_BUTTON_BASE);
          naSetLayoutElementContentSize(KARO_TOOLS_BUTTON_BASE, KARO_TOOLS_BUTTON_BASE);
          naAddLayoutElement(con->epsButton, buttonMargin, KARO_TOOLS_BUTTON_BASE);
          naSetLayoutElementContentSize(KARO_TOOLS_BUTTON_BASE, KARO_TOOLS_BUTTON_BASE);
          naAddLayoutElement(con->svgButton, buttonMargin, KARO_TOOLS_BUTTON_BASE);
          naSetLayoutElementContentSize(KARO_TOOLS_BUTTON_BASE, KARO_TOOLS_BUTTON_BASE);
          naAddLayoutElement(con->pdfButton, buttonMargin, KARO_TOOLS_BUTTON_BASE);
          naSetLayoutElementContentSize(KARO_TOOLS_BUTTON_BASE, KARO_TOOLS_BUTTON_BASE);
          naAddLayoutElement(con->printButton, buttonMargin, KARO_TOOLS_BUTTON_BASE);
          naSetLayoutElementContentSize(KARO_TOOLS_BUTTON_BASE, KARO_TOOLS_BUTTON_BASE);
          naAddLayoutElement(NA_NULL, 0, NA_LAYOUT_GROW);
      naEndLayout();

      naAddLayoutElement(con->titleLabel, 0, NA_LAYOUT_GROW);

    naAddLayoutSection(NA_LAYOUT_MIN, zeroPadding);
      if(exportFormat == KARO_EXPORT_FORMAT_TXT) {
        naAddLayoutElement(con->textBox, 0, previewWidth);
        naSetLayoutElementContentSize(previewWidth, previewHeight);
      }else{
        if(graphicsEngine == KARO_GRAPHICS_ENGINE_OPENGL) {
          naAddLayoutElement(con->exportPreviewOpenGL, 0, previewWidth);
          naSetLayoutElementContentSize(previewWidth, previewHeight);
        }else{
          naAddLayoutElement(con->exportPreviewMetal, 0., previewWidth);
          naSetLayoutElementContentSize(previewWidth, previewHeight);
        }
      }

      naBeginSubLayout(NA_NULL, zeroPadding, 0, NA_LAYOUT_GROW);
  
      naAddLayoutSection(NA_LAYOUT_MIN, sectionPadding);
        naSetLayoutSectionSpace(con->gridSettingsSpace);
          naAddLayoutElement(NA_NULL, 0, leftColumnWidth);
          naBeginSubLayout(NA_NULL, zeroPadding, interMargin, NA_LAYOUT_GROW);
            naAddLayoutSection(lineHeight, zeroPadding);
              naAddLayoutElement(con->borderCheckBox, 0, width3);
            naAddLayoutSection(lineHeight, zeroPadding);
              naAddLayoutElement(con->gridCheckBox, 0, width3);
            naAddLayoutSection(lineHeight, zeroPadding);
              naAddLayoutElement(con->symmetricCheckBox, indentation, width3);
          naEndLayout();

        naAddLayoutSection(NA_LAYOUT_MIN, sectionPadding);
        naSetLayoutSectionSpace(con->distanceSettingsSpace);
          naBeginSubLayout(NA_NULL, zeroPadding, 0, NA_LAYOUT_GROW);
            naAddLayoutSection(lineHeight, zeroPadding);
              naAddLayoutElement(con->marginLabel, 0, leftColumnWidth);
              naAddLayoutElement(con->marginSlider, interMargin, width3);
              naAddLayoutElement(con->marginTextField, interElemMargin, width1);
            naAddLayoutSection(lineHeight, zeroPadding);
              naAddLayoutElement(con->paddingXLabel, 0, leftColumnWidth);
              naAddLayoutElement(con->paddingXSlider, interMargin, width3);
              naAddLayoutElement(con->paddingXTextField, interElemMargin, width1);
            naAddLayoutSection(lineHeight, zeroPadding);
              naAddLayoutElement(con->paddingYLabel, 0, leftColumnWidth);
              naAddLayoutElement(con->paddingYSlider, interMargin, width3);
              naAddLayoutElement(con->paddingYTextField, interElemMargin, width1);
          naEndLayout();

        naAddLayoutSection(lineHeight, sectionPadding);
        naSetLayoutSectionSpace(con->fontSettingsSpace);
          naAddLayoutElement(con->fontLabel, 0, leftColumnWidth);
          naAddLayoutElement(con->fontPopup, interMargin, width3);
        
        if(exportFormat == KARO_EXPORT_FORMAT_EPS || exportFormat == KARO_EXPORT_FORMAT_PDF || exportFormat == KARO_EXPORT_FORMAT_PRINT) {
          naAddLayoutSection(lineHeight, sectionPadding);
          naSetLayoutSectionSpace(con->colorSettingsSpace);
            naAddLayoutElement(con->colorspaceLabel, 0, leftColumnWidth);
            naAddLayoutElement(con->rgbRadio, interMargin, width2);
            naAddLayoutElement(con->cmykRadio, interElemMargin, width2);
        }
        
        if(exportFormat == KARO_EXPORT_FORMAT_PRINT) {
          naAddLayoutSection(NA_LAYOUT_MIN, sectionPadding);
          naSetLayoutSectionSpace(con->printSettingsSpace);
            naAddLayoutElement(NA_NULL, 0, leftColumnWidth);
            naBeginSubLayout(NA_NULL, zeroPadding, 0, NA_LAYOUT_GROW);
              naAddLayoutSection(lineHeight, zeroPadding);
                naAddLayoutElement(con->printFitOnOnePageRadio, interMargin, width4);
              naAddLayoutSection(lineHeight, zeroPadding);
                naAddLayoutElement(con->printOnMultiplePagesRadio, interMargin, width4);
            naEndLayout();
        }
      
        if(exportFormat == KARO_EXPORT_FORMAT_TXT) {
          naAddLayoutSection(NA_LAYOUT_MIN, sectionPadding);
          naSetLayoutSectionSpace(con->textSettingsSpace);
            naBeginSubLayout(NA_NULL, zeroPadding, 0, NA_LAYOUT_GROW);
              naAddLayoutSection(lineHeight, zeroPadding);
                naAddLayoutElement(con->compressHeightLabel, 0, leftColumnWidth);
                naAddLayoutElement(con->compressHeightCheckBox, interMargin, width4);
              naAddLayoutSection(lineHeight, zeroPadding);
                naAddLayoutElement(con->addCommentsLabel, 0, leftColumnWidth);
                naAddLayoutElement(con->addCommentsCheckBox, interMargin, width2);
                naAddLayoutElement(con->commentsPopup, interElemMargin, width2);
            naEndLayout();
        }

      naEndLayout();
            
    naAddLayoutSection(lineHeight, sectionPadding);
      naAddLayoutElement(NA_NULL, 0, NA_LAYOUT_GROW);
        naAddLayoutElement(con->cancelButton, 0, buttonWidth);
        naAddLayoutElement(con->submitButton, interElemMargin, buttonWidth);
      naAddLayoutElement(NA_NULL, 0, NA_LAYOUT_GROW);
  naEndLayout();
}



KARO_DEF KaroExportController* karoAllocExportController() {
  KaroExportController* con = naAlloc(KaroExportController);

  con->zone = NA_NULL;

  con->space = naNewSpace();

  con->headerSpace = naNewSpace();
  naSetSpaceAlternateBackground(con->headerSpace, NA_TRUE);

  NAFont* titleFont = naCreateFontWithPreset(NA_FONT_KIND_TITLE, NA_FONT_SIZE_DEFAULT);
  con->titleLabel = naNewLabel(NA_NULL);
  naSetLabelFont(con->titleLabel, titleFont);
  naSetLabelTextAlignment(con->titleLabel, NA_ALIGNMENT_CENTER);
  naSetLabelSelectable(con->titleLabel, NA_FALSE);
  naRelease(titleFont);

  

  con->formatButtonsSpace = naNewSpace();
  naSetSpaceAlternateBackground(con->formatButtonsSpace, NA_TRUE);
  con->txtButton = naNewImageStateButton(
    karoGetExportImageSet(KARO_EXPORT_ASSET_TXT, NA_FALSE),
    karoGetExportImageSet(KARO_EXPORT_ASSET_TXT, NA_TRUE));
  con->epsButton = naNewImageStateButton(
    karoGetExportImageSet(KARO_EXPORT_ASSET_EPS, NA_FALSE),
    karoGetExportImageSet(KARO_EXPORT_ASSET_EPS, NA_TRUE));
  con->svgButton = naNewImageStateButton(
    karoGetExportImageSet(KARO_EXPORT_ASSET_SVG, NA_FALSE),
    karoGetExportImageSet(KARO_EXPORT_ASSET_SVG, NA_TRUE));
  con->pdfButton = naNewImageStateButton(
    karoGetExportImageSet(KARO_EXPORT_ASSET_PDF, NA_FALSE),
    karoGetExportImageSet(KARO_EXPORT_ASSET_PDF, NA_TRUE));
  con->printButton = naNewImageStateButton(
    karoGetExportImageSet(KARO_EXPORT_ASSET_PRINT, NA_FALSE),
    karoGetExportImageSet(KARO_EXPORT_ASSET_PRINT, NA_TRUE));

  con->gridSettingsSpace = naNewSpace();
  naSetSpaceAlternateBackground(con->gridSettingsSpace, NA_FALSE);
  con->borderCheckBox = naNewCheckBox(NA_NULL);
  con->gridCheckBox = naNewCheckBox(NA_NULL);
  con->symmetricCheckBox = naNewCheckBox(NA_NULL);

  con->distanceSettingsSpace = naNewSpace();
  naSetSpaceAlternateBackground(con->distanceSettingsSpace, NA_TRUE);

  con->marginLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->marginLabel, NA_ALIGNMENT_END);
  con->marginSlider = naNewSlider();
  naSetSliderRange(con->marginSlider, 0., 5., 11);
  con->marginTextField = naNewTextField();

  con->paddingXLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->paddingXLabel, NA_ALIGNMENT_END);
  naSetLabelTextAlignment(con->paddingXLabel, NA_ALIGNMENT_END);
  con->paddingXSlider = naNewSlider();
  naSetSliderRange(con->paddingXSlider, 0., 5., 11);
  con->paddingXTextField = naNewTextField();

  con->paddingYLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->paddingYLabel, NA_ALIGNMENT_END);
  naSetLabelTextAlignment(con->paddingYLabel, NA_ALIGNMENT_END);
  con->paddingYSlider = naNewSlider();
  naSetSliderRange(con->paddingYSlider, 0., 5., 11);
  con->paddingYTextField = naNewTextField();

  con->fontSettingsSpace = naNewSpace();
  naSetSpaceAlternateBackground(con->fontSettingsSpace, NA_FALSE);
  con->fontLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->fontLabel, NA_ALIGNMENT_END);
  con->fontPopup = naNewSelect();
  con->fontAndaleMono = naNewMenuItem(karo_font_titles[KARO_MONOSPACE_FONT_ANDALE_MONO], NA_NULL);
  con->fontCourier = naNewMenuItem(karo_font_titles[KARO_MONOSPACE_FONT_COURIER], NA_NULL);
  con->fontCourierNew = naNewMenuItem(karo_font_titles[KARO_MONOSPACE_FONT_COURIER_NEW], NA_NULL);
  con->fontMenlo = naNewMenuItem(karo_font_titles[KARO_MONOSPACE_FONT_MENLO], NA_NULL);
  con->fontMonaco = naNewMenuItem(karo_font_titles[KARO_MONOSPACE_FONT_MONACO], NA_NULL);
  naAddSelectMenuItem(con->fontPopup, con->fontAndaleMono, NA_NULL);
  naAddSelectMenuItem(con->fontPopup, con->fontCourier, NA_NULL);
  naAddSelectMenuItem(con->fontPopup, con->fontCourierNew, NA_NULL);
  naAddSelectMenuItem(con->fontPopup, con->fontMenlo, NA_NULL);
  naAddSelectMenuItem(con->fontPopup, con->fontMonaco, NA_NULL);

  con->colorSettingsSpace = naNewSpace();
  naSetSpaceAlternateBackground(con->colorSettingsSpace, NA_TRUE);
  con->colorspaceLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->colorspaceLabel, NA_ALIGNMENT_END);
  con->rgbRadio = naNewRadio(NA_NULL);
  con->cmykRadio = naNewRadio(NA_NULL);

  con->textSettingsSpace = naNewSpace();
  naSetSpaceAlternateBackground(con->textSettingsSpace, NA_TRUE);
  con->compressHeightLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->compressHeightLabel, NA_ALIGNMENT_END);
  con->compressHeightCheckBox = naNewCheckBox(NA_NULL);
  con->addCommentsLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->addCommentsLabel, NA_ALIGNMENT_END);
  con->addCommentsCheckBox = naNewCheckBox(NA_NULL);
  con->commentsPopup = naNewSelect();
  con->commentsItemDoubleSlash = naNewMenuItem(NA_NULL, NA_NULL);
  con->commentsItemTripleSlash = naNewMenuItem(NA_NULL, NA_NULL);
  con->commentsItemSlashStar = naNewMenuItem(NA_NULL, NA_NULL);
  con->commentsItemSlashDoubleStar = naNewMenuItem(NA_NULL, NA_NULL);
  con->commentsItemSlashStarExclamation = naNewMenuItem(NA_NULL, NA_NULL);
  con->commentsItemHash = naNewMenuItem(NA_NULL, NA_NULL);
  con->commentsItemPercent = naNewMenuItem(NA_NULL, NA_NULL);
  con->commentsItemExclamation = naNewMenuItem(NA_NULL, NA_NULL);
  con->commentsItemREM = naNewMenuItem(NA_NULL, NA_NULL);
  con->commentsItemApostroph = naNewMenuItem(NA_NULL, NA_NULL);
  naAddSelectMenuItem(con->commentsPopup, con->commentsItemDoubleSlash, NA_NULL);
  naAddSelectMenuItem(con->commentsPopup, con->commentsItemTripleSlash, NA_NULL);
  naAddSelectMenuItem(con->commentsPopup, con->commentsItemSlashStar, NA_NULL);
  naAddSelectMenuItem(con->commentsPopup, con->commentsItemSlashDoubleStar, NA_NULL);
  naAddSelectMenuItem(con->commentsPopup, con->commentsItemSlashStarExclamation, NA_NULL);
  naAddSelectMenuItem(con->commentsPopup, con->commentsItemHash, NA_NULL);
  naAddSelectMenuItem(con->commentsPopup, con->commentsItemPercent, NA_NULL);
  naAddSelectMenuItem(con->commentsPopup, con->commentsItemExclamation, NA_NULL);
  naAddSelectMenuItem(con->commentsPopup, con->commentsItemREM, NA_NULL);
  naAddSelectMenuItem(con->commentsPopup, con->commentsItemApostroph, NA_NULL);
  
  con->printSettingsSpace = naNewSpace();
  naSetSpaceAlternateBackground(con->printSettingsSpace, NA_FALSE);
  con->printFitOnOnePageRadio = naNewRadio(NA_NULL);
  con->printOnMultiplePagesRadio = naNewRadio(NA_NULL);

  con->textBox = naNewTextBox();
  naSetTextBoxEditable(con->textBox, NA_FALSE);
  naSetTextBoxUseHorizontalScrolling(con->textBox);
  con->textContext = karoAllocOutputContext(
    KARO_DRAW_TARGET_TXT,
    NA_NULL,
    NA_FALSE);

  con->exportPreviewOpenGL = naNewOpenGLSpace(NA_NULL, NA_NULL);
  con->openGLContext = karoAllocOutputContext(
    KARO_DRAW_TARGET_OPENGL,
    naGetOpenGLSpaceSystemContext(con->exportPreviewOpenGL),
    NA_FALSE);

  #if NA_OS == NA_OS_MAC_OS_X
    con->exportPreviewMetal = naNewMetalSpace();
    // Even if the technology is not available, we just continue.

    con->metalContext = karoAllocOutputContext(
      KARO_DRAW_TARGET_METAL,
      naGetMetalSpaceSystemContext(con->exportPreviewMetal),
      NA_FALSE);
  #else
    con->metalContext = NA_NULL;
  #endif // NA_OS == NA_OS_MAC_OS_X

  con->footerSpace = naNewSpace();
  naSetSpaceAlternateBackground(con->footerSpace, NA_FALSE);
  con->cancelButton = naNewTextPushButton(NA_NULL);
  con->submitButton = naNewTextPushButton(NA_NULL);



  // Reactions
  
  naAddUIReaction(con->txtButton, NA_UI_COMMAND_PRESSED, karo_PressFormatButton, con);
  naAddUIReaction(con->epsButton, NA_UI_COMMAND_PRESSED, karo_PressFormatButton, con);
  naAddUIReaction(con->svgButton, NA_UI_COMMAND_PRESSED, karo_PressFormatButton, con);
  naAddUIReaction(con->pdfButton, NA_UI_COMMAND_PRESSED, karo_PressFormatButton, con);
  naAddUIReaction(con->printButton, NA_UI_COMMAND_PRESSED, karo_PressFormatButton, con);

  naAddUIReaction(con->borderCheckBox, NA_UI_COMMAND_PRESSED, karoExportCheckBoxPressed, con);
  naAddUIReaction(con->gridCheckBox, NA_UI_COMMAND_PRESSED, karoExportCheckBoxPressed, con);

  naAddUIReaction(con->marginSlider, NA_UI_COMMAND_EDITED, karoChangeExportMarginPaddingTemporary, con);
  naAddUIReaction(con->marginSlider, NA_UI_COMMAND_EDIT_FINISHED, karoChangeExportMarginPaddingFinished, con);
  naAddUIReaction(con->marginTextField, NA_UI_COMMAND_EDIT_FINISHED, karoChangeExportMarginPaddingTextField, con);
  naAddUIReaction(con->symmetricCheckBox, NA_UI_COMMAND_PRESSED, karoExportCheckBoxPressed, con);

  naAddUIReaction(con->paddingXSlider, NA_UI_COMMAND_EDITED, karoChangeExportMarginPaddingTemporary, con);
  naAddUIReaction(con->paddingXSlider, NA_UI_COMMAND_EDIT_FINISHED, karoChangeExportMarginPaddingFinished, con);
  naAddUIReaction(con->paddingXTextField, NA_UI_COMMAND_EDIT_FINISHED, karoChangeExportMarginPaddingTextField, con);

  naAddUIReaction(con->paddingYSlider, NA_UI_COMMAND_EDITED, karoChangeExportMarginPaddingTemporary, con);
  naAddUIReaction(con->paddingYSlider, NA_UI_COMMAND_EDIT_FINISHED, karoChangeExportMarginPaddingFinished, con);
  naAddUIReaction(con->paddingYTextField, NA_UI_COMMAND_EDIT_FINISHED, karoChangeExportMarginPaddingTextField, con);

  naAddUIReaction(con->rgbRadio, NA_UI_COMMAND_PRESSED, karoExportColorRadioPressed, con);
  naAddUIReaction(con->cmykRadio, NA_UI_COMMAND_PRESSED, karoExportColorRadioPressed, con);

  naAddUIReaction(con->fontAndaleMono, NA_UI_COMMAND_PRESSED, karoExportFontSelected, con);
  naAddUIReaction(con->fontCourier, NA_UI_COMMAND_PRESSED, karoExportFontSelected, con);
  naAddUIReaction(con->fontCourierNew, NA_UI_COMMAND_PRESSED, karoExportFontSelected, con);
  naAddUIReaction(con->fontMenlo, NA_UI_COMMAND_PRESSED, karoExportFontSelected, con);
  naAddUIReaction(con->fontMonaco, NA_UI_COMMAND_PRESSED, karoExportFontSelected, con);

  naAddUIReaction(con->compressHeightCheckBox, NA_UI_COMMAND_PRESSED, karoExportCheckBoxPressed, con);
  naAddUIReaction(con->addCommentsCheckBox, NA_UI_COMMAND_PRESSED, karoExportCheckBoxPressed, con);
  naAddUIReaction(con->commentsItemDoubleSlash, NA_UI_COMMAND_PRESSED, karoExportCommentSelected, con);
  naAddUIReaction(con->commentsItemTripleSlash, NA_UI_COMMAND_PRESSED, karoExportCommentSelected, con);
  naAddUIReaction(con->commentsItemSlashStar, NA_UI_COMMAND_PRESSED, karoExportCommentSelected, con);
  naAddUIReaction(con->commentsItemSlashDoubleStar, NA_UI_COMMAND_PRESSED, karoExportCommentSelected, con);
  naAddUIReaction(con->commentsItemSlashStarExclamation, NA_UI_COMMAND_PRESSED, karoExportCommentSelected, con);
  naAddUIReaction(con->commentsItemHash, NA_UI_COMMAND_PRESSED, karoExportCommentSelected, con);
  naAddUIReaction(con->commentsItemPercent, NA_UI_COMMAND_PRESSED, karoExportCommentSelected, con);
  naAddUIReaction(con->commentsItemExclamation, NA_UI_COMMAND_PRESSED, karoExportCommentSelected, con);
  naAddUIReaction(con->commentsItemREM, NA_UI_COMMAND_PRESSED, karoExportCommentSelected, con);
  naAddUIReaction(con->commentsItemApostroph, NA_UI_COMMAND_PRESSED, karoExportCommentSelected, con);

  naAddUIReaction(con->printFitOnOnePageRadio, NA_UI_COMMAND_PRESSED, karo_PrintPaginationChanged, con);
  naAddUIReaction(con->printOnMultiplePagesRadio, NA_UI_COMMAND_PRESSED, karo_PrintPaginationChanged, con);

  naAddUIReaction(con->exportPreviewOpenGL, NA_UI_COMMAND_REDRAW, karoDrawExportPreview, con);
  #if NA_OS == NA_OS_MAC_OS_X
    naAddUIReaction(con->exportPreviewMetal, NA_UI_COMMAND_REDRAW, karoDrawExportPreview, con);
  #endif

  naAddUIReaction(con->cancelButton, NA_UI_COMMAND_PRESSED, karo_PressExportCancelSubmitButton, con);
  naAddUIReaction(con->submitButton, NA_UI_COMMAND_PRESSED, karo_PressExportCancelSubmitButton, con);

  karoLocalizeExportController(con);

  return con;
}



KARO_DEF void karoDeallocExportController(KaroExportController* con) {
  //NASpace* parentSpace;
  
//  // color settings might not be attached. We need to manually remove it.
//  naDelete(con->cmykRadio);
//  naDelete(con->rgbRadio);
//  naDelete(con->colorspaceLabel);
//  naDelete(con->colorSettingsSpace);
//
//  // text settings might not be attached. We need to manually remove it.
//  naDelete(con->commentsPopup);
//  naDelete(con->addCommentsLabel);
//  naDelete(con->compressHeightCheckBox);
//  naDelete(con->compressHeightLabel);
//  naDelete(con->addCommentsCheckBox);
//  naDelete(con->textSettingsSpace);
//
//  // print settings might not be attached. We need to manually remove it.
//  naDelete(con->printOnMultiplePagesRadio);
//  naDelete(con->printFitOnOnePageRadio);
//  naDelete(con->printSettingsSpace);

  naDelete(con->space);

  if(con->textContext)
    karoDeallocOutputContext(con->textContext);
  if(con->openGLContext)
    karoDeallocOutputContext(con->openGLContext);
  if(con->metalContext)
    karoDeallocOutputContext(con->metalContext);

  naFree(con);
}



KARO_DEF void karoLocalizeExportController(KaroExportController* con) {
  naSetLabelText(con->titleLabel, karoTranslate(KaroButtonExportToolTip));

  naSetCheckBoxText(con->borderCheckBox, karoTranslate(KaroExportPrintBorder));
  naSetCheckBoxText(con->gridCheckBox, karoTranslate(KaroExportPrintGrid));
  naSetCheckBoxText(con->symmetricCheckBox, karoTranslate(KaroExportSymmetry));
  
  naSetLabelText(con->marginLabel, karoTranslate(KaroExportMarginLabel));
  naSetLabelText(con->paddingXLabel, karoTranslate(KaroExportPaddingLabelX));
  naSetLabelText(con->paddingYLabel, karoTranslate(KaroExportPaddingLabelY));

  naSetLabelText(con->fontLabel, karoTranslate(KaroExportFontLabel));

  naSetLabelText(con->colorspaceLabel, karoTranslate(KaroColorspaceLabel));
  naSetRadioText(con->rgbRadio, karoTranslate(KaroColorspaceRGB));
  naSetRadioText(con->cmykRadio, karoTranslate(KaroColorspaceCMYK));

  naSetLabelText(con->compressHeightLabel, karoTranslate(KaroExportCompressHeightLabel));
  naSetCheckBoxText(con->compressHeightCheckBox, karoTranslate(KaroExportCompressHeight));
  naSetLabelText(con->addCommentsLabel, karoTranslate(KaroExportAddCommentsLabel));
  naSetCheckBoxText(con->addCommentsCheckBox, karoTranslate(KaroExportAddComments));

  naSetMenuItemText(con->commentsItemDoubleSlash, karoTranslate(KaroExportCommentDoubleSlash));
  naSetMenuItemText(con->commentsItemTripleSlash, karoTranslate(KaroExportCommentTripleSlash));
  naSetMenuItemText(con->commentsItemSlashStar, karoTranslate(KaroExportCommentSlashStar));
  naSetMenuItemText(con->commentsItemSlashDoubleStar, karoTranslate(KaroExportCommentSlashDoubleStar));
  naSetMenuItemText(con->commentsItemSlashStarExclamation, karoTranslate(KaroExportCommentSlashStarExclamation));
  naSetMenuItemText(con->commentsItemHash, karoTranslate(KaroExportCommentHash));
  naSetMenuItemText(con->commentsItemPercent, karoTranslate(KaroExportCommentPercent));
  naSetMenuItemText(con->commentsItemExclamation, karoTranslate(KaroExportCommentExclamation));
  naSetMenuItemText(con->commentsItemREM, karoTranslate(KaroExportCommentREM));
  naSetMenuItemText(con->commentsItemApostroph, karoTranslate(KaroExportCommentApostroph));

  naSetRadioText(con->printFitOnOnePageRadio, karoTranslate(KaroExportPrintFitOnOnePage));
  naSetRadioText(con->printOnMultiplePagesRadio, karoTranslate(KaroExportPrintOnMultiplePages));
  
  naSetButtonText(con->cancelButton, karoTranslate(KaroButtonCancel));
  naSetButtonText(con->submitButton, karoTranslate(KaroButtonDone));
}



KARO_DEF void karoUpdateExportController(KaroExportController* con) {
  if(!con->zone || !naGetUIElementParent(con->space))
    return;

  const KaroWork* work = karoGetZoneWorkConst(con->zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(work);
  const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
  const KaroExporter* exporter = karoGetDocumentExporter(doc);
  Karo_ExportStates states = karo_GetExportStates(exporter);
  KaroExportFormat exportFormat = karoGetPrefsExportFormat();
  KaroGraphicsEngine graphicsEngine = karoGetPrefsGraphicsEngine();

  NAUTF8Char* valueString;

  naSetButtonState(con->txtButton, exportFormat == KARO_EXPORT_FORMAT_TXT);
  naSetButtonState(con->epsButton, exportFormat == KARO_EXPORT_FORMAT_EPS);
  naSetButtonState(con->svgButton, exportFormat == KARO_EXPORT_FORMAT_SVG);
  naSetButtonState(con->pdfButton, exportFormat == KARO_EXPORT_FORMAT_PDF);
  naSetButtonState(con->printButton, exportFormat == KARO_EXPORT_FORMAT_PRINT);

  naSetLabelEnabled(con->marginLabel, states.marginEnabled);
  naSetTextFieldEnabled(con->marginTextField, states.marginEnabled);
  naSetSliderEnabled(con->marginSlider, states.marginEnabled);
  naSetSliderValue(con->marginSlider, states.margin);
  valueString = naAllocSprintf(NA_TRUE, "%.1f", states.margin);
  naSetTextFieldText(con->marginTextField, valueString);

  naSetLabelEnabled(con->paddingXLabel, states.paddingEnabled);
  naSetTextFieldEnabled(con->paddingXTextField, states.paddingEnabled);
  naSetSliderEnabled(con->paddingXSlider, states.paddingEnabled);
  naSetSliderValue(con->paddingXSlider, states.paddingX);
  valueString = naAllocSprintf(NA_TRUE, "%.1f", states.paddingX);
  naSetTextFieldText(con->paddingXTextField, valueString);

  naSetLabelEnabled(con->paddingYLabel, states.paddingEnabled);
  naSetTextFieldEnabled(con->paddingYTextField, states.paddingEnabled);
  naSetSliderEnabled(con->paddingYSlider, states.paddingEnabled);
  naSetSliderValue(con->paddingYSlider, states.paddingY);
  valueString = naAllocSprintf(NA_TRUE, "%.1f", states.paddingY);
  naSetTextFieldText(con->paddingYTextField, valueString);

  naSetCheckBoxEnabled(con->borderCheckBox, states.borderVisibleEnabled);
  naSetCheckBoxState(con->borderCheckBox, states.borderVisible);
  naSetCheckBoxEnabled(con->gridCheckBox, states.gridVisibleEnabled);
  naSetCheckBoxState(con->gridCheckBox, states.gridVisible);
  naSetCheckBoxEnabled(con->symmetricCheckBox, states.useSymmetryEnabled);
  naSetCheckBoxState(con->symmetricCheckBox, states.useSymmetry);

  naSetSpaceVisible(con->colorSettingsSpace, states.colorSpaceVisible);
  naSetRadioState(con->rgbRadio, !states.useCMYK);
  naSetRadioState(con->cmykRadio, states.useCMYK);

  naSetSpaceVisible(con->printSettingsSpace, states.paginationSpaceVisible);
  naSetRadioState(con->printFitOnOnePageRadio, states.pagination == KARO_PAGINATION_FIT_ON_ONE_PAGE);
  naSetRadioState(con->printOnMultiplePagesRadio, states.pagination == KARO_PAGINATION_ON_MULTIPLE_PAGES);

  switch(states.font) {
  case KARO_MONOSPACE_FONT_ANDALE_MONO: naSetSelectItemSelected(con->fontPopup, con->fontAndaleMono); break;
  case KARO_MONOSPACE_FONT_COURIER: naSetSelectItemSelected(con->fontPopup, con->fontCourier); break;
  case KARO_MONOSPACE_FONT_COURIER_NEW: naSetSelectItemSelected(con->fontPopup, con->fontCourierNew); break;
  case KARO_MONOSPACE_FONT_MENLO: naSetSelectItemSelected(con->fontPopup, con->fontMenlo); break;
  case KARO_MONOSPACE_FONT_MONACO: naSetSelectItemSelected(con->fontPopup, con->fontMonaco); break;
  default: break;
  }

  naSetSpaceVisible(con->textSettingsSpace, states.textSpaceVisible);
  naSetCheckBoxState(con->compressHeightCheckBox, states.compressHeight);
  naSetCheckBoxState(con->addCommentsCheckBox, states.addComments);
  naSetSelectEnabled(con->commentsPopup, states.addComments);
  switch(states.commentType) {
  case KARO_COMMENT_TYPE_DOUBLE_SLASH: naSetSelectItemSelected(con->commentsPopup, con->commentsItemDoubleSlash); break;
  case KARO_COMMENT_TYPE_TRIPLE_SLASH: naSetSelectItemSelected(con->commentsPopup, con->commentsItemTripleSlash); break;
  case KARO_COMMENT_TYPE_SLASH_STAR: naSetSelectItemSelected(con->commentsPopup, con->commentsItemSlashStar); break;
  case KARO_COMMENT_TYPE_SLASH_DOUBLE_STAR: naSetSelectItemSelected(con->commentsPopup, con->commentsItemSlashDoubleStar); break;
  case KARO_COMMENT_TYPE_SLASH_STAR_EXCLAMATION: naSetSelectItemSelected(con->commentsPopup, con->commentsItemSlashStarExclamation); break;
  case KARO_COMMENT_TYPE_HASH: naSetSelectItemSelected(con->commentsPopup, con->commentsItemHash); break;
  case KARO_COMMENT_TYPE_PERCENT: naSetSelectItemSelected(con->commentsPopup, con->commentsItemPercent); break;
  case KARO_COMMENT_TYPE_EXCLAMATION: naSetSelectItemSelected(con->commentsPopup, con->commentsItemExclamation); break;
  case KARO_COMMENT_TYPE_REM: naSetSelectItemSelected(con->commentsPopup, con->commentsItemREM); break;
  case KARO_COMMENT_TYPE_APOSTROPH: naSetSelectItemSelected(con->commentsPopup, con->commentsItemApostroph); break;
  default: break;
  }

  if(exportFormat == KARO_EXPORT_FORMAT_TXT) {
    naSetTextBoxVisible(con->textBox, NA_TRUE);
    naSetOpenGLSpaceVisible(con->exportPreviewOpenGL, NA_FALSE);
    #if NA_OS == NA_OS_MAC_OS_X
      naSetMetalSpaceVisible(con->exportPreviewMetal, NA_FALSE);
    #endif
    karoSetOutputContextEnvironmentSettings(con->textContext, canvas, exporter);
    karoDrawExportedDocumentContentToText(con);
    NAFont* customFont = naCreateFont(karo_font_titles[states.font], 0, 11);
    naSetTextBoxFont(con->textBox, customFont);
    naRelease(customFont);
  }else if(exportFormat != KARO_EXPORT_FORMAT_TXT && graphicsEngine == KARO_GRAPHICS_ENGINE_OPENGL) {
    naSetTextBoxVisible(con->textBox, NA_FALSE);
    naSetOpenGLSpaceVisible(con->exportPreviewOpenGL, NA_TRUE);
    #if NA_OS == NA_OS_MAC_OS_X
      naSetMetalSpaceVisible(con->exportPreviewMetal, NA_FALSE);
    #endif
    karoSetOutputContextEnvironmentSettings(con->openGLContext, canvas, exporter);
    karoSetOutputContextScaleFactor(con->openGLContext, naGetUIElementUIScale(con->exportPreviewOpenGL));
    naRefreshUIElement(con->exportPreviewOpenGL, 0);

  #if NA_OS == NA_OS_MAC_OS_X
    }else if(exportFormat != KARO_EXPORT_FORMAT_TXT && graphicsEngine == KARO_GRAPHICS_ENGINE_METAL) {
      naSetTextBoxVisible(con->textBox, NA_FALSE);
      naSetOpenGLSpaceVisible(con->exportPreviewOpenGL, NA_FALSE);
      naSetMetalSpaceVisible(con->exportPreviewMetal, NA_TRUE);
      karoSetOutputContextEnvironmentSettings(con->metalContext, canvas, exporter);
      karoSetOutputContextScaleFactor(con->metalContext, naGetUIElementUIScale(con->exportPreviewMetal));
      naRefreshUIElement(con->exportPreviewMetal, 0);
  #endif

  }

  if(exportFormat == KARO_EXPORT_FORMAT_PRINT) {
    naSetButtonText(con->submitButton, karoTranslate(KaroButtonPrint));
  }else{
    naSetButtonText(con->submitButton, karoTranslate(KaroButtonExport));
  }
}



KARO_DEF void karoRebuildExportControllerAppearance(KaroExportController* con) {
  karo_ReshapeExportController(con);

  naSetButtonImage (con->txtButton,   karoGetExportImageSet(KARO_EXPORT_ASSET_TXT, NA_FALSE));
  naSetButtonImage2(con->txtButton,   karoGetExportImageSet(KARO_EXPORT_ASSET_TXT, NA_TRUE));
  naSetButtonImage (con->epsButton,   karoGetExportImageSet(KARO_EXPORT_ASSET_EPS, NA_FALSE));
  naSetButtonImage2(con->epsButton,   karoGetExportImageSet(KARO_EXPORT_ASSET_EPS, NA_TRUE));
  naSetButtonImage (con->svgButton,   karoGetExportImageSet(KARO_EXPORT_ASSET_SVG, NA_FALSE));
  naSetButtonImage2(con->svgButton,   karoGetExportImageSet(KARO_EXPORT_ASSET_SVG, NA_TRUE));
  naSetButtonImage (con->pdfButton,   karoGetExportImageSet(KARO_EXPORT_ASSET_PDF, NA_FALSE));
  naSetButtonImage2(con->pdfButton,   karoGetExportImageSet(KARO_EXPORT_ASSET_PDF, NA_TRUE));
  naSetButtonImage (con->printButton, karoGetExportImageSet(KARO_EXPORT_ASSET_PRINT, NA_FALSE));
  naSetButtonImage2(con->printButton, karoGetExportImageSet(KARO_EXPORT_ASSET_PRINT, NA_TRUE));
}



KARO_DEF NASpace* karoGetExportControllerSpace(KaroExportController* con) {
  return con->space;
}



void karoSetExportToolsControllerZone(KaroExportController* con, KaroZone* zone) {
  if(con->zone != zone) {
    con->zone = zone;
    
    naUnsubscribeAllOfReceyver(con);
    
    if(con->zone) {
      naSubscribe(
        karoGetWorkDocumentConst(karoGetZoneWorkConst(con->zone)),
        karoGetDocumentTopic(),
        exporterChanged,
        con,
        karo_UpdateExportControllerWithMessage);
    }

    karoUpdateExportController(con);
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
