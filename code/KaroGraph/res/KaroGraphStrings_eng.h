
// Translator note:
// This is a file containg all visible strings in a desktop application called
// "Karo Graph". It is a graphical application which allows to draw symbols,
// lines, rectangles, etc. on a grid. The UI is minimalistic, text should be
// short and to the point.
//
// - Please use a text editor with UTF-8 encoding.
//   This should be an Euro sign: € If not, your editor is not in UTF-8 mode.
// - Only translate the strings in "quotes".
// - Feel free to comment for later by using a new line before the string in
//   question starting with // TRANSNOTE My Comment here.

// //////////////////////////////////
// English
// Language abbreviation according to ISO 639-3
NA_LOC_LANG("eng");

// Hyperlink to online help. Do NOT translate!
NA_LOC(KaroApplicationHelpUrl, "http://manderc.com/apps/karograph/help/index_eng.php");
// Greeting message when opening the application. The %s are the application
// name and the version number. Example: "Welcome to KaroGraph Version 2.1.14"
NA_LOC(KaroNewVersionAlertTitle, "Welcome to %s Version %s");
NA_LOC(KaroNewVersionDescription, "");
NA_LOC(KaroVersionBuild, "Version %s (Build %s)");

// File menu
NA_LOC(KaroMenuFile,            "File");
NA_LOC(KaroMenuItemNew,         "New");
NA_LOC(KaroMenuItemOpen,        "Open ...");
NA_LOC(KaroMenuItemClose,       "Close");
NA_LOC(KaroMenuItemSave,        "Save");
NA_LOC(KaroMenuItemSaveAs,      "Save As ...");
NA_LOC(KaroMenuItemSaveAll,     "Save all"); 

NA_LOC(KaroMenuItemAdditionalView, "Additional View");
NA_LOC(KaroMenuItemCanvas,      "Canvas ...");
NA_LOC(KaroMenuItemSymbolEditor,"Symbol Editor ...");
NA_LOC(KaroMenuItemExport,      "Export ...");
NA_LOC(KaroMenuItemPrint,       "Print ...");
NA_LOC(KaroMenuItemPreferences, "Preferences ...");

// Edit menu
NA_LOC(KaroMenuItemUndo,        "Undo");
NA_LOC(KaroMenuItemRedo,        "Redo");

// Application
NA_LOC(KaroHelpWeb, "Online Help");
NA_LOC(KaroMenuItemAbout,       "About and Help ..."); 
NA_LOC(KaroMenuItemQuitApp,     "Quit");

// Window title. The %d denotes a number like 1, 2, 3...
NA_LOC(KaroNewDocumentWithNumber, "New Document %d");
NA_LOC(KaroNewDocumentButton, "New Document");

// Document alerts
NA_LOC(KaroSaveDocumentQuestion, "Save the document?"); 
NA_LOC(KaroQuitWithoutSavingQuestion, "Quit without saving?");  
NA_LOC(KaroQuitWithoutSavingText, "The following documents have unsaved changes:\n%s"); 

// Error messages.
NA_LOC(KaroMetalNotSupportedTitle, "Please quit and reopen");
NA_LOC(KaroMetalNotSupportedText, "On certain systems of macOS (mainly Sierra and High Sierra), the default graphic settings of Karo Graph are incompatible. The default graphic setting has now been adjusted but you need to quit the application and reopen it.\n\nIf the application still won't start after that or the application becomes unusable due to missing graphics, please visit the developers website for more information on how to get a working version of this application for your system and how to report the error.\n\nSorry for this inconvenience and thank you for your cooperation");

// Document loading error message. This is the title the user is presented with.
// The actual error messages are in english only and are not translated.
NA_LOC(KaroFileOpeningErrors, "File can not be read completely."); 
NA_LOC(KaroFileSaveErrorUrlUnusable, "The file path is unusable."); 
NA_LOC(KaroFileSaveErrorUrlUnusableExplanation, "Maybe the file has been moved or been deleted in the meantime. Use a different url to save."); 
NA_LOC(KaroFileSaveErrorDocAlreadyOpen, "The file at the chosen url is already open."); 

