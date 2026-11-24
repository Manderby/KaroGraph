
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
NA_LOC_LANG("hin");

// Hyperlink to online help. Do NOT translate!
NA_LOC(KaroApplicationHelpUrl, "http://manderc.com/apps/karograph/help/index.php");
// Greeting message when opening the application. The %s are the application
// name and the version number. Example: "Welcome to KaroGraph Version 2.1.14"
NA_LOC(KaroNewVersionAlertTitle, "%s के संस्करण %s में आपका स्वागत है");
NA_LOC(KaroNewVersionDescription, "");
NA_LOC(KaroVersionBuild, "संस्करण %s (बिल्ड %s)");

// File menu
NA_LOC(KaroMenuFile,            "फ़ाइल");
NA_LOC(KaroMenuItemNew,         "नया");
NA_LOC(KaroMenuItemOpen,        "खोलें ...");
NA_LOC(KaroMenuItemClose,       "बंद करें");
NA_LOC(KaroMenuItemSave,        "सहेजें");
NA_LOC(KaroMenuItemSaveAs,      "इस रूप में सहेजें ...");
NA_LOC(KaroMenuItemSaveAll,     "सभी सहेजें");

NA_LOC(KaroMenuItemAdditionalView, "अतिरिक्त दृश्य");
NA_LOC(KaroMenuItemCanvas,      "कैनवास ...");
NA_LOC(KaroMenuItemSymbolEditor,"प्रतीक संपादक ...");
NA_LOC(KaroMenuItemExport,      "निर्यात ...");
NA_LOC(KaroMenuItemPrint,       "मुद्रण ...");
NA_LOC(KaroMenuItemPreferences, "प्राथमिकताएँ ...");

// Edit menu
NA_LOC(KaroMenuItemUndo,        "पूर्ववत करें");
NA_LOC(KaroMenuItemRedo,        "पुनः करें");

// Application
NA_LOC(KaroHelpWeb, "ऑनलाइन सहायता");
NA_LOC(KaroMenuItemAbout,       "परिचय और सहायता ..."); 
NA_LOC(KaroMenuItemQuitApp,     "बाहर निकलें");

// Window title. The %d denotes a number like 1, 2, 3...
NA_LOC(KaroNewDocumentWithNumber, "नया दस्तावेज़ %d");
NA_LOC(KaroNewDocumentButton, "नया दस्तावेज़");

// Document alerts
NA_LOC(KaroSaveDocumentQuestion, "क्या आप दस्तावेज़ सहेजना चाहते हैं?");
NA_LOC(KaroQuitWithoutSavingQuestion, "बिना सहेजे बाहर निकलें?");
NA_LOC(KaroQuitWithoutSavingText, "निम्नलिखित दस्तावेज़ों में असहेजे परिवर्तन हैं:\n%s");

// Error messages.
NA_LOC(KaroMetalNotSupportedTitle, "कृपया ऐप बंद करें और पुनः खोलें");
NA_LOC(KaroMetalNotSupportedText, "macOS के कुछ सिस्टम (मुख्यतः Sierra और High Sierra) पर Karo Graph की डिफ़ॉल्ट ग्राफ़िक सेटिंग्स असंगत हैं। डिफ़ॉल्ट ग्राफ़िक सेटिंग अब समायोजित कर दी गई है, लेकिन आपको एप्लिकेशन बंद करके पुनः खोलना होगा।\n\nयदि इसके बाद भी एप्लिकेशन शुरू नहीं होता है या ग्राफ़िक्स अनुपलब्ध होने के कारण अनुपयोगी हो जाता है, तो कृपया डेवलपर वेबसाइट पर जाएँ जहाँ आपके सिस्टम के लिए कार्यशील संस्करण प्राप्त करने और त्रुटि रिपोर्ट करने की जानकारी उपलब्ध है।\n\nइस असुविधा के लिए क्षमा करें और आपके सहयोग के लिए धन्यवाद।");

// Document loading error message. This is the title the user is presented with.
// The actual error messages are in english only and are not translated.
NA_LOC(KaroFileOpeningErrors, "फ़ाइल को पूरी तरह पढ़ा नहीं जा सका।");
NA_LOC(KaroFileSaveErrorUrlUnusable, "फ़ाइल पथ अनुपयोगी है।");
NA_LOC(KaroFileSaveErrorUrlUnusableExplanation, "संभव है कि फ़ाइल इस बीच स्थानांतरित या हटा दी गई हो। सहेजने के लिए कोई अन्य URL उपयोग करें।");
NA_LOC(KaroFileSaveErrorDocAlreadyOpen, "चुने गए URL पर मौजूद फ़ाइल पहले से खुली हुई है।");

