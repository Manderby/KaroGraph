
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
NA_LOC_LANG("deu");

// Hyperlink to online help. Do NOT translate!
NA_LOC(KaroApplicationHelpUrl, "http://manderc.com/apps/karograph/help/index.php");
// Greeting message when opening the application. The %s are the application
// name and the version number. Example: "Welcome to KaroGraph Version 2.1.14"
NA_LOC(KaroNewVersionAlertTitle, "Willkommen bei %s Version %s");
NA_LOC(KaroNewVersionDescription, "");
NA_LOC(KaroVersionBuild, "Version %s (Build %s)");

// File menu
NA_LOC(KaroMenuFile,           "Datei");
NA_LOC(KaroMenuItemNew,         "Neu");
NA_LOC(KaroMenuItemOpen,        "Öffnen ...");
NA_LOC(KaroMenuItemClose,       "Schließen");
NA_LOC(KaroMenuItemSave,        "Speichern");
NA_LOC(KaroMenuItemSaveAs,      "Speichern unter ...");
NA_LOC(KaroMenuItemSaveAll,     "Alle speichern");

NA_LOC(KaroMenuItemAdditionalView, "Zusätzliche Ansicht");
NA_LOC(KaroMenuItemCanvas,      "Arbeitsfläche ...");
NA_LOC(KaroMenuItemSymbolEditor,"Symbol-Editor ...");
NA_LOC(KaroMenuItemExport,      "Exportieren ...");
NA_LOC(KaroMenuItemPrint,       "Drucken ...");
NA_LOC(KaroMenuItemPreferences, "Einstellungen ...");

// Edit menu
NA_LOC(KaroMenuItemUndo,        "Rückgängig");
NA_LOC(KaroMenuItemRedo,        "Wiederholen");

// Application
NA_LOC(KaroHelpWeb, "Online Hilfe");
NA_LOC(KaroMenuItemAbout,       "Über und Hilfe ...");
NA_LOC(KaroMenuItemQuitApp,     "Beenden");

// Window title. The %d denotes a number like 1, 2, 3...
NA_LOC(KaroNewDocumentWithNumber, "Neues Dokument %d");
NA_LOC(KaroNewDocumentButton, "Neues Dokument");

// Document alerts
NA_LOC(KaroSaveDocumentQuestion, "Dokument speichern?");
NA_LOC(KaroQuitWithoutSavingQuestion, "Ohne Speichern beenden?");  
NA_LOC(KaroQuitWithoutSavingText, "Die folgenden Dokumente enthalten ungespeicherte Änderungen:\n%s"); 

// Error messages.
NA_LOC(KaroMetalNotSupportedTitle, "Bitte beenden und neu öffnen");
NA_LOC(KaroMetalNotSupportedText, "Auf bestimmten macOS-Systemen (hauptsächlich Sierra und High Sierra) sind die Standardgrafikeinstellungen von Karo Graph nicht kompatibel. Die Standardgrafikeinstellung wurde jetzt angepasst, aber Sie müssen die Anwendung beenden und neu öffnen.\n\nWenn die Anwendung danach immer noch nicht startet oder die Anwendung aufgrund fehlender Grafiken nicht mehr nutzbar ist, besuchen Sie bitte die Website des Entwicklers, um weitere Informationen darüber zu erhalten, wie Sie eine funktionierende Version dieser Anwendung für Ihr System erhalten und wie Sie den Fehler melden können.\n\nEntschuldigung für die Unannehmlichkeiten und danke für Ihre Mitarbeit");

// Document loading error message. This is the title the user is presented with.
// The actual error messages are in english only and are not translated.
NA_LOC(KaroFileOpeningErrors, "Datei kann nicht vollständig gelesen werden."); 
NA_LOC(KaroFileSaveErrorUrlUnusable, "Der Dateipfad ist nicht verwendbar."); 
NA_LOC(KaroFileSaveErrorUrlUnusableExplanation, "Vielleicht wurde die Datei inzwischen verschoben oder gelöscht. Verwenden Sie eine andere URL zum Speichern."); 
NA_LOC(KaroFileSaveErrorDocAlreadyOpen, "Die Datei unter der gewählten URL ist bereits geöffnet."); 