// Strings for Buttons.
NA_LOC(KaroButtonDone,           "Done");
NA_LOC(KaroButtonCancel,         "Cancel");
NA_LOC(KaroButtonSave,           "Save"); 
NA_LOC(KaroButtonDiscard,        "Discard"); 
NA_LOC(KaroButtonQuit,           "Quit"); 
NA_LOC(KaroButtonExport,         "Export ...");
NA_LOC(KaroButtonPrint,          "Print ...");
NA_LOC(KaroButtonCompactToolTip, "Collapse (Tab)");
NA_LOC(KaroButtonExpandToolTip,  "Tools (Tab)");

// Strings for progress indication
NA_LOC(KaroProgressOpeningDocument,   "Opening Document ...");
NA_LOC(KaroProgressSavingDocument,    "Saving Document ...");
NA_LOC(KaroProgressRevertingDocument, "Reverting Document ...");
NA_LOC(KaroProgressExportingDocument, "Exporting Document ...");
NA_LOC(KaroProgressPrintingDocument,  "Print Document ...");

// Arrow Heads:
NA_LOC(KaroArrowHead1ToolTip, "Arrow Head 1");
NA_LOC(KaroArrowHead2ToolTip, "Arrow Head 2");
NA_LOC(KaroArrowHead3ToolTip, "Arrow Head 3");
NA_LOC(KaroArrowHead4ToolTip, "Arrow Head 4");
NA_LOC(KaroArrowHead5ToolTip, "Arrow Head 5");

// Line properties:
// A dotted line like so: . . . . . . . 
NA_LOC(KaroLineDottedToolTip, "Dotted");
// A dashed line like so: - - - - - - -
NA_LOC(KaroLineDashedToolTip, "Dashed");
// Three line thicknesses: Thin, Medium, Thick
NA_LOC(KaroLineWidth1ToolTip, "Thin");
NA_LOC(KaroLineWidth3ToolTip, "Medium");
NA_LOC(KaroLineWidth5ToolTip, "Thick");

// Strings for draw tool buttons.
NA_LOC(KaroButtonArrowToolTip,       "Arrows");
NA_LOC(KaroButtonCanvasToolTip,      "Canvas");
// Centering the view of the document.
NA_LOC(KaroButtonCenterToolTip,      "Center Document");
NA_LOC(KaroButtonCrosshairToolTip,   "Crosshair");
NA_LOC(KaroButtonDocumentToolTip,    "Document"); 
NA_LOC(KaroButtonDiamondsToolTip,    "Diamonds");
NA_LOC(KaroButtonDrawToolTip,        "Draw");
NA_LOC(KaroButtonEraseToolTip,       "Eraser");
NA_LOC(KaroButtonExportToolTip,      "Export / Print");
NA_LOC(KaroButtonFileToolTip,        "File");
NA_LOC(KaroButtonGridToolTip,        "Grid");
// The hand tool allows to move the canvas by dragging with the mouse.
NA_LOC(KaroButtonHandToolTip,        "Hand");
NA_LOC(KaroButtonHelpToolTip,        "About and Help");
NA_LOC(KaroButtonHexagonsToolTip,    "Hexagons");
NA_LOC(KaroButtonLinesToolTip,       "Lines");
NA_LOC(KaroButtonPaintToolTip,       "Paint Brush");
NA_LOC(KaroButtonPreferencesToolTip, "Preferences");
NA_LOC(KaroButtonRectanglesToolTip,  "Rectangles");
NA_LOC(KaroButtonRulerToolTip,       "Ruler");
NA_LOC(KaroButtonSelectToolTip,      "Select");
NA_LOC(KaroButtonSymbolEditorToolTip,  "Symbol Editor");
NA_LOC(KaroButtonTextToolTip,        "Text");
NA_LOC(KaroButtonZoomInToolTip,      "Zoom In");
NA_LOC(KaroButtonZoomOutToolTip,     "Zoom Out");

// Strings for tooltip
NA_LOC(KaroButtonTextInputToolTip,   "Text input");
NA_LOC(KaroSpaceKey,                 "Space");
NA_LOC(KaroEscKey,                   "Esc");

