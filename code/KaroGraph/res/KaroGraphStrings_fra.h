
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
NA_LOC_LANG("fra");

// Hyperlink to online help. Do NOT translate!
NA_LOC(KaroApplicationHelpUrl, "http://manderc.com/apps/karograph/help/index_fra.php");
// Greeting message when opening the application. The %s are the application
// name and the version number. Example: "Welcome to KaroGraph Version 2.1.14"
NA_LOC(KaroNewVersionAlertTitle, "Bienvenue dans %s Version %s");
NA_LOC(KaroNewVersionDescription, "");
NA_LOC(KaroVersionBuild, "Version %s (Build %s)");

// File menu
NA_LOC(KaroMenuFile,           "Fichier");
NA_LOC(KaroMenuItemNew,         "Nouveau");
NA_LOC(KaroMenuItemOpen,        "Ouvrir ...");
NA_LOC(KaroMenuItemClose,       "Fermer");
NA_LOC(KaroMenuItemSave,        "Enregistrer");
NA_LOC(KaroMenuItemSaveAs,      "Enregistrer sous ...");
NA_LOC(KaroMenuItemSaveAll,     "Tout enregistrer");

NA_LOC(KaroMenuItemAdditionalView, "Vue supplémentaire");
NA_LOC(KaroMenuItemCanvas,      "Toile ...");
NA_LOC(KaroMenuItemSymbolEditor,"Éditeur de symboles ...");
NA_LOC(KaroMenuItemExport,      "Exporter ...");
NA_LOC(KaroMenuItemPrint,       "Imprimer ...");
NA_LOC(KaroMenuItemPreferences, "Préférences ...");

// Edit menu
NA_LOC(KaroMenuItemUndo,        "Annuler");
NA_LOC(KaroMenuItemRedo,        "Rétablir");

// Application
NA_LOC(KaroHelpWeb, "Aide en ligne");
NA_LOC(KaroMenuItemAbout,       "À propos et aide ...");
NA_LOC(KaroMenuItemQuitApp,     "Quitter");

// Window title. The %d denotes a number like 1, 2, 3...
NA_LOC(KaroNewDocumentWithNumber, "Nouveau document %");
NA_LOC(KaroNewDocumentButton, "Nouveau document");

// Document alerts
NA_LOC(KaroSaveDocumentQuestion, "Enregistrer le document?");
NA_LOC(KaroQuitWithoutSavingQuestion, "Quitter sans enregistrer?"); 
NA_LOC(KaroQuitWithoutSavingText, "Les documents suivants contiennent des modifications non enregistrées :\n%s");

// Error messages.
NA_LOC(KaroMetalNotSupportedTitle, "Veuillez quitter et rouvrir");
NA_LOC(KaroMetalNotSupportedText, "Sur certains systèmes macOS (principalement Sierra et High Sierra), les paramètres graphiques par défaut de Karo Graph sont incompatibles. Les paramètres graphiques par défaut ont été ajustés mais vous devez quitter l'application et la rouvrir.\n\nSi l'application ne démarre toujours pas après cela ou si l'application devient inutilisable en raison de graphiques manquants, veuillez visiter le site web des développeurs pour plus d'informations sur la façon d'obtenir une version fonctionnelle de cette application pour votre système et comment signaler l'erreur.\n\nDésolé pour ce désagrément et merci de votre coopération");

// Document loading error message. This is the title the user is presented with.
// The actual error messages are in english only and are not translated.
NA_LOC(KaroFileOpeningErrors, "Le fichier ne peut pas être entièrement lu.");
NA_LOC(KaroFileSaveErrorUrlUnusable, "Le chemin du fichier est inutilisable.");
NA_LOC(KaroFileSaveErrorUrlUnusableExplanation, "Le fichier a peut-être été déplacé ou supprimé entre-temps. Utilisez une autre URL pour enregistrer.");
NA_LOC(KaroFileSaveErrorDocAlreadyOpen, "Le fichier à l'URL choisie est déjà ouvert.");