// Strings for Buttons.
NA_LOC(KaroButtonDone,           "Fertig");
NA_LOC(KaroButtonCancel,         "Abbrechen");
NA_LOC(KaroButtonSave,           "Speichern"); 
NA_LOC(KaroButtonDiscard,        "Verwerfen"); 
NA_LOC(KaroButtonQuit,           "Beenden");
NA_LOC(KaroButtonExport,         "Exportieren ...");
NA_LOC(KaroButtonPrint,          "Drucken ...");
NA_LOC(KaroButtonCompactToolTip, "Ausblenden (Tab)");
NA_LOC(KaroButtonExpandToolTip,  "Werkzeuge (Tab)");

// Strings for progress indication
NA_LOC(KaroProgressOpeningDocument,   "Dokument wird geöffnet ...");
NA_LOC(KaroProgressSavingDocument,    "Dokument wird gespeichert ...");
NA_LOC(KaroProgressRevertingDocument, "Dokument wird zurückgesetzt ...");
NA_LOC(KaroProgressExportingDocument, "Dokument wird exportiert ...");
NA_LOC(KaroProgressPrintingDocument,  "Dokument wird gedruckt ...");

// Arrow Heads:
NA_LOC(KaroArrowHead1ToolTip, "Pfeilspitze 1");
NA_LOC(KaroArrowHead2ToolTip, "Pfeilspitze 2");
NA_LOC(KaroArrowHead3ToolTip, "Pfeilspitze 3");
NA_LOC(KaroArrowHead4ToolTip, "Pfeilspitze 4");
NA_LOC(KaroArrowHead5ToolTip, "Pfeilspitze 5");

// Line properties:
// A dotted line like so: . . . . . . . 
NA_LOC(KaroLineDottedToolTip, "Gepunktet");
// A dashed line like so: - - - - - - -
NA_LOC(KaroLineDashedToolTip, "Gestrichelt");
// Three line thicknesses: Thin, Medium, Thick
NA_LOC(KaroLineWidth1ToolTip, "Dünn");
NA_LOC(KaroLineWidth3ToolTip, "Mittel");
NA_LOC(KaroLineWidth5ToolTip, "Dick");

// Strings for draw tool buttons.
NA_LOC(KaroButtonArrowToolTip,       "Pfeile");
NA_LOC(KaroButtonCanvasToolTip,      "Arbeitsfläche");
// Centering the view of the document.
NA_LOC(KaroButtonCenterToolTip,      "Dokument zentrieren");
NA_LOC(KaroButtonCrosshairToolTip,   "Fadenkreuz");
NA_LOC(KaroButtonDiamondsToolTip,    "Diamanten");
NA_LOC(KaroButtonDocumentToolTip,    "Dokument");
NA_LOC(KaroButtonDrawToolTip,        "Zeichnen");
NA_LOC(KaroButtonEraseToolTip,       "Radierer");
NA_LOC(KaroButtonExportToolTip,      "Exportieren / Drucken");
NA_LOC(KaroButtonFileToolTip,        "Datei");
NA_LOC(KaroButtonGridToolTip,        "Raster");
// The hand tool allows to move the canvas by dragging with the mouse.
NA_LOC(KaroButtonHandToolTip,        "Hand");
NA_LOC(KaroButtonHelpToolTip,        "Über und Hilfe");
NA_LOC(KaroButtonHexagonsToolTip,    "Sechsecke");
NA_LOC(KaroButtonLinesToolTip,       "Linien");
NA_LOC(KaroButtonPaintToolTip,       "Pinsel");
NA_LOC(KaroButtonPreferencesToolTip, "Einstellungen");
NA_LOC(KaroButtonRectanglesToolTip,  "Rechtecke");
NA_LOC(KaroButtonRulerToolTip,       "Lineal");
NA_LOC(KaroButtonSelectToolTip,      "Auswählen");
NA_LOC(KaroButtonSymbolEditorToolTip,  "Symbol-Editor");
NA_LOC(KaroButtonTextToolTip,        "Text");
NA_LOC(KaroButtonZoomInToolTip,      "Vergrößern");
NA_LOC(KaroButtonZoomOutToolTip,     "Verkleinern");

// Strings for tooltip
NA_LOC(KaroButtonTextInputToolTip,   "Texteingabe");
NA_LOC(KaroSpaceKey,                 "Leertaste");
NA_LOC(KaroEscKey,                   "Esc");

