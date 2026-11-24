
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
NA_LOC_LANG("spa");

// Hyperlink to online help. Do NOT translate!
NA_LOC(KaroApplicationHelpUrl, "http://manderc.com/apps/karograph/help/index_eng.php");
// Greeting message when opening the application. The %s are the application
// name and the version number. Example: "Welcome to KaroGraph Version 2.1.14"
NA_LOC(KaroNewVersionAlertTitle, "Bienvenido a %s Versión %s");
NA_LOC(KaroNewVersionDescription, "");
NA_LOC(KaroVersionBuild, "Versión %s (Compilación %s)");

// File menu
NA_LOC(KaroMenuFile,           "Archivo");
NA_LOC(KaroMenuItemNew,         "Nuevo");
NA_LOC(KaroMenuItemOpen,        "Abrir ...");
NA_LOC(KaroMenuItemClose,       "Cerrar");
NA_LOC(KaroMenuItemSave,        "Guardar");
NA_LOC(KaroMenuItemSaveAs,      "Guardar como ...");
NA_LOC(KaroMenuItemSaveAll,     "Guardar todo");

NA_LOC(KaroMenuItemAdditionalView, "Vista adicional");
NA_LOC(KaroMenuItemCanvas,      "Lienzo ...");
NA_LOC(KaroMenuItemSymbolEditor,"Editor de Símbolos ...");
NA_LOC(KaroMenuItemExport,      "Exportar ...");
NA_LOC(KaroMenuItemPrint,       "Imprimir ...");
NA_LOC(KaroMenuItemPreferences, "Preferencias ...");

// Edit menu
NA_LOC(KaroMenuItemUndo,        "Deshacer");
NA_LOC(KaroMenuItemRedo,        "Rehacer");

// Application
NA_LOC(KaroHelpWeb, "Ayuda en línea");
NA_LOC(KaroMenuItemAbout,       "Acerca de y ayuda ...");
NA_LOC(KaroMenuItemQuitApp,     "Salir");

// Window title. The %d denotes a number like 1, 2, 3...
NA_LOC(KaroNewDocumentWithNumber, "Nuevo Documento %d");
NA_LOC(KaroNewDocumentButton, "Nuevo Documento");

// Document alerts
NA_LOC(KaroSaveDocumentQuestion, "¿Guardar el documento?");
NA_LOC(KaroQuitWithoutSavingQuestion, "¿Salir sin guardar?"); 
NA_LOC(KaroQuitWithoutSavingText, "Los siguientes documentos tienen cambios sin guardar:\n%s");

// Error messages.
NA_LOC(KaroMetalNotSupportedTitle, "Por favor, salga y vuelva a abrir");
NA_LOC(KaroMetalNotSupportedText, "En ciertos sistemas de macOS (principalmente Sierra y High Sierra), la configuración gráfica predeterminada de Karo Graph es incompatible. La configuración gráfica predeterminada se ha ajustado, pero necesita salir de la aplicación y volver a abrirla.\n\nSi la aplicación aún no se inicia después de eso o la aplicación se vuelve inutilizable debido a gráficos faltantes, visite el sitio web del desarrollador para obtener más información sobre cómo obtener una versión de esta aplicación que funcione en su sistema y cómo informar el error.\n\nDisculpe las molestias y gracias por su cooperación");

// Document loading error message. This is the title the user is presented with.
// The actual error messages are in english only and are not translated.
NA_LOC(KaroFileOpeningErrors, "El archivo no se puede leer completamente.");
NA_LOC(KaroFileSaveErrorUrlUnusable, "La ruta del archivo no es válida.");
NA_LOC(KaroFileSaveErrorUrlUnusableExplanation, "Es posible que el archivo haya sido movido o eliminado. Use una URL diferente para guardar.");
NA_LOC(KaroFileSaveErrorDocAlreadyOpen, "El archivo en la URL seleccionada ya está abierto.");

// Strings for Buttons.
NA_LOC(KaroButtonDone,           "Hecho");
NA_LOC(KaroButtonCancel,         "Cancelar");
NA_LOC(KaroButtonSave,           "Guardar");
NA_LOC(KaroButtonDiscard,        "Descartar");
NA_LOC(KaroButtonQuit,           "Salir");
NA_LOC(KaroButtonExport,         "Exportar ...");
NA_LOC(KaroButtonPrint,          "Imprimir ...");
NA_LOC(KaroButtonCompactToolTip, "Colapsar (Tab)");
NA_LOC(KaroButtonExpandToolTip,  "Herramientas (Tab)");

