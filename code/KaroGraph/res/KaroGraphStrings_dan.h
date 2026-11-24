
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
// German
// Language abbreviation according to ISO 639-3
NA_LOC_LANG("dan");

// Hyperlink to online help. Do NOT translate!
NA_LOC(KaroApplicationHelpUrl, "http://manderc.com/apps/karograph/help/index.php");
// Greeting message when opening the application. The %s are the application
// name and the version number. Example: "Welcome to KaroGraph Version 2.1.14"
NA_LOC(KaroNewVersionAlertTitle, "Velkommen til %s version %s");
NA_LOC(KaroNewVersionDescription, "");
NA_LOC(KaroVersionBuild, "Version %s (Build %s)");

// File menu
NA_LOC(KaroMenuFile,            "Fil");
NA_LOC(KaroMenuItemNew,         "Ny");
NA_LOC(KaroMenuItemOpen,        "Åbn ...");
NA_LOC(KaroMenuItemClose,       "Luk");
NA_LOC(KaroMenuItemSave,        "Gem");
NA_LOC(KaroMenuItemSaveAs,      "Gem som ...");
NA_LOC(KaroMenuItemSaveAll,     "Gem alle");

NA_LOC(KaroMenuItemAdditionalView, "Yderligere visning");
NA_LOC(KaroMenuItemCanvas,      "Lærred ...");
NA_LOC(KaroMenuItemSymbolEditor,"Symbolredigering ...");
NA_LOC(KaroMenuItemExport,      "Eksporter ...");
NA_LOC(KaroMenuItemPrint,       "Udskriv ...");
NA_LOC(KaroMenuItemPreferences, "Indstillinger ...");

// Edit menu
NA_LOC(KaroMenuItemUndo,        "Fortryd");
NA_LOC(KaroMenuItemRedo,        "Omgør");

// Application
NA_LOC(KaroHelpWeb, "Online hjælp");
NA_LOC(KaroMenuItemAbout,       "Om og hjælp ..."); 
NA_LOC(KaroMenuItemQuitApp,     "Afslut");

// Window title. The %d denotes a number like 1, 2, 3...
NA_LOC(KaroNewDocumentWithNumber, "Nyt dokument %d");
NA_LOC(KaroNewDocumentButton, "Nyt dokument");

// Document alerts
NA_LOC(KaroSaveDocumentQuestion, "Gem dokumentet?");
NA_LOC(KaroQuitWithoutSavingQuestion, "Afslut uden at gemme?");
NA_LOC(KaroQuitWithoutSavingText, "Følgende dokumenter har ikke-gemte ændringer:\n%s");

// Error messages.
NA_LOC(KaroMetalNotSupportedTitle, "Afslut og genåbn venligst");
NA_LOC(KaroMetalNotSupportedText, "På visse macOS-systemer (primært Sierra og High Sierra) er Karo Graphs standard grafikindstillinger ikke kompatible. Standardindstillingen er nu blevet justeret, men du skal afslutte programmet og åbne det igen.\n\nHvis programmet stadig ikke starter derefter, eller hvis det bliver ubrugeligt på grund af manglende grafik, besøg venligst udviklerens hjemmeside for mere information om, hvordan du får en fungerende version til dit system, og hvordan du rapporterer fejlen.\n\nBeklager ulejligheden, og tak for din forståelse.");

// Document loading error message. This is the title the user is presented with.
// The actual error messages are in english only and are not translated.
NA_LOC(KaroFileOpeningErrors, "Filen kan ikke læses fuldstændigt.");
NA_LOC(KaroFileSaveErrorUrlUnusable, "Filstien kan ikke bruges.");
NA_LOC(KaroFileSaveErrorUrlUnusableExplanation, "Måske er filen blevet flyttet eller slettet imens. Brug en anden URL til at gemme.");
NA_LOC(KaroFileSaveErrorDocAlreadyOpen, "Filen på den valgte URL er allerede åben.");

// Strings for Buttons.
NA_LOC(KaroButtonDone,           "Færdig");
NA_LOC(KaroButtonCancel,         "Annuller");
NA_LOC(KaroButtonSave,           "Gem"); 
NA_LOC(KaroButtonDiscard,        "Forkast"); 
NA_LOC(KaroButtonQuit,           "Afslut"); 
NA_LOC(KaroButtonExport,         "Eksporter ...");
NA_LOC(KaroButtonPrint,          "Udskriv ...");
NA_LOC(KaroButtonCompactToolTip, "Sammenfold (Tab)");
NA_LOC(KaroButtonExpandToolTip,  "Værktøjer (Tab)");