// Strings for Preferences. CheckBoxes and Radio buttons.
NA_LOC(KaroPreferencesToolsPalette,           "Werkzeugpalette");
NA_LOC(KaroPreferencesAppearanceLight,        "Hell");
NA_LOC(KaroPreferencesAppearanceDark,         "Dunkel");
NA_LOC(KaroPreferencesAppearanceSystem,       "System");
NA_LOC(KaroPreferencesSmall,                  "Klein");
NA_LOC(KaroPreferencesMedium,                 "Mittel");
NA_LOC(KaroPreferencesLarge,                  "Groß");
NA_LOC(KaroPreferencesAutoCloseTools,         "Automatisch minimieren");
NA_LOC(KaroPreferencesToolTipsTitle,          "Tooltips");
NA_LOC(KaroPreferencesToolTipsVisible,        "Tooltips anzeigen");
NA_LOC(KaroPreferencesColorValuesVisible,     "Farbwerte anzeigen");
NA_LOC(KaroPreferencesScrolling,              "Scrollrichtung umkehren");
NA_LOC(KaroPreferencesScrollWheelFlipNav,     "Beim Navigieren");
NA_LOC(KaroPreferencesScrollWheelFlipZoom,    "Beim Zoomen (⌥ drücken)");
NA_LOC(KaroPreferencesScrollSpeedLabel,       "Scrollgeschwindigkeit");
NA_LOC(KaroPreferencesTabWhitespaces,         "Tabulator wird ersetzt durch");
NA_LOC(KaroPreferencesWhitespaces,              "Leerzeichen");
// "Graphic engine" is a technical term. Maybe not translatable.
NA_LOC(KaroPreferencesGraphicsEngine,         "Grafik-Engine");
NA_LOC(KaroPreferencesGraphicsEngineOpenGL,   "OpenGL");  // Nicht übersetzen.
NA_LOC(KaroPreferencesGraphicsEngineMetal,    "Metal");  // Nicht übersetzen.
NA_LOC(KaroPreferencesRulerSizeLabel,         "Größe des Lineals");
NA_LOC(KaroPreferencesGridOpacityLabel,       "Gitterdeckkraft");

// Strings for document properties. Grid size, shape of document.
NA_LOC(KaroCanvasGridType,             "Gittertyp");
NA_LOC(KaroCanvasSubdivisions,         "Unterteilungen");
NA_LOC(KaroCanvasShowSubdivisions,     "Anzeigen");
NA_LOC(KaroCanvasGridSpacingLabel,     "Gitterabstand");
NA_LOC(KaroCanvasGridLinesWidthLabel,  "Gitterlinienbreite");
// Aspect ratios of an image: Portrait, square and landscape
NA_LOC(KaroCanvasPortraitLabel,        "Hochformat");
NA_LOC(KaroCanvasSquareLabel,          "Quadrat"); // Breite und Höhe sind gleich.
NA_LOC(KaroCanvasLandscapeLabel,       "Querformat");
NA_LOC(KaroCanvasPagesLabel,           "Seiten");
NA_LOC(KaroCanvasShowPageBoundariesLabel, "Seitenbegrenzungen anzeigen");
NA_LOC(KaroCanvasPageSetup,        "Seiteneinrichtung ...");

// Properties of symbols.
// Name of a symbol Symbol
NA_LOC(KaroSymbolEditNameLabel,   "Name");
// Drawing code of a symbol
NA_LOC(KaroSymbolEditCodeLabel,   "Code");
// Abbreviation for AmericanStandardCodeForInformationInterchange. Probably
// not translateable.
NA_LOC(KaroSymbolEditAsciiLabel,  "ASCII");
// Size of a symbol
NA_LOC(KaroSymbolEditSymbolLarge, "Groß");
// Inverting the black color.
NA_LOC(KaroSymbolEditInvertBlack, "Schwarz umkehren");

// Exporting a drawing.
NA_LOC(KaroExportTitle,          "Exportieren / Drucken");
NA_LOC(KaroExportMarginLabel,    "Randabstand"); // Distance to page boundary
NA_LOC(KaroExportPaddingLabelX,  "Innenabstand x"); // Do not translate.
NA_LOC(KaroExportPaddingLabelY,  "y"); // Do not translate.
NA_LOC(KaroExportFontLabel,      "Schriftart");
NA_LOC(KaroExportPrintBorder,    "Rand");
NA_LOC(KaroExportPrintGrid,      "Gitter");
NA_LOC(KaroExportSymmetry,       "Symmetrisch");
NA_LOC(KaroExportCompressHeightLabel,  "Zeilenhöhe");
NA_LOC(KaroExportCompressHeight, "Höhe komprimieren"); // making height smaller.
NA_LOC(KaroExportAddCommentsLabel,     "Kommentare");
NA_LOC(KaroExportAddComments,    "Aktivieren");
NA_LOC(KaroExportPrintFitOnOnePage,    "Auf eine Seite passen");
NA_LOC(KaroExportPrintOnMultiplePages, "Auf mehrere Seiten drucken");