// Strings for progress indication
NA_LOC(KaroProgressOpeningDocument,   "Abriendo Documento ...");
NA_LOC(KaroProgressSavingDocument,    "Guardando Documento ...");
NA_LOC(KaroProgressRevertingDocument, "Revirtiendo Documento ...");
NA_LOC(KaroProgressExportingDocument, "Exportando Documento ...");
NA_LOC(KaroProgressPrintingDocument,  "Imprimir Documento ...");

// Arrow Heads:
NA_LOC(KaroArrowHead1ToolTip, "Punta de Flecha 1");
NA_LOC(KaroArrowHead2ToolTip, "Punta de Flecha 2");
NA_LOC(KaroArrowHead3ToolTip, "Punta de Flecha 3");
NA_LOC(KaroArrowHead4ToolTip, "Punta de Flecha 4");
NA_LOC(KaroArrowHead5ToolTip, "Punta de Flecha 5");

// Line properties:
// A dotted line like so: . . . . . . . 
NA_LOC(KaroLineDottedToolTip, "Punteado");
// A dashed line like so: - - - - - - -
NA_LOC(KaroLineDashedToolTip, "Guionado");
// Three line thicknesses: Thin, Medium, Thick
NA_LOC(KaroLineWidth1ToolTip, "Delgado");
NA_LOC(KaroLineWidth3ToolTip, "Mediano");
NA_LOC(KaroLineWidth5ToolTip, "Grueso");

// Strings for draw tool buttons.
NA_LOC(KaroButtonArrowToolTip,       "Flechas");
NA_LOC(KaroButtonCanvasToolTip,      "Lienzo");
// Centering the view of the document.
NA_LOC(KaroButtonCenterToolTip,      "Centrar Documento");
NA_LOC(KaroButtonCrosshairToolTip,   "Retícula");
NA_LOC(KaroButtonDiamondsToolTip,    "Diamantes");
NA_LOC(KaroButtonDocumentToolTip,    "Documento");
NA_LOC(KaroButtonDrawToolTip,        "Dibujar");
NA_LOC(KaroButtonEraseToolTip,       "Borrador");
NA_LOC(KaroButtonExportToolTip,      "Exportar / Imprimir");
NA_LOC(KaroButtonFileToolTip,        "Archivo");
NA_LOC(KaroButtonGridToolTip,        "Rejilla");
// The hand tool allows to move the canvas by dragging with the mouse.
NA_LOC(KaroButtonHandToolTip,        "Mano");
NA_LOC(KaroButtonHelpToolTip,        "Acerca de y ayuda");
NA_LOC(KaroButtonHexagonsToolTip,    "Hexágonos");
NA_LOC(KaroButtonLinesToolTip,       "Líneas");
NA_LOC(KaroButtonPaintToolTip,       "Pincel");
NA_LOC(KaroButtonPreferencesToolTip, "Preferencias");
NA_LOC(KaroButtonRectanglesToolTip,  "Rectángulos");
NA_LOC(KaroButtonRulerToolTip,       "Regla");
NA_LOC(KaroButtonSelectToolTip,      "Seleccionar");
NA_LOC(KaroButtonSymbolEditorToolTip,  "Editor de Símbolos");
NA_LOC(KaroButtonTextToolTip,        "Texto");
NA_LOC(KaroButtonZoomInToolTip,      "Acercar");
NA_LOC(KaroButtonZoomOutToolTip,     "Alejar");

// Strings for tooltip
NA_LOC(KaroButtonTextInputToolTip,   "Entrada de texto");
NA_LOC(KaroSpaceKey,                 "Espacio");
NA_LOC(KaroEscKey,                   "Esc");