// Strings for Preferences. CheckBoxes and Radio buttons.
NA_LOC(KaroPreferencesToolsPalette,           "Tools palette");
NA_LOC(KaroPreferencesAppearanceLight,        "Light");
NA_LOC(KaroPreferencesAppearanceDark,         "Dark");
NA_LOC(KaroPreferencesAppearanceSystem,       "System");
NA_LOC(KaroPreferencesSmall,                  "Small");
NA_LOC(KaroPreferencesMedium,                 "Medium");
NA_LOC(KaroPreferencesLarge,                  "Large");
NA_LOC(KaroPreferencesAutoCloseTools,         "Automatically minimize");
NA_LOC(KaroPreferencesToolTipsTitle,          "Tool tips");
NA_LOC(KaroPreferencesToolTipsVisible,        "Show tool tips");
NA_LOC(KaroPreferencesColorValuesVisible,     "Show color values");
NA_LOC(KaroPreferencesScrolling,              "Flip scroll direction");
NA_LOC(KaroPreferencesScrollWheelFlipNav,     "When navigating");
NA_LOC(KaroPreferencesScrollWheelFlipZoom,    "When zooming (hold ⌥)");
NA_LOC(KaroPreferencesScrollSpeedLabel,       "Scroll Speed");
NA_LOC(KaroPreferencesTabWhitespaces,         "Tab is replaced with");
NA_LOC(KaroPreferencesWhitespaces,              "spaces");
// "Graphic engine" is a technical term. Maybe not translatable.
NA_LOC(KaroPreferencesGraphicsEngine,         "Graphics engine");
NA_LOC(KaroPreferencesGraphicsEngineOpenGL,   "OpenGL");  // Do not translate.
NA_LOC(KaroPreferencesGraphicsEngineMetal,    "Metal");  // Do not translate.
NA_LOC(KaroPreferencesRulerSizeLabel,         "Ruler size");
NA_LOC(KaroPreferencesGridOpacityLabel,       "Grid opacity");

// Strings for document properties. Grid size, shape of document.
NA_LOC(KaroCanvasGridType,             "Grid Type");
NA_LOC(KaroCanvasSubdivisions,         "Subdivisions");
NA_LOC(KaroCanvasShowSubdivisions,     "Show");
NA_LOC(KaroCanvasGridSpacingLabel,     "Grid spacing");
NA_LOC(KaroCanvasGridLinesWidthLabel,  "Grid lines width");
// Aspect ratios of an image: Portrait, square and landscape
NA_LOC(KaroCanvasPortraitLabel,        "Portrait");
NA_LOC(KaroCanvasSquareLabel,          "Square"); // width and height are equal.
NA_LOC(KaroCanvasLandscapeLabel,       "Landscape");
NA_LOC(KaroCanvasPagesLabel,           "Pages");
NA_LOC(KaroCanvasShowPageBoundariesLabel, "Show page boundaries");
NA_LOC(KaroCanvasPageSetup,        "Page setup ...");

// Properties of symbols.
// Name of a symbol
NA_LOC(KaroSymbolEditNameLabel,   "Name");
// Drawing code of a symbol
NA_LOC(KaroSymbolEditCodeLabel,   "Code");
// Abbreviation for AmericanStandardCodeForInformationInterchange. Probably
// not translateable.
NA_LOC(KaroSymbolEditAsciiLabel,  "ASCII");
// Size of a symbol
NA_LOC(KaroSymbolEditSymbolLarge, "Large");
// Inverting the black color.
NA_LOC(KaroSymbolEditInvertBlack, "Invert Black");

// Exporting a drawing.
NA_LOC(KaroExportTitle,          "Export / Print");
NA_LOC(KaroExportMarginLabel,    "Margin"); // Distance to page boundary
NA_LOC(KaroExportPaddingLabelX,  "Padding x"); // Do not translate.
NA_LOC(KaroExportPaddingLabelY,  "y"); // Do not translate.
NA_LOC(KaroExportFontLabel,      "Font");
NA_LOC(KaroExportPrintBorder,    "Border");
NA_LOC(KaroExportPrintGrid,      "Grid");
NA_LOC(KaroExportSymmetry,       "Symmetric");
NA_LOC(KaroExportCompressHeightLabel, "Line height");
NA_LOC(KaroExportCompressHeight, "Compress"); // making height smaller.
NA_LOC(KaroExportAddCommentsLabel, "Comments");
NA_LOC(KaroExportAddComments,    "Enable");
NA_LOC(KaroExportPrintFitOnOnePage,    "Fit on one page");
NA_LOC(KaroExportPrintOnMultiplePages, "Print on multiple pages");