// Strings for progress indication
NA_LOC(KaroProgressOpeningDocument,   "Åbner dokument ...");
NA_LOC(KaroProgressSavingDocument,    "Gemmer dokument ...");
NA_LOC(KaroProgressRevertingDocument, "Gendanner dokument ...");
NA_LOC(KaroProgressExportingDocument, "Eksporterer dokument ...");
NA_LOC(KaroProgressPrintingDocument,  "Udskriver dokument ...");

// Arrow Heads:
NA_LOC(KaroArrowHead1ToolTip, "Pilehoved 1");
NA_LOC(KaroArrowHead2ToolTip, "Pilehoved 2");
NA_LOC(KaroArrowHead3ToolTip, "Pilehoved 3");
NA_LOC(KaroArrowHead4ToolTip, "Pilehoved 4");
NA_LOC(KaroArrowHead5ToolTip, "Pilehoved 5");

// Line properties:
// A dotted line like so: . . . . . . . 
NA_LOC(KaroLineDottedToolTip, "Prikket");
// A dashed line like so: - - - - - - -
NA_LOC(KaroLineDashedToolTip, "Stiplet");
// Three line thicknesses: Thin, Medium, Thick
NA_LOC(KaroLineWidth1ToolTip, "Tynd");
NA_LOC(KaroLineWidth3ToolTip, "Medium");
NA_LOC(KaroLineWidth5ToolTip, "Tyk");

// Strings for draw tool buttons.
NA_LOC(KaroButtonArrowToolTip,       "Pile");
NA_LOC(KaroButtonCanvasToolTip,      "Lærred");
// Centering the view of the document.
NA_LOC(KaroButtonCenterToolTip,      "Centrer dokument");
NA_LOC(KaroButtonCrosshairToolTip,   "Sigtekorn");
NA_LOC(KaroButtonDocumentToolTip,    "Dokument"); 
NA_LOC(KaroButtonDiamondsToolTip,    "Diamanter");
NA_LOC(KaroButtonDrawToolTip,        "Tegn");
NA_LOC(KaroButtonEraseToolTip,       "Viskelæder");
NA_LOC(KaroButtonExportToolTip,      "Eksporter / Udskriv");
NA_LOC(KaroButtonFileToolTip,        "Fil");
NA_LOC(KaroButtonGridToolTip,        "Gitter");
// The hand tool allows to move the canvas by dragging with the mouse.
NA_LOC(KaroButtonHandToolTip,        "Hånd");
NA_LOC(KaroButtonHelpToolTip,        "Om og hjælp");
NA_LOC(KaroButtonHexagonsToolTip,    "Heksagoner");
NA_LOC(KaroButtonLinesToolTip,       "Linjer");
NA_LOC(KaroButtonPaintToolTip,       "Pensel");
NA_LOC(KaroButtonPreferencesToolTip, "Indstillinger");
NA_LOC(KaroButtonRectanglesToolTip,  "Rektangler");
NA_LOC(KaroButtonRulerToolTip,       "Lineal");
NA_LOC(KaroButtonSelectToolTip,      "Vælg");
NA_LOC(KaroButtonSymbolEditorToolTip,  "Symbolredigering");
NA_LOC(KaroButtonTextToolTip,        "Tekst");
NA_LOC(KaroButtonZoomInToolTip,      "Zoom ind");
NA_LOC(KaroButtonZoomOutToolTip,     "Zoom ud");

// Strings for tooltip
NA_LOC(KaroButtonTextInputToolTip,   "Tekstinput");
NA_LOC(KaroSpaceKey,                 "Mellemrum");
NA_LOC(KaroEscKey,                   "Esc");