// Strings for Preferences. CheckBoxes and Radio buttons.
NA_LOC(KaroPreferencesToolsPalette,           "Paleta de herramientas");
NA_LOC(KaroPreferencesAppearanceLight,        "Claro");
NA_LOC(KaroPreferencesAppearanceDark,         "Oscuro");
NA_LOC(KaroPreferencesAppearanceSystem,       "Sistema");
NA_LOC(KaroPreferencesSmall,                  "Pequeño");
NA_LOC(KaroPreferencesMedium,                 "Mediano");
NA_LOC(KaroPreferencesLarge,                  "Grande");
NA_LOC(KaroPreferencesAutoCloseTools,         "Minimizar automáticamente");
NA_LOC(KaroPreferencesToolTipsTitle,          "Información sobre herramientas");
NA_LOC(KaroPreferencesToolTipsVisible,        "Mostrar consejos de herramientas");
NA_LOC(KaroPreferencesColorValuesVisible,     "Mostrar valores de color");
NA_LOC(KaroPreferencesScrolling,              "Invertir dirección de desplazamiento");
NA_LOC(KaroPreferencesScrollWheelFlipNav,     "Al navegar");
NA_LOC(KaroPreferencesScrollWheelFlipZoom,    "Al hacer zoom (mantener ⌥)");
NA_LOC(KaroPreferencesScrollSpeedLabel,       "Velocidad de desplazamiento");
NA_LOC(KaroPreferencesTabWhitespaces,         "La tabulación se reemplaza por");
NA_LOC(KaroPreferencesWhitespaces,              "espacios");
// "Graphic engine" is a technical term. Maybe not translatable.
NA_LOC(KaroPreferencesGraphicsEngine,         "Motor gráfico");
NA_LOC(KaroPreferencesGraphicsEngineOpenGL,   "OpenGL");  // Do not translate.
NA_LOC(KaroPreferencesGraphicsEngineMetal,    "Metal");  // Do not translate.
NA_LOC(KaroPreferencesRulerSizeLabel,         "Tamaño de regla");
NA_LOC(KaroPreferencesGridOpacityLabel,       "Opacidad de rejilla");

// Strings for document properties. Grid size, shape of document.
NA_LOC(KaroCanvasGridType,             "Tipo de rejilla");
NA_LOC(KaroCanvasSubdivisions,         "Subdivisiones");
NA_LOC(KaroCanvasShowSubdivisions,     "Mostrar");
NA_LOC(KaroCanvasGridSpacingLabel,     "Espaciado de rejilla");
NA_LOC(KaroCanvasGridLinesWidthLabel,  "Ancho de líneas de rejilla");
// Aspect ratios of an image: Portrait, square and landscape
NA_LOC(KaroCanvasPortraitLabel,        "Vertical");
NA_LOC(KaroCanvasSquareLabel,          "Cuadrado"); // width and height are equal.
NA_LOC(KaroCanvasLandscapeLabel,       "Horizontal");
NA_LOC(KaroCanvasPagesLabel,           "Páginas");
NA_LOC(KaroCanvasShowPageBoundariesLabel, "Mostrar límites de página");
NA_LOC(KaroCanvasPageSetup,        "Configuración de página ...");

// Properties of symbols.
// Name of a symbol
NA_LOC(KaroSymbolEditNameLabel,   "Nombre");
// Drawing code of a symbol
NA_LOC(KaroSymbolEditCodeLabel,   "Código");
// Abbreviation for AmericanStandardCodeForInformationInterchange. Probably
// not translateable.
NA_LOC(KaroSymbolEditAsciiLabel,  "ASCII");
// Size of a symbol
NA_LOC(KaroSymbolEditSymbolLarge, "Grande");
// Inverting the black color.
NA_LOC(KaroSymbolEditInvertBlack, "Invertir Negro");

// Exporting a drawing.
NA_LOC(KaroExportTitle,          "Exportar / Imprimir");
NA_LOC(KaroExportMarginLabel,    "Margen"); // Distance to page boundary
NA_LOC(KaroExportPaddingLabelX,  "Relleno x"); // Do not translate.
NA_LOC(KaroExportPaddingLabelY,  "y"); // Do not translate.
NA_LOC(KaroExportFontLabel,      "Fuente");
NA_LOC(KaroExportPrintBorder,    "Borde");
NA_LOC(KaroExportPrintGrid,      "Rejilla");
NA_LOC(KaroExportSymmetry,       "Simétrico");
NA_LOC(KaroExportCompressHeightLabel,  "Altura de línea");
NA_LOC(KaroExportCompressHeight, "Comprimir altura"); // making height smaller.
NA_LOC(KaroExportAddCommentsLabel,     "Comentarios");
NA_LOC(KaroExportAddComments,    "Activar");
NA_LOC(KaroExportPrintFitOnOnePage,    "Ajustar en una página");
NA_LOC(KaroExportPrintOnMultiplePages, "Imprimir en varias páginas");