// Strings for Buttons.
NA_LOC(KaroButtonDone,           "पूर्ण");
NA_LOC(KaroButtonCancel,         "रद्द करें");
NA_LOC(KaroButtonSave,           "सहेजें"); 
NA_LOC(KaroButtonDiscard,        "छोड़ें"); 
NA_LOC(KaroButtonQuit,           "बाहर निकलें"); 
NA_LOC(KaroButtonExport,         "निर्यात करें ...");
NA_LOC(KaroButtonPrint,          "प्रिंट करें ...");
NA_LOC(KaroButtonCompactToolTip, "संक्षिप्त करें (Tab)");
NA_LOC(KaroButtonExpandToolTip,  "टूल्स (Tab)");

// Strings for progress indication
NA_LOC(KaroProgressOpeningDocument,   "दस्तावेज़ खोला जा रहा है ...");
NA_LOC(KaroProgressSavingDocument,    "दस्तावेज़ सहेजा जा रहा है ...");
NA_LOC(KaroProgressRevertingDocument, "दस्तावेज़ पूर्व स्थिति में लाया जा रहा है ...");
NA_LOC(KaroProgressExportingDocument, "दस्तावेज़ निर्यात किया जा रहा है ...");
NA_LOC(KaroProgressPrintingDocument,  "दस्तावेज़ प्रिंट किया जा रहा है ...");

// Arrow Heads:
NA_LOC(KaroArrowHead1ToolTip, "तीर सिरा 1");
NA_LOC(KaroArrowHead2ToolTip, "तीर सिरा 2");
NA_LOC(KaroArrowHead3ToolTip, "तीर सिरा 3");
NA_LOC(KaroArrowHead4ToolTip, "तीर सिरा 4");
NA_LOC(KaroArrowHead5ToolTip, "तीर सिरा 5");

// Line properties:
// A dotted line like so: . . . . . . . 
NA_LOC(KaroLineDottedToolTip, "बिंदुयुक्त");
// A dashed line like so: - - - - - - -
NA_LOC(KaroLineDashedToolTip, "डैशयुक्त");
// Three line thicknesses: Thin, Medium, Thick
NA_LOC(KaroLineWidth1ToolTip, "पतला");
NA_LOC(KaroLineWidth3ToolTip, "मध्यम");
NA_LOC(KaroLineWidth5ToolTip, "मोटा");

// Strings for draw tool buttons.
NA_LOC(KaroButtonArrowToolTip,       "तीर");
NA_LOC(KaroButtonCanvasToolTip,      "कैनवास");
// Centering the view of the document.
NA_LOC(KaroButtonCenterToolTip,      "दस्तावेज़ केंद्रित करें");
NA_LOC(KaroButtonCrosshairToolTip,   "क्रॉसहेयर");
NA_LOC(KaroButtonDocumentToolTip,    "दस्तावेज़"); 
NA_LOC(KaroButtonDiamondsToolTip,    "हीरे");
NA_LOC(KaroButtonDrawToolTip,        "ड्रा करें");
NA_LOC(KaroButtonEraseToolTip,       "इरेज़र");
NA_LOC(KaroButtonExportToolTip,      "निर्यात / प्रिंट");
NA_LOC(KaroButtonFileToolTip,        "फ़ाइल");
NA_LOC(KaroButtonGridToolTip,        "ग्रिड");
// The hand tool allows to move the canvas by dragging with the mouse.
NA_LOC(KaroButtonHandToolTip,        "हैंड");
NA_LOC(KaroButtonHelpToolTip,        "परिचय और सहायता");
NA_LOC(KaroButtonHexagonsToolTip,    "षट्भुज");
NA_LOC(KaroButtonLinesToolTip,       "रेखाएँ");
NA_LOC(KaroButtonPaintToolTip,       "पेंट ब्रश");
NA_LOC(KaroButtonPreferencesToolTip, "प्राथमिकताएँ");
NA_LOC(KaroButtonRectanglesToolTip,  "आयत");
NA_LOC(KaroButtonRulerToolTip,       "रूलर");
NA_LOC(KaroButtonSelectToolTip,      "चयन करें");
NA_LOC(KaroButtonSymbolEditorToolTip,  "प्रतीक संपादक");
NA_LOC(KaroButtonTextToolTip,        "पाठ");
NA_LOC(KaroButtonZoomInToolTip,      "ज़ूम इन");
NA_LOC(KaroButtonZoomOutToolTip,     "ज़ूम आउट");

// Strings for tooltip
NA_LOC(KaroButtonTextInputToolTip,   "पाठ इनपुट");
NA_LOC(KaroSpaceKey,                 "स्पेस");
NA_LOC(KaroEscKey,                   "एस्क");