// Strings for Buttons.
NA_LOC(KaroButtonDone,           "Terminé");
NA_LOC(KaroButtonCancel,         "Annuler");
NA_LOC(KaroButtonSave,           "Enregistrer");
NA_LOC(KaroButtonDiscard,        "Ignorer");
NA_LOC(KaroButtonQuit,           "Quitter");
NA_LOC(KaroButtonExport,         "Exporter ...");
NA_LOC(KaroButtonPrint,          "Imprimer ...");
NA_LOC(KaroButtonCompactToolTip, "Réduire (Tab)");
NA_LOC(KaroButtonExpandToolTip,  "Outils (Tab)");

// Strings for progress indication
NA_LOC(KaroProgressOpeningDocument,   "Ouverture du document ...");
NA_LOC(KaroProgressSavingDocument,    "Enregistrement du document ...");
NA_LOC(KaroProgressRevertingDocument, "Rétablissement du document ...");
NA_LOC(KaroProgressExportingDocument, "Exportation du document ...");
NA_LOC(KaroProgressPrintingDocument,  "Impression du document ...");

// Arrow Heads:
NA_LOC(KaroArrowHead1ToolTip, "Pointe de flèche 1");
NA_LOC(KaroArrowHead2ToolTip, "Pointe de flèche 2");
NA_LOC(KaroArrowHead3ToolTip, "Pointe de flèche 3");
NA_LOC(KaroArrowHead4ToolTip, "Pointe de flèche 4");
NA_LOC(KaroArrowHead5ToolTip, "Pointe de flèche 5");

// Line properties:
// A dotted line like so: . . . . . . . 
NA_LOC(KaroLineDottedToolTip, "Pointillé");
// A dashed line like so: - - - - - - -
NA_LOC(KaroLineDashedToolTip, "Tireté");
// Three line thicknesses: Thin, Medium, Thick
NA_LOC(KaroLineWidth1ToolTip, "Fin");
NA_LOC(KaroLineWidth3ToolTip, "Moyen");
NA_LOC(KaroLineWidth5ToolTip, "Épais");

// Strings for draw tool buttons.
NA_LOC(KaroButtonArrowToolTip,       "Flèches");
NA_LOC(KaroButtonCanvasToolTip,      "Toile");
// Centering the view of the document.
NA_LOC(KaroButtonCenterToolTip,      "Centrer le document");
NA_LOC(KaroButtonCrosshairToolTip,   "Réticule");
NA_LOC(KaroButtonDiamondsToolTip,    "Losanges");
NA_LOC(KaroButtonDocumentToolTip,    "Document");
NA_LOC(KaroButtonDrawToolTip,        "Dessiner");
NA_LOC(KaroButtonEraseToolTip,       "Effaceur");
NA_LOC(KaroButtonExportToolTip,      "Exporter / Imprimer");
NA_LOC(KaroButtonFileToolTip,        "Fichier");
NA_LOC(KaroButtonGridToolTip,        "Grille");
// The hand tool allows to move the canvas by dragging with the mouse.
NA_LOC(KaroButtonHandToolTip,        "Main");
NA_LOC(KaroButtonHelpToolTip,        "À propos et aide");
NA_LOC(KaroButtonHexagonsToolTip,    "Hexagones");
NA_LOC(KaroButtonLinesToolTip,       "Lignes");
NA_LOC(KaroButtonPaintToolTip,       "Pinceau");
NA_LOC(KaroButtonPreferencesToolTip, "Préférences");
NA_LOC(KaroButtonRectanglesToolTip,  "Rectangles");
NA_LOC(KaroButtonRulerToolTip,       "Règle");
NA_LOC(KaroButtonSelectToolTip,      "Sélectionner");
NA_LOC(KaroButtonSymbolEditorToolTip,  "Éditeur de symboles");
NA_LOC(KaroButtonTextToolTip,        "Texte");
NA_LOC(KaroButtonZoomInToolTip,      "Zoom avant");
NA_LOC(KaroButtonZoomOutToolTip,     "Zoom arrière");

// Strings for tooltip
NA_LOC(KaroButtonTextInputToolTip,   "Entrée de texte");
NA_LOC(KaroSpaceKey,                 "Espace");
NA_LOC(KaroEscKey,                   "Échap");