// Strings for Preferences. CheckBoxes and Radio buttons.
NA_LOC(KaroPreferencesToolsPalette,           "Værktøjspalet");
NA_LOC(KaroPreferencesAppearanceLight,        "Lys");
NA_LOC(KaroPreferencesAppearanceDark,         "Mørk");
NA_LOC(KaroPreferencesAppearanceSystem,       "System");
NA_LOC(KaroPreferencesSmall,                  "Lille");
NA_LOC(KaroPreferencesMedium,                 "Mellem");
NA_LOC(KaroPreferencesLarge,                  "Stor");
NA_LOC(KaroPreferencesAutoCloseTools,         "Skjul automatisk");
NA_LOC(KaroPreferencesToolTipsTitle,          "Værktøjstips");
NA_LOC(KaroPreferencesToolTipsVisible,        "Vis værktøjstips");
NA_LOC(KaroPreferencesColorValuesVisible,     "Vis farveværdier");
NA_LOC(KaroPreferencesScrolling,              "Vend scrollretning");
NA_LOC(KaroPreferencesScrollWheelFlipNav,     "Ved navigation");
NA_LOC(KaroPreferencesScrollWheelFlipZoom,    "Ved zoom (hold ⌥)");
NA_LOC(KaroPreferencesScrollSpeedLabel,       "Scrollhastighed");
NA_LOC(KaroPreferencesTabWhitespaces,         "Tab erstattes med");
NA_LOC(KaroPreferencesWhitespaces,              "mellemrum");
// "Graphic engine" is a technical term. Maybe not translatable.
NA_LOC(KaroPreferencesGraphicsEngine,         "Grafikmotor");
NA_LOC(KaroPreferencesGraphicsEngineOpenGL,   "OpenGL");  // Do not translate.
NA_LOC(KaroPreferencesGraphicsEngineMetal,    "Metal");   // Do not translate.
NA_LOC(KaroPreferencesRulerSizeLabel,         "Linealstørrelse");
NA_LOC(KaroPreferencesGridOpacityLabel,       "Gitterets opacitet");

// Strings for document properties. Grid size, shape of document.
NA_LOC(KaroCanvasGridType,             "Gittertype");
NA_LOC(KaroCanvasSubdivisions,         "Underinddelinger");
NA_LOC(KaroCanvasShowSubdivisions,     "Vis");
NA_LOC(KaroCanvasGridSpacingLabel,     "Gitterafstand");
NA_LOC(KaroCanvasGridLinesWidthLabel,  "Gitterlinjers tykkelse");
// Aspect ratios of an image: Portrait, square and landscape
NA_LOC(KaroCanvasPortraitLabel,        "Portræt");
NA_LOC(KaroCanvasSquareLabel,          "Kvadrat"); // width and height are equal.
NA_LOC(KaroCanvasLandscapeLabel,       "Landskab");
NA_LOC(KaroCanvasPagesLabel,           "Sider");
NA_LOC(KaroCanvasShowPageBoundariesLabel, "Vis sidekanter");
NA_LOC(KaroCanvasPageSetup,        "Sideopsætning ...");

// Properties of symbols.
// Name of a symbol
NA_LOC(KaroSymbolEditNameLabel,   "Navn");
// Drawing code of a symbol
NA_LOC(KaroSymbolEditCodeLabel,   "Kode");
// Abbreviation for AmericanStandardCodeForInformationInterchange. Probably
// not translateable.
NA_LOC(KaroSymbolEditAsciiLabel,  "ASCII");
// Size of a symbol
NA_LOC(KaroSymbolEditSymbolLarge, "Stor");
// Inverting the black color.
NA_LOC(KaroSymbolEditInvertBlack, "Inverter sort");

// Exporting a drawing.
NA_LOC(KaroExportTitle,          "Eksport / Udskriv");
NA_LOC(KaroExportMarginLabel,    "Margin"); // Distance to page boundary
NA_LOC(KaroExportPaddingLabelX,  "Padding x"); // Do not translate.
NA_LOC(KaroExportPaddingLabelY,  "y"); // Do not translate.
NA_LOC(KaroExportFontLabel,      "Skrifttype");
NA_LOC(KaroExportPrintBorder,    "Kant");
NA_LOC(KaroExportPrintGrid,      "Gitter");
NA_LOC(KaroExportSymmetry,       "Symmetrisk");
NA_LOC(KaroExportCompressHeightLabel,  "Linjehøjde");
NA_LOC(KaroExportCompressHeight, "Komprimer højde"); // making height smaller.
NA_LOC(KaroExportAddCommentsLabel,     "Kommentarer");
NA_LOC(KaroExportAddComments,    "Aktivér");
NA_LOC(KaroExportPrintFitOnOnePage,    "Tilpas til én side");
NA_LOC(KaroExportPrintOnMultiplePages, "Udskriv på flere sider");