// Strings for Preferences. CheckBoxes and Radio buttons.
NA_LOC(KaroPreferencesToolsPalette,           "टूल्स पैलेट");
NA_LOC(KaroPreferencesAppearanceLight,        "लाइट");
NA_LOC(KaroPreferencesAppearanceDark,         "डार्क");
NA_LOC(KaroPreferencesAppearanceSystem,       "सिस्टम");
NA_LOC(KaroPreferencesSmall,                  "छोटा");
NA_LOC(KaroPreferencesMedium,                 "मध्यम");
NA_LOC(KaroPreferencesLarge,                  "बड़ा");
NA_LOC(KaroPreferencesAutoCloseTools,         "स्वचालित रूप से छोटा करें");
NA_LOC(KaroPreferencesToolTipsTitle,          "टूलटिप्स");
NA_LOC(KaroPreferencesToolTipsVisible,        "टूलटिप्स दिखाएँ");
NA_LOC(KaroPreferencesColorValuesVisible,     "रंग मान दिखाएँ");
NA_LOC(KaroPreferencesScrolling,              "स्क्रॉल दिशा उलटें");
NA_LOC(KaroPreferencesScrollWheelFlipNav,     "नेविगेशन के दौरान");
NA_LOC(KaroPreferencesScrollWheelFlipZoom,    "ज़ूम करते समय (⌥ दबाकर)");
NA_LOC(KaroPreferencesScrollSpeedLabel,       "स्क्रॉल गति");
NA_LOC(KaroPreferencesTabWhitespaces,         "टैब को बदला जाए");
NA_LOC(KaroPreferencesWhitespaces,              "स्पेस");
NA_LOC(KaroPreferencesGraphicsEngine,         "ग्राफ़िक्स इंजन");
// "Graphic engine" is a technical term. Maybe not translatable.
NA_LOC(KaroPreferencesGraphicsEngineOpenGL,   "OpenGL");  // Do not translate.
NA_LOC(KaroPreferencesGraphicsEngineMetal,    "Metal");   // Do not translate.
NA_LOC(KaroPreferencesRulerSizeLabel,         "रूलर आकार");
NA_LOC(KaroPreferencesGridOpacityLabel,       "ग्रिड अपारदर्शिता");

// Strings for document properties. Grid size, shape of document.
NA_LOC(KaroCanvasGridType,             "ग्रिड प्रकार");
NA_LOC(KaroCanvasSubdivisions,         "उपविभाजन");
NA_LOC(KaroCanvasShowSubdivisions,     "दिखाएँ");
NA_LOC(KaroCanvasGridSpacingLabel,     "ग्रिड अंतर");
NA_LOC(KaroCanvasGridLinesWidthLabel,  "ग्रिड रेखा चौड़ाई");
// Aspect ratios of an image: Portrait, square and landscape
NA_LOC(KaroCanvasPortraitLabel,        "पोर्ट्रेट");
NA_LOC(KaroCanvasSquareLabel,          "वर्ग"); // width and height are equal.
NA_LOC(KaroCanvasLandscapeLabel,       "लैंडस्केप");
NA_LOC(KaroCanvasPagesLabel,           "पृष्ठ");
NA_LOC(KaroCanvasShowPageBoundariesLabel, "पृष्ठ सीमाएँ दिखाएँ");
NA_LOC(KaroCanvasPageSetup,        "पृष्ठ सेटअप ...");

// Properties of symbols.
// Name of a symbol
NA_LOC(KaroSymbolEditNameLabel,   "नाम");
// Drawing code of a symbol
NA_LOC(KaroSymbolEditCodeLabel,   "कोड");
// Abbreviation for AmericanStandardCodeForInformationInterchange. Probably
// not translateable.
NA_LOC(KaroSymbolEditAsciiLabel,  "ASCII");
// Size of a symbol
NA_LOC(KaroSymbolEditSymbolLarge, "बड़ा");
// Inverting the black color.
NA_LOC(KaroSymbolEditInvertBlack, "काला उलटें");

// Exporting a drawing.
NA_LOC(KaroExportTitle,          "निर्यात / प्रिंट");
NA_LOC(KaroExportMarginLabel,    "मार्जिन"); // Distance to page boundary
NA_LOC(KaroExportPaddingLabelX,  "पैडिंग x"); // Do not translate.
NA_LOC(KaroExportPaddingLabelY,  "y"); // Do not translate.
NA_LOC(KaroExportFontLabel,      "फ़ॉन्ट");
NA_LOC(KaroExportPrintBorder,    "बॉर्डर");
NA_LOC(KaroExportPrintGrid,      "ग्रिड");
NA_LOC(KaroExportSymmetry,       "सममित");
NA_LOC(KaroExportCompressHeightLabel,  "पंक्ति की ऊँचाई");
NA_LOC(KaroExportCompressHeight, "ऊँचाई संकुचित करें"); // making height smaller.
NA_LOC(KaroExportAddCommentsLabel,     "टिप्पणियाँ");
NA_LOC(KaroExportAddComments,    "सक्षम करें");
NA_LOC(KaroExportPrintFitOnOnePage,    "एक पृष्ठ में फिट करें");
NA_LOC(KaroExportPrintOnMultiplePages, "कई पृष्ठों पर प्रिंट करें");