// Abbreviations for color spaces. Only translate if known to technical users.
NA_LOC(KaroColorspaceLabel, "Colors");
NA_LOC(KaroColorspaceRGB,   "RGB");
NA_LOC(KaroColorspaceCMYK,  "CMYK");

// Color names
NA_LOC(KaroColorName00, "Black");
NA_LOC(KaroColorName01, "85% Grey");
NA_LOC(KaroColorName02, "75% Grey");
NA_LOC(KaroColorName03, "65% Grey");
NA_LOC(KaroColorName04, "50% Grey");
NA_LOC(KaroColorName05, "35% Grey");
NA_LOC(KaroColorName06, "25% Grey");
NA_LOC(KaroColorName07, "15% Grey");
NA_LOC(KaroColorName08, "White");
NA_LOC(KaroColorName09, "Brilliant Black");
NA_LOC(KaroColorName10, "Light Red");
NA_LOC(KaroColorName11, "Light Orange");
NA_LOC(KaroColorName12, "Light Yellow");
NA_LOC(KaroColorName13, "Light Lime");
NA_LOC(KaroColorName14, "Light Green");
NA_LOC(KaroColorName15, "Light Cyan");
NA_LOC(KaroColorName16, "Light Blue");
NA_LOC(KaroColorName17, "Light Violet");
NA_LOC(KaroColorName18, "Light Purple");
NA_LOC(KaroColorName19, "Light Magenta");
NA_LOC(KaroColorName20, "Red");
NA_LOC(KaroColorName21, "Orange");
NA_LOC(KaroColorName22, "Yellow");
NA_LOC(KaroColorName23, "Lime");
NA_LOC(KaroColorName24, "Green");
NA_LOC(KaroColorName25, "Cyan");
NA_LOC(KaroColorName26, "Blue");
NA_LOC(KaroColorName27, "Violet");
NA_LOC(KaroColorName28, "Purple");
NA_LOC(KaroColorName29, "Magenta");
NA_LOC(KaroColorName30, "Dark Red");
NA_LOC(KaroColorName31, "Dark Orange");
NA_LOC(KaroColorName32, "Dark Yellow");
NA_LOC(KaroColorName33, "Dark Lime");
NA_LOC(KaroColorName34, "Dark Green");
NA_LOC(KaroColorName35, "Dark Cyan");
NA_LOC(KaroColorName36, "Dark Blue");
NA_LOC(KaroColorName37, "Dark Violett");
NA_LOC(KaroColorName38, "Dark Purple");
NA_LOC(KaroColorName39, "Dark Magenta");
NA_LOC(KaroColorName40, "Wood");
NA_LOC(KaroColorName41, "Caramel");
NA_LOC(KaroColorName42, "Mango");
NA_LOC(KaroColorName43, "Grass"); // like a green meadow
NA_LOC(KaroColorName44, "Forest");
NA_LOC(KaroColorName45, "Olive"); // like a green olive
NA_LOC(KaroColorName46, "Ocean");
NA_LOC(KaroColorName47, "Blueberry");
NA_LOC(KaroColorName48, "Lipstick");
NA_LOC(KaroColorName49, "Pig");

// Strings for language selection
NA_LOC(KaroPreferencesLanguage,               "Language / Idioma / 言語 / Sprache");
NA_LOC(KaroPreferencesLanguageSameAsSystem,   "Same as System");
NA_LOC(KaroPreferencesLanguageReport,         "Report bad translations...");
NA_LOC(KaroPreferencesLanguageBadTranslationTitle, "Report bad translations");
NA_LOC(KaroPreferencesLanguageBadTranslationText, "Some parts of this application have been translated by artificial intelligence. Help improve the translation by sending an email to karograph@manderc.com (link is in the about window). Please provide sufficient information to incorporate your suggestion at the proper place.\n\nYour help is greatly appreciated!");



// --- Non translated entries. ---