// Strings for Preferences. CheckBoxes and Radio buttons.
NA_LOC(KaroPreferencesToolsPalette,           "Palette d'outils");
NA_LOC(KaroPreferencesAppearanceLight,        "Clair");
NA_LOC(KaroPreferencesAppearanceDark,         "Sombre");
NA_LOC(KaroPreferencesAppearanceSystem,       "Système");
NA_LOC(KaroPreferencesSmall,                  "Petit");
NA_LOC(KaroPreferencesMedium,                 "Moyen");
NA_LOC(KaroPreferencesLarge,                  "Grand");
NA_LOC(KaroPreferencesAutoCloseTools,         "Réduire automatiquement");
NA_LOC(KaroPreferencesToolTipsTitle,          "Info-bulles");
NA_LOC(KaroPreferencesToolTipsVisible,        "Afficher les info-bulles");
NA_LOC(KaroPreferencesColorValuesVisible,     "Afficher les valeurs des couleurs");
NA_LOC(KaroPreferencesScrolling,              "Inverser le sens du défilement");
NA_LOC(KaroPreferencesScrollWheelFlipNav,     "Lors de la navigation");
NA_LOC(KaroPreferencesScrollWheelFlipZoom,    "Lors du zoom (maintenir ⌥)");
NA_LOC(KaroPreferencesScrollSpeedLabel,       "Vitesse de défilement");
NA_LOC(KaroPreferencesTabWhitespaces,         "La tabulation est remplacée par");
NA_LOC(KaroPreferencesWhitespaces,              "espaces");
// "Graphic engine" is a technical term. Maybe not translatable.
NA_LOC(KaroPreferencesGraphicsEngine,         "Moteur graphique");
NA_LOC(KaroPreferencesGraphicsEngineOpenGL,   "OpenGL");  // Do not translate.
NA_LOC(KaroPreferencesGraphicsEngineMetal,    "Metal");  // Do not translate.
NA_LOC(KaroPreferencesRulerSizeLabel,         "Taille de la règle");
NA_LOC(KaroPreferencesGridOpacityLabel,       "Opacité de la grille");

// Strings for document properties. Grid size, shape of document.
NA_LOC(KaroCanvasGridType,             "Type de grille");
NA_LOC(KaroCanvasSubdivisions,         "Sous-divisions");
NA_LOC(KaroCanvasShowSubdivisions,     "Afficher");
NA_LOC(KaroCanvasGridSpacingLabel,     "Espacement de la grille");
NA_LOC(KaroCanvasGridLinesWidthLabel,  "Épaisseur des lignes de la grille");
// Aspect ratios of an image: Portrait, square and landscape
NA_LOC(KaroCanvasPortraitLabel,        "Portrait");
NA_LOC(KaroCanvasSquareLabel,          "Carré"); // width and height are equal.
NA_LOC(KaroCanvasLandscapeLabel,       "Paysage");
NA_LOC(KaroCanvasPagesLabel,           "Pages");
NA_LOC(KaroCanvasShowPageBoundariesLabel, "Afficher les limites de la page");
NA_LOC(KaroCanvasPageSetup,        "Configuration de la page ...");

// Properties of symbols.
// Name of a symbol
NA_LOC(KaroSymbolEditNameLabel,   "Nom");
// Drawing code of a symbol
NA_LOC(KaroSymbolEditCodeLabel,   "Code");
// Abbreviation for AmericanStandardCodeForInformationInterchange. Probably
// not translateable.
NA_LOC(KaroSymbolEditAsciiLabel,  "ASCII");
// Size of a symbol
NA_LOC(KaroSymbolEditSymbolLarge, "Grand");
// Inverting the black color.
NA_LOC(KaroSymbolEditInvertBlack, "Inverser le noir");

// Exporting a drawing.
NA_LOC(KaroExportTitle,          "Exporter / Imprimer");
NA_LOC(KaroExportMarginLabel,    "Marge"); // Distance to page boundary
NA_LOC(KaroExportPaddingLabelX,  "Marge intérieure x"); // Do not translate.
NA_LOC(KaroExportPaddingLabelY,  "y"); // Do not translate.
NA_LOC(KaroExportFontLabel,      "Police");
NA_LOC(KaroExportPrintBorder,    "Bordure");
NA_LOC(KaroExportPrintGrid,      "Grille");
NA_LOC(KaroExportSymmetry,       "Symétrie");
NA_LOC(KaroExportCompressHeightLabel,  "Hauteur de ligne");
NA_LOC(KaroExportCompressHeight, "Compresser la hauteur"); // making height smaller.
NA_LOC(KaroExportAddCommentsLabel,     "Commentaires");
NA_LOC(KaroExportAddComments,    "Activer");
NA_LOC(KaroExportPrintFitOnOnePage,    "Ajuster sur une page");
NA_LOC(KaroExportPrintOnMultiplePages, "Imprimer sur plusieurs pages");

