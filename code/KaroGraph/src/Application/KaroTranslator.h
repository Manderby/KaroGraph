
#ifndef KARO_TRANSLATOR_INCLUDED
#define KARO_TRANSLATOR_INCLUDED

#include "KaroCommon.h"

#include "NAUtility/NATranslator.h"



typedef enum{
  KaroTranslationIDNull = 0,

  KaroApplicationHelpUrl,
  KaroNewVersionDescription,
  KaroNewVersionAlertTitle,
  KaroVersionBuild,

  KaroMenuFile,
  KaroMenuItemNew,
  KaroMenuItemOpen,
  KaroMenuItemClose,
  KaroMenuItemSave,
  KaroMenuItemSaveAs,
  KaroMenuItemSaveAll,

  KaroMenuItemAdditionalView,
  KaroMenuItemCanvas,
  KaroMenuItemSymbolEditor,
  KaroMenuItemExport,
  KaroMenuItemPrint,
  KaroMenuItemPreferences,

  KaroMenuItemUndo,
  KaroMenuItemRedo,

  KaroHelpWeb,
  KaroMenuItemAbout,
  KaroMenuItemQuitApp,

  KaroCommandSymbol,
  KaroOptionSymbol,
  KaroDeltaSymbol,

  // Strings for Document
  KaroNewDocumentWithNumber,
  KaroNewDocumentButton,
  
  // Document alerts
  KaroSaveDocumentQuestion,
  KaroQuitWithoutSavingQuestion,
  KaroQuitWithoutSavingText,
  
  KaroMetalNotSupportedTitle,
  KaroMetalNotSupportedText,

  KaroFileOpeningErrors,
  KaroFileSaveErrorUrlUnusable,
  KaroFileSaveErrorUrlUnusableExplanation,
  KaroFileSaveErrorDocAlreadyOpen,

  // Strings for Buttons
  KaroButtonDone,
  KaroButtonCancel,
  KaroButtonSave,
  KaroButtonDiscard,
  KaroButtonQuit,
  KaroButtonExport,
  KaroButtonPrint,
  KaroButtonCompactToolTip,
  KaroButtonExpandToolTip,
  
  KaroProgressOpeningDocument,
  KaroProgressSavingDocument,
  KaroProgressRevertingDocument,
  KaroProgressExportingDocument,
  KaroProgressPrintingDocument,

  KaroArrowHead1ToolTip,
  KaroArrowHead2ToolTip,
  KaroArrowHead3ToolTip,
  KaroArrowHead4ToolTip,
  KaroArrowHead5ToolTip,
  KaroLineDottedToolTip,
  KaroLineDashedToolTip,
  KaroLineWidth1ToolTip,
  KaroLineWidth3ToolTip,
  KaroLineWidth5ToolTip,
  KaroQuickButtonToolTip1,
  KaroQuickButtonToolTip2,
  KaroQuickButtonToolTip3,
  KaroQuickButtonToolTip4,
  KaroQuickButtonToolTip5,
  KaroQuickButtonToolTip6,
  KaroQuickButtonToolTip7,
  KaroQuickButtonToolTip8,
  KaroQuickButtonToolTip9,
  KaroQuickButtonToolTip0,

  // Strings for draw tools
  KaroButtonArrowToolTip,
  KaroButtonCanvasToolTip,
  KaroButtonCrosshairToolTip,
  KaroButtonCenterToolTip,
  KaroButtonDiamondsToolTip,
  KaroButtonDocumentToolTip,
  KaroButtonDrawToolTip,
  KaroButtonEraseToolTip,
  KaroButtonExportToolTip,
  KaroButtonFileToolTip,
  KaroButtonGridToolTip,
  KaroButtonHandToolTip,
  KaroButtonHelpToolTip,
  KaroButtonHexagonsToolTip,
  KaroButtonLinesToolTip,
  KaroButtonPaintToolTip,
  KaroButtonPreferencesToolTip,
  KaroButtonRectanglesToolTip,
  KaroButtonRulerToolTip,
  KaroButtonSelectToolTip,
  KaroButtonSymbolEditorToolTip,
  KaroButtonTextToolTip,
  KaroButtonZoomInToolTip,
  KaroButtonZoomOutToolTip,
  
  // Strings for tooltips
  KaroButtonTextInputToolTip,
  KaroSpaceKey,
  KaroEscKey,

  // Strings for Language preference
  KaroPreferencesLanguage,
  KaroPreferencesLanguageSameAsSystem,
  KaroPreferencesLanguageReport,
  KaroPreferencesLanguageBadTranslationTitle,
  KaroPreferencesLanguageBadTranslationText,
  KaroPreferencesLanguageDanish,
  KaroPreferencesLanguageGerman,
  KaroPreferencesLanguageEnglish,
  KaroPreferencesLanguageSpanish,
  KaroPreferencesLanguageFrench,
  KaroPreferencesLanguageHindi,
  KaroPreferencesLanguageJapanese,
  KaroPreferencesLanguageChinese,

  // Strings for PreferencesController
  KaroPreferencesToolsPalette,
  KaroPreferencesAppearanceLight,
  KaroPreferencesAppearanceDark,
  KaroPreferencesAppearanceSystem,
  KaroPreferencesSmall,
  KaroPreferencesMedium,
  KaroPreferencesLarge,
  KaroPreferencesAutoCloseTools,
  KaroPreferencesToolTipsTitle,
  KaroPreferencesToolTipsVisible,
  KaroPreferencesColorValuesVisible,
  KaroPreferencesScrolling,
  KaroPreferencesScrollWheelFlipNav,
  KaroPreferencesScrollWheelFlipZoom,
  KaroPreferencesScrollSpeedLabel,
  KaroPreferencesTabWhitespaces,
  KaroPreferencesWhitespaces,
  KaroPreferencesGraphicsEngine,
  KaroPreferencesGraphicsEngineOpenGL,
  KaroPreferencesGraphicsEngineMetal,
  KaroPreferencesRulerSizeLabel,
  KaroPreferencesGridOpacityLabel,

  // Strings for CanvasController
  KaroCanvasGridType,
  KaroCanvasSubdivisions,
  KaroCanvasShowSubdivisions,
  KaroCanvasGridSpacingLabel,
  KaroCanvasGridLinesWidthLabel,
  KaroCanvasPortraitLabel,
  KaroCanvasSquareLabel,
  KaroCanvasLandscapeLabel,
  KaroCanvasPagesLabel,
  KaroCanvasShowPageBoundariesLabel,
  KaroCanvasPageSetup,

  // Strings for SymbolEditController
  KaroSymbolEditNameLabel,
  KaroSymbolEditCodeLabel,
  KaroSymbolEditAsciiLabel,
  KaroSymbolEditSymbolLarge,
  KaroSymbolEditInvertBlack,

  // Strings for ExportController
  KaroExportTitle,
  KaroExportMarginLabel,
  KaroExportPaddingLabelX,
  KaroExportPaddingLabelY,
  KaroExportFontLabel,
  KaroExportPrintBorder,
  KaroExportPrintGrid,
  KaroExportSymmetry,
  KaroExportCompressHeightLabel,
  KaroExportCompressHeight,
  KaroExportAddCommentsLabel,
  KaroExportAddComments,
  KaroExportPrintFitOnOnePage,
  KaroExportPrintOnMultiplePages,

  KaroExportCommentDoubleSlash,          // //
  KaroExportCommentTripleSlash,          // ///
  KaroExportCommentSlashStar,            // /* */
  KaroExportCommentSlashDoubleStar,      // /** */
  KaroExportCommentSlashStarExclamation, // /*! */
  KaroExportCommentHash,                 // #
  KaroExportCommentPercent,              // %
  KaroExportCommentExclamation,          // !
  KaroExportCommentREM,                  // REM
  KaroExportCommentApostroph,            // `
  
  KaroColorspaceLabel,
  KaroColorspaceRGB,
  KaroColorspaceCMYK,

  // Color names
  KaroColorName00,
  KaroColorName01,
  KaroColorName02,
  KaroColorName03,
  KaroColorName04,
  KaroColorName05,
  KaroColorName06,
  KaroColorName07,
  KaroColorName08,
  KaroColorName09,

  KaroColorName10,
  KaroColorName11,
  KaroColorName12,
  KaroColorName13,
  KaroColorName14,
  KaroColorName15,
  KaroColorName16,
  KaroColorName17,
  KaroColorName18,
  KaroColorName19,

  KaroColorName20,
  KaroColorName21,
  KaroColorName22,
  KaroColorName23,
  KaroColorName24,
  KaroColorName25,
  KaroColorName26,
  KaroColorName27,
  KaroColorName28,
  KaroColorName29,

  KaroColorName30,
  KaroColorName31,
  KaroColorName32,
  KaroColorName33,
  KaroColorName34,
  KaroColorName35,
  KaroColorName36,
  KaroColorName37,
  KaroColorName38,
  KaroColorName39,

  KaroColorName40,
  KaroColorName41,
  KaroColorName42,
  KaroColorName43,
  KaroColorName44,
  KaroColorName45,
  KaroColorName46,
  KaroColorName47,
  KaroColorName48,
  KaroColorName49,

  // Document loading error messages.
  KaroInvalidKaroDoc,
  KaroInvalidEncoding,
  KaroNewerVersion,

  KaroExpectedToken,
  KaroUnknownGroup,
  KaroNoMoreData, 
  KaroWrongEnd,
  KaroUnexpectedKey,

  KaroUnreadContents,
  
  KaroNoPageTable,
  KaroNoPagesFound,
  KaroOnlyFirstPageRead,
  KaroInvalidPageSize,
  KaroPageSizeMustBeLess127,
  KaroInvalidBlockCount,
  KaroOnlySingleBlockRead,
  KaroInvalidBlockOffset,
  KaroInvalidBlockSize,
  KaroErasedInvalidContents,
  KaroNoData,
  
} KaroTranslationID;



KARO_API const NAUTF8Char* karoTranslate(uint32 id);
KARO_API void karoInitTranslations(void);

#endif // KARO_TRANSLATOR_INCLUDED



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