// Abbreviations for color spaces. Only translate if known to technical users.
NA_LOC(KaroColorspaceLabel, "Farver");
NA_LOC(KaroColorspaceRGB,   "RGB");
NA_LOC(KaroColorspaceCMYK,  "CMYK");

// Color names
NA_LOC(KaroColorName00, "Sort");
NA_LOC(KaroColorName01, "85% grå");
NA_LOC(KaroColorName02, "75% grå");
NA_LOC(KaroColorName03, "65% grå");
NA_LOC(KaroColorName04, "50% grå");
NA_LOC(KaroColorName05, "35% grå");
NA_LOC(KaroColorName06, "25% grå");
NA_LOC(KaroColorName07, "15% grå");
NA_LOC(KaroColorName08, "Hvid");
NA_LOC(KaroColorName09, "Kraftig sort");
NA_LOC(KaroColorName10, "Lys rød");
NA_LOC(KaroColorName11, "Lys orange");
NA_LOC(KaroColorName12, "Lys gul");
NA_LOC(KaroColorName13, "Lys lime");
NA_LOC(KaroColorName14, "Lys grøn");
NA_LOC(KaroColorName15, "Lys cyan");
NA_LOC(KaroColorName16, "Lys blå");
NA_LOC(KaroColorName17, "Lys violet");
NA_LOC(KaroColorName18, "Lys lilla");
NA_LOC(KaroColorName19, "Lys magenta");
NA_LOC(KaroColorName20, "Rød");
NA_LOC(KaroColorName21, "Orange");
NA_LOC(KaroColorName22, "Gul");
NA_LOC(KaroColorName23, "Lime");
NA_LOC(KaroColorName24, "Grøn");
NA_LOC(KaroColorName25, "Cyan");
NA_LOC(KaroColorName26, "Blå");
NA_LOC(KaroColorName27, "Violet");
NA_LOC(KaroColorName28, "Lilla");
NA_LOC(KaroColorName29, "Magenta");
NA_LOC(KaroColorName30, "Mørk rød");
NA_LOC(KaroColorName31, "Mørk orange");
NA_LOC(KaroColorName32, "Mørk gul");
NA_LOC(KaroColorName33, "Mørk lime");
NA_LOC(KaroColorName34, "Mørk grøn");
NA_LOC(KaroColorName35, "Mørk cyan");
NA_LOC(KaroColorName36, "Mørk blå");
NA_LOC(KaroColorName37, "Mørk violet");
NA_LOC(KaroColorName38, "Mørk lilla");
NA_LOC(KaroColorName39, "Mørk magenta");
NA_LOC(KaroColorName40, "Træ");
NA_LOC(KaroColorName41, "Karamel");
NA_LOC(KaroColorName42, "Mango");
NA_LOC(KaroColorName43, "Græs"); // like a green meadow
NA_LOC(KaroColorName44, "Skov");
NA_LOC(KaroColorName45, "Oliven"); // like a green olive
NA_LOC(KaroColorName46, "Ocean");
NA_LOC(KaroColorName47, "Blåbær");
NA_LOC(KaroColorName48, "Læbestift");
NA_LOC(KaroColorName49, "Gris");

// Strings for language selection
NA_LOC(KaroPreferencesLanguage,               "Sprog / Language / 言語 / Sprache");
NA_LOC(KaroPreferencesLanguageSameAsSystem,   "Samme som systemet");
NA_LOC(KaroPreferencesLanguageReport,         "Rapportér dårlige oversættelser...");
NA_LOC(KaroPreferencesLanguageBadTranslationTitle, "Rapportér dårlige oversættelser");
NA_LOC(KaroPreferencesLanguageBadTranslationText, "Nogle dele af dette program er oversat med kunstig intelligens. Hjælp med at forbedre oversættelsen ved at sende en e-mail til karograph@manderc.com (linket findes i Om-vinduet). Angiv venligst tilstrækkelige oplysninger, så dit forslag kan indsættes det rigtige sted.\n\nDin hjælp er meget værdsat!");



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