// Abbreviations for color spaces. Only translate if known to technical users.
NA_LOC(KaroColorspaceLabel, "Couleurs");
NA_LOC(KaroColorspaceRGB,   "RGB");
NA_LOC(KaroColorspaceCMYK,  "CMYK");

// Color names
NA_LOC(KaroColorName00, "Noir");
NA_LOC(KaroColorName01, "Gris 85%");
NA_LOC(KaroColorName02, "Gris 75%");
NA_LOC(KaroColorName03, "Gris 65%");
NA_LOC(KaroColorName04, "Gris 50%");
NA_LOC(KaroColorName05, "Gris 35%");
NA_LOC(KaroColorName06, "Gris 25%");
NA_LOC(KaroColorName07, "Gris 15%");
NA_LOC(KaroColorName08, "Blanc");
NA_LOC(KaroColorName09, "Noir brillant");
NA_LOC(KaroColorName10, "Rouge clair");
NA_LOC(KaroColorName11, "Orange clair");
NA_LOC(KaroColorName12, "Jaune clair");
NA_LOC(KaroColorName13, "Citron vert clair");
NA_LOC(KaroColorName14, "Vert clair");
NA_LOC(KaroColorName15, "Cyan clair");
NA_LOC(KaroColorName16, "Bleu clair");
NA_LOC(KaroColorName17, "Violet clair");
NA_LOC(KaroColorName18, "Pourpre clair");
NA_LOC(KaroColorName19, "Magenta clair");
NA_LOC(KaroColorName20, "Rouge");
NA_LOC(KaroColorName21, "Orange");
NA_LOC(KaroColorName22, "Jaune");
NA_LOC(KaroColorName23, "Citron vert");
NA_LOC(KaroColorName24, "Vert");
NA_LOC(KaroColorName25, "Cyan");
NA_LOC(KaroColorName26, "Bleu");
NA_LOC(KaroColorName27, "Violet");
NA_LOC(KaroColorName28, "Pourpre");
NA_LOC(KaroColorName29, "Magenta");
NA_LOC(KaroColorName30, "Rouge foncé");
NA_LOC(KaroColorName31, "Orange foncé");
NA_LOC(KaroColorName32, "Jaune foncé");
NA_LOC(KaroColorName33, "Citron vert foncé");
NA_LOC(KaroColorName34, "Vert foncé");
NA_LOC(KaroColorName35, "Cyan foncé");
NA_LOC(KaroColorName36, "Bleu foncé");
NA_LOC(KaroColorName37, "Violet foncé");
NA_LOC(KaroColorName38, "Pourpre foncé");
NA_LOC(KaroColorName39, "Magenta foncé");
NA_LOC(KaroColorName40, "Bois");
NA_LOC(KaroColorName41, "Caramel");
NA_LOC(KaroColorName42, "Mangue");
NA_LOC(KaroColorName43, "Herbe");
NA_LOC(KaroColorName44, "Forêt");
NA_LOC(KaroColorName45, "Olive");
NA_LOC(KaroColorName46, "Océan");
NA_LOC(KaroColorName47, "Myrtille");
NA_LOC(KaroColorName48, "Rouge à lèvres");
NA_LOC(KaroColorName49, "Cochon");

// Strings for language selection
NA_LOC(KaroPreferencesLanguage,               "Langue / Idioma / 言語 / Sprache");
NA_LOC(KaroPreferencesLanguageSameAsSystem,   "Même que le système");
NA_LOC(KaroPreferencesLanguageReport,         "Signaler des traductions incorrectes...");
NA_LOC(KaroPreferencesLanguageBadTranslationTitle, "Signaler des traductions incorrectes");
NA_LOC(KaroPreferencesLanguageBadTranslationText, "Certaines parties de cette application ont été traduites par intelligence artificielle. Aidez à améliorer la traduction en envoyant un e-mail à karograph@manderc.com (le lien se trouve dans la fenêtre À propos). Veuillez fournir suffisamment d'informations pour intégrer votre suggestion au bon endroit.\n\nVotre aide est grandement appréciée!");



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