// The language strings are only availabe here in the english location file.
NA_LOC(KaroPreferencesLanguageDanish,         "Dansk");
NA_LOC(KaroPreferencesLanguageGerman,         "Deutsch");
NA_LOC(KaroPreferencesLanguageEnglish,        "English");
NA_LOC(KaroPreferencesLanguageSpanish,        "Español");
NA_LOC(KaroPreferencesLanguageFrench,         "Français");
NA_LOC(KaroPreferencesLanguageHindi,          "हिन्दी");
NA_LOC(KaroPreferencesLanguageJapanese,       "日本語");
NA_LOC(KaroPreferencesLanguageChinese,        "中文");

// The following strings are error messages and shall not be translated.
NA_LOC(KaroInvalidKaroDoc, "The file is not a valid Karo Graph document (First token 'HUESLIPAPIER' not present).");
NA_LOC(KaroInvalidEncoding, "The file is encoded with an endianness or line ending which this version of Karo Graph can not read: %s");
NA_LOC(KaroNewerVersion, "This file has been saved with a newer version.");
NA_LOC(KaroExpectedToken, "Token expected: %s");
NA_LOC(KaroUnknownGroup, "Unknown group: %s");
NA_LOC(KaroNoMoreData, "No more data to process.");
NA_LOC(KaroWrongEnd, "Wrong End-Token");
NA_LOC(KaroUnexpectedKey, "Unexpected Key: %s");
NA_LOC(KaroUnreadContents, "Unrecognized contents of the document have not been read.");
NA_LOC(KaroNoPageTable, "No page table found which could be read by this version of Karo Graph.");
NA_LOC(KaroNoPagesFound, "No pages found.");
NA_LOC(KaroOnlyFirstPageRead, "This version of Karo Graph can only read the first page.");
NA_LOC(KaroInvalidPageSize, "Invalid page size.");
NA_LOC(KaroPageSizeMustBeLess127, "This version of Karo Graph can only read pages up to 127 x 127 Hüsli.");
NA_LOC(KaroInvalidBlockCount, "Invalid block count.");
NA_LOC(KaroOnlySingleBlockRead, "This version of Karo Graph can only read pages with single blocks.");
NA_LOC(KaroInvalidBlockOffset, "Invalid block offset");
NA_LOC(KaroInvalidBlockSize, "Invalid block size.");
NA_LOC(KaroErasedInvalidContents, "Some contents of the document were invalid and have been erased.");
NA_LOC(KaroNoData, "No contents found for this file version.");

// Key symbols.
NA_LOC(KaroCommandSymbol, "⌘");
NA_LOC(KaroOptionSymbol,  "⌥");
NA_LOC(KaroDeltaSymbol,   "Δ");

// Tooltips for quick buttons.
NA_LOC(KaroQuickButtonToolTip1, "%s (1)");
NA_LOC(KaroQuickButtonToolTip2, "%s (2)");
NA_LOC(KaroQuickButtonToolTip3, "%s (3)");
NA_LOC(KaroQuickButtonToolTip4, "%s (4)");
NA_LOC(KaroQuickButtonToolTip5, "%s (5)");
NA_LOC(KaroQuickButtonToolTip6, "%s (6)");
NA_LOC(KaroQuickButtonToolTip7, "%s (7)");
NA_LOC(KaroQuickButtonToolTip8, "%s (8)");
NA_LOC(KaroQuickButtonToolTip9, "%s (9)");
NA_LOC(KaroQuickButtonToolTip0, "%s (0)");

// Entries in a dropdown menu. The first entry means: None of the options below.
NA_LOC(KaroExportCommentDoubleSlash,          "//");      // Do not translate.
NA_LOC(KaroExportCommentTripleSlash,          "///");     // Do not translate.
NA_LOC(KaroExportCommentSlashStar,            "/* */");   // Do not translate.
NA_LOC(KaroExportCommentSlashDoubleStar,      "/** */");  // Do not translate.
NA_LOC(KaroExportCommentSlashStarExclamation, "/*! */");  // Do not translate.
NA_LOC(KaroExportCommentHash,                 "#");       // Do not translate.
NA_LOC(KaroExportCommentPercent,              "%");       // Do not translate.
NA_LOC(KaroExportCommentExclamation,          "!");       // Do not translate.
NA_LOC(KaroExportCommentREM,                  "REM");     // Do not translate.
NA_LOC(KaroExportCommentApostroph,            "`");       // Do not translate.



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