// Abbreviations for color spaces. Only translate if known to technical users.
NA_LOC(KaroColorspaceLabel, "रंग");
NA_LOC(KaroColorspaceRGB,   "RGB");
NA_LOC(KaroColorspaceCMYK,  "CMYK");

// Color names
NA_LOC(KaroColorName00, "काला");
NA_LOC(KaroColorName01, "85% ग्रे");
NA_LOC(KaroColorName02, "75% ग्रे");
NA_LOC(KaroColorName03, "65% ग्रे");
NA_LOC(KaroColorName04, "50% ग्रे");
NA_LOC(KaroColorName05, "35% ग्रे");
NA_LOC(KaroColorName06, "25% ग्रे");
NA_LOC(KaroColorName07, "15% ग्रे");
NA_LOC(KaroColorName08, "सफेद");
NA_LOC(KaroColorName09, "शुद्ध काला");
NA_LOC(KaroColorName10, "हल्का लाल");
NA_LOC(KaroColorName11, "हल्का नारंगी");
NA_LOC(KaroColorName12, "हल्का पीला");
NA_LOC(KaroColorName13, "हल्का लाइम");
NA_LOC(KaroColorName14, "हल्का हरा");
NA_LOC(KaroColorName15, "हल्का सियान");
NA_LOC(KaroColorName16, "हल्का नीला");
NA_LOC(KaroColorName17, "हल्का बैंगनी");
NA_LOC(KaroColorName18, "हल्का पर्पल");
NA_LOC(KaroColorName19, "हल्का मैजेंटा");
NA_LOC(KaroColorName20, "लाल");
NA_LOC(KaroColorName21, "नारंगी");
NA_LOC(KaroColorName22, "पीला");
NA_LOC(KaroColorName23, "लाइम");
NA_LOC(KaroColorName24, "हरा");
NA_LOC(KaroColorName25, "सियान");
NA_LOC(KaroColorName26, "नीला");
NA_LOC(KaroColorName27, "बैंगनी");
NA_LOC(KaroColorName28, "पर्पल");
NA_LOC(KaroColorName29, "मैजेंटा");
NA_LOC(KaroColorName30, "गहरा लाल");
NA_LOC(KaroColorName31, "गहरा नारंगी");
NA_LOC(KaroColorName32, "गहरा पीला");
NA_LOC(KaroColorName33, "गहरा लाइम");
NA_LOC(KaroColorName34, "गहरा हरा");
NA_LOC(KaroColorName35, "गहरा सियान");
NA_LOC(KaroColorName36, "गहरा नीला");
NA_LOC(KaroColorName37, "गहरा बैंगनी");
NA_LOC(KaroColorName38, "गहरा पर्पल");
NA_LOC(KaroColorName39, "गहरा मैजेंटा");
NA_LOC(KaroColorName40, "लकड़ी");
NA_LOC(KaroColorName41, "कारमेल");
NA_LOC(KaroColorName42, "आम रंग");
NA_LOC(KaroColorName43, "घास");
NA_LOC(KaroColorName44, "जंगल");
NA_LOC(KaroColorName45, "जैतून");
NA_LOC(KaroColorName46, "समुद्र");
NA_LOC(KaroColorName47, "ब्लूबेरी");
NA_LOC(KaroColorName48, "लिपस्टिक");
NA_LOC(KaroColorName49, "सूअर");

// Strings for language selection
NA_LOC(KaroPreferencesLanguage,               "भाषा / Language / 言語 / Sprache");
NA_LOC(KaroPreferencesLanguageSameAsSystem,   "सिस्टम के समान");
NA_LOC(KaroPreferencesLanguageReport,         "खराब अनुवाद की रिपोर्ट करें...");
NA_LOC(KaroPreferencesLanguageBadTranslationTitle, "खराब अनुवाद की रिपोर्ट करें");
NA_LOC(KaroPreferencesLanguageBadTranslationText, "इस एप्लिकेशन के कुछ भागों का अनुवाद कृत्रिम बुद्धिमत्ता द्वारा किया गया है। karograph@manderc.com पर ईमेल भेजकर अनुवाद को बेहतर बनाने में सहायता करें (लिंक अबाउट विंडो में उपलब्ध है)। कृपया पर्याप्त जानकारी प्रदान करें ताकि आपके सुझाव को सही स्थान पर शामिल किया जा सके।\n\nआपके सहयोग के लिए बहुत धन्यवाद!");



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