// Abbreviations for color spaces. Only translate if known to technical users.
NA_LOC(KaroColorspaceLabel, "Colores");
NA_LOC(KaroColorspaceRGB,   "RGB");
NA_LOC(KaroColorspaceCMYK,  "CMYK");

// Color names
NA_LOC(KaroColorName00, "Negro");
NA_LOC(KaroColorName01, "Gris 85%");
NA_LOC(KaroColorName02, "Gris 75%");
NA_LOC(KaroColorName03, "Gris 65%");
NA_LOC(KaroColorName04, "Gris 50%");
NA_LOC(KaroColorName05, "Gris 35%");
NA_LOC(KaroColorName06, "Gris 25%");
NA_LOC(KaroColorName07, "Gris 15%");
NA_LOC(KaroColorName08, "Blanco");
NA_LOC(KaroColorName09, "Negro Brillante");
NA_LOC(KaroColorName10, "Rojo Claro");
NA_LOC(KaroColorName11, "Naranja Claro");
NA_LOC(KaroColorName12, "Amarillo Claro");
NA_LOC(KaroColorName13, "Lima Claro");
NA_LOC(KaroColorName14, "Verde Claro");
NA_LOC(KaroColorName15, "Cian Claro");
NA_LOC(KaroColorName16, "Azul Claro");
NA_LOC(KaroColorName17, "Violeta Claro");
NA_LOC(KaroColorName18, "Púrpura Claro");
NA_LOC(KaroColorName19, "Magenta Claro");
NA_LOC(KaroColorName20, "Rojo");
NA_LOC(KaroColorName21, "Naranja");
NA_LOC(KaroColorName22, "Amarillo");
NA_LOC(KaroColorName23, "Lima");
NA_LOC(KaroColorName24, "Verde");
NA_LOC(KaroColorName25, "Cian");
NA_LOC(KaroColorName26, "Azul");
NA_LOC(KaroColorName27, "Violeta");
NA_LOC(KaroColorName28, "Púrpura");
NA_LOC(KaroColorName29, "Magenta");
NA_LOC(KaroColorName30, "Rojo Oscuro");
NA_LOC(KaroColorName31, "Naranja Oscuro");
NA_LOC(KaroColorName32, "Amarillo Oscuro");
NA_LOC(KaroColorName33, "Lima Oscuro");
NA_LOC(KaroColorName34, "Verde Oscuro");
NA_LOC(KaroColorName35, "Cian Oscuro");
NA_LOC(KaroColorName36, "Azul Oscuro");
NA_LOC(KaroColorName37, "Violeta Oscuro");
NA_LOC(KaroColorName38, "Púrpura Oscuro");
NA_LOC(KaroColorName39, "Magenta Oscuro");
NA_LOC(KaroColorName40, "Madera");
NA_LOC(KaroColorName41, "Caramelo");
NA_LOC(KaroColorName42, "Mango");
NA_LOC(KaroColorName43, "Hierba");
NA_LOC(KaroColorName44, "Bosque");
NA_LOC(KaroColorName45, "Oliva");
NA_LOC(KaroColorName46, "Océano");
NA_LOC(KaroColorName47, "Arándano");
NA_LOC(KaroColorName48, "Pintalabios");
NA_LOC(KaroColorName49, "Cerdo");

// Strings for language selection
NA_LOC(KaroPreferencesLanguage,               "Idioma / Language / 言語 / Sprache");
NA_LOC(KaroPreferencesLanguageSameAsSystem,   "Mismo que el Sistema");
NA_LOC(KaroPreferencesLanguageReport,         "Reportar traducciones incorrectas...");
NA_LOC(KaroPreferencesLanguageBadTranslationTitle, "Reportar traducciones incorrectas");
NA_LOC(KaroPreferencesLanguageBadTranslationText, "Algunas partes de esta aplicación han sido traducidas por inteligencia artificial. Ayude a mejorar la traducción enviando un correo electrónico a karograph@manderc.com (el enlace está en la ventana 'Acerca de'). Por favor, proporcione suficiente información para incorporar su sugerencia en el lugar adecuado.\n\n¡Su ayuda es muy apreciada!");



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