// Abbreviations for color spaces. Only translate if known to technical users.
NA_LOC(KaroColorspaceLabel, "Farben");
NA_LOC(KaroColorspaceRGB,   "RGB");
NA_LOC(KaroColorspaceCMYK,  "CMYK");

// Color names
NA_LOC(KaroColorName00, "Schwarz");
NA_LOC(KaroColorName01, "85% Grau");
NA_LOC(KaroColorName02, "75% Grau");
NA_LOC(KaroColorName03, "65% Grau");
NA_LOC(KaroColorName04, "50% Grau");
NA_LOC(KaroColorName05, "35% Grau");
NA_LOC(KaroColorName06, "25% Grau");
NA_LOC(KaroColorName07, "15% Grau");
NA_LOC(KaroColorName08, "Weiß");
NA_LOC(KaroColorName09, "Brillantschwarz");
NA_LOC(KaroColorName10, "Hellrot");
NA_LOC(KaroColorName11, "Hellorange");
NA_LOC(KaroColorName12, "Hellgelb");
NA_LOC(KaroColorName13, "Hellgrün");
NA_LOC(KaroColorName14, "Hellgrün");
NA_LOC(KaroColorName15, "Hellcyan");
NA_LOC(KaroColorName16, "Hellblau");
NA_LOC(KaroColorName17, "Hellviolett");
NA_LOC(KaroColorName18, "Helllila");
NA_LOC(KaroColorName19, "Hellmagenta");
NA_LOC(KaroColorName20, "Rot");
NA_LOC(KaroColorName21, "Orange");
NA_LOC(KaroColorName22, "Gelb");
NA_LOC(KaroColorName23, "Limette");
NA_LOC(KaroColorName24, "Grün");
NA_LOC(KaroColorName25, "Cyan");
NA_LOC(KaroColorName26, "Blau");
NA_LOC(KaroColorName27, "Violett");
NA_LOC(KaroColorName28, "Lila");
NA_LOC(KaroColorName29, "Magenta");
NA_LOC(KaroColorName30, "Dunkelrot");
NA_LOC(KaroColorName31, "Dunkelorange");
NA_LOC(KaroColorName32, "Dunkelgelb");
NA_LOC(KaroColorName33, "Dunkelgrün");
NA_LOC(KaroColorName34, "Dunkelgrün");
NA_LOC(KaroColorName35, "Dunkelcyan");
NA_LOC(KaroColorName36, "Dunkelblau");
NA_LOC(KaroColorName37, "Dunkelviolett");
NA_LOC(KaroColorName38, "Dunkellila");
NA_LOC(KaroColorName39, "Dunkelmagenta");
NA_LOC(KaroColorName40, "Holz");
NA_LOC(KaroColorName41, "Karamell");
NA_LOC(KaroColorName42, "Mango");
NA_LOC(KaroColorName43, "Gras"); // like a green meadow
NA_LOC(KaroColorName44, "Wald");
NA_LOC(KaroColorName45, "Olive"); // like a green olive
NA_LOC(KaroColorName46, "Ozean");
NA_LOC(KaroColorName47, "Blaubeere");
NA_LOC(KaroColorName48, "Lippenstift");
NA_LOC(KaroColorName49, "Schwein");

// Strings for language selection
NA_LOC(KaroPreferencesLanguage,               "Sprache / Language / Idioma / 言語");
NA_LOC(KaroPreferencesLanguageSameAsSystem,   "Wie System");
NA_LOC(KaroPreferencesLanguageReport,         "Schlechte Übersetzungen melden...");
NA_LOC(KaroPreferencesLanguageBadTranslationTitle, "Schlechte Übersetzungen melden");
NA_LOC(KaroPreferencesLanguageBadTranslationText, "Einige Teile dieser Anwendung wurden von künstlicher Intelligenz übersetzt. Helfen Sie, die Übersetzung zu verbessern, indem Sie eine E-Mail an karograph@manderc.com senden (der Link dazu findet sich im Info-Fenster). Bitte geben Sie ausreichend Informationen an, um Ihren Vorschlag an der richtigen Stelle zu integrieren.\n\nIhre Hilfe wird sehr geschätzt!");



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
