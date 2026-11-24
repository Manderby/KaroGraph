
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
NA_LOC_LANG("zho");

// Hyperlink to online help. Do NOT translate!
NA_LOC(KaroApplicationHelpUrl, "http://manderc.com/apps/karograph/help/index_eng.php");
// Greeting message when opening the application. The %s are the application
// name and the version number. Example: "Welcome to KaroGraph Version 2.1.14"
NA_LOC(KaroNewVersionAlertTitle, "欢迎使用 %s 版本 %s");
NA_LOC(KaroNewVersionDescription, "");
NA_LOC(KaroVersionBuild, "版本 %s（构建 %s");

// File menu
NA_LOC(KaroMenuFile,           "文件");
NA_LOC(KaroMenuItemNew,         "新建");
NA_LOC(KaroMenuItemOpen,        "打开 ...");
NA_LOC(KaroMenuItemClose,       "关闭");
NA_LOC(KaroMenuItemSave,        "保存");
NA_LOC(KaroMenuItemSaveAs,      "另存为 ...");
NA_LOC(KaroMenuItemSaveAll,     "全部保存");

NA_LOC(KaroMenuItemAdditionalView, "附加视图");
NA_LOC(KaroMenuItemCanvas,      "画布 ...");
NA_LOC(KaroMenuItemSymbolEditor,"符号编辑器 ...");
NA_LOC(KaroMenuItemExport,      "导出 ...");
NA_LOC(KaroMenuItemPrint,       "打印 ...");
NA_LOC(KaroMenuItemPreferences, "首选项 ...");

// Edit menu
NA_LOC(KaroMenuItemUndo,        "撤销");
NA_LOC(KaroMenuItemRedo,        "重做");

// Application
NA_LOC(KaroHelpWeb, "在线帮助");
NA_LOC(KaroMenuItemAbout,       "关于与帮助 ...");
NA_LOC(KaroMenuItemQuitApp,     "退出");

// Window title. The %d denotes a number like 1, 2, 3...
NA_LOC(KaroNewDocumentWithNumber, "新文档 %d");
NA_LOC(KaroNewDocumentButton, "新文档");

// Document alerts
NA_LOC(KaroSaveDocumentQuestion, "要保存文档吗？");
NA_LOC(KaroQuitWithoutSavingQuestion, "不保存就退出？"); 
NA_LOC(KaroQuitWithoutSavingText, "以下文档有未保存的更改：\n%s");

// Error messages.
NA_LOC(KaroMetalNotSupportedTitle, "请退出并重新打开");
NA_LOC(KaroMetalNotSupportedText, "在某些 macOS 系统（主要是 Sierra 和 High Sierra）上，Karo Graph 的默认图形设置不兼容。默认图形设置已经调整，但您需要退出应用程序并重新打开。\n\n如果在此之后应用程序仍然无法启动，或者由于缺少图形而导致应用程序无法使用，请访问开发者网站，了解有关如何获取适用于您的系统的可用版本以及如何报告错误的更多信息。\n\n对于造成的不便，我们深感抱歉，并感谢您的合作");

// Document loading error message. This is the title the user is presented with.
// The actual error messages are in english only and are not translated.
NA_LOC(KaroFileOpeningErrors, "文件无法完全读取");
NA_LOC(KaroFileSaveErrorUrlUnusable, "文件路径不可用。");
NA_LOC(KaroFileSaveErrorUrlUnusableExplanation, "文件可能已被移动或删除。请使用其他路径进行保存。");
NA_LOC(KaroFileSaveErrorDocAlreadyOpen, "所选路径的文件已被打开。");

// Strings for Buttons.
NA_LOC(KaroButtonDone,           "完成");
NA_LOC(KaroButtonCancel,         "取消");
NA_LOC(KaroButtonSave,           "保存");
NA_LOC(KaroButtonDiscard,        "放弃");
NA_LOC(KaroButtonQuit,           "退出");
NA_LOC(KaroButtonExport,         "导出 ...");
NA_LOC(KaroButtonPrint,          "打印 ...");
NA_LOC(KaroButtonCompactToolTip, "折叠（Tab）");
NA_LOC(KaroButtonExpandToolTip,  "工具（Tab）");

// Strings for progress indication
NA_LOC(KaroProgressOpeningDocument,   "正在打开文档 ...");
NA_LOC(KaroProgressSavingDocument,    "正在保存文档 ...");
NA_LOC(KaroProgressRevertingDocument, "正在恢复文档 ...");
NA_LOC(KaroProgressExportingDocument, "正在导出文档 ...");
NA_LOC(KaroProgressPrintingDocument,  "打印文档 ...");

// Arrow Heads:
NA_LOC(KaroArrowHead1ToolTip, "箭头头部 1");
NA_LOC(KaroArrowHead2ToolTip, "箭头头部 2");
NA_LOC(KaroArrowHead3ToolTip, "箭头头部 3");
NA_LOC(KaroArrowHead4ToolTip, "箭头头部 4");
NA_LOC(KaroArrowHead5ToolTip, "箭头头部 5");

// Line properties:
// A dotted line like so: . . . . . . . 
NA_LOC(KaroLineDottedToolTip, "点线");
// A dashed line like so: - - - - - - -
NA_LOC(KaroLineDashedToolTip, "虚线");
// Three line thicknesses: Thin, Medium, Thick
NA_LOC(KaroLineWidth1ToolTip, "细");
NA_LOC(KaroLineWidth3ToolTip, "中");
NA_LOC(KaroLineWidth5ToolTip, "粗");

// Strings for draw tool buttons.
NA_LOC(KaroButtonArrowToolTip,       "箭头");
NA_LOC(KaroButtonCanvasToolTip,      "画布");
// Centering the view of the document.
NA_LOC(KaroButtonCenterToolTip,      "居中文档");
NA_LOC(KaroButtonCrosshairToolTip,   "十字线");
NA_LOC(KaroButtonDiamondsToolTip,    "菱形");
NA_LOC(KaroButtonDocumentToolTip,    "文档");
NA_LOC(KaroButtonDrawToolTip,        "绘制");
NA_LOC(KaroButtonEraseToolTip,       "橡皮擦");
NA_LOC(KaroButtonExportToolTip,      "导出 / 打印");
NA_LOC(KaroButtonFileToolTip,        "文件");
NA_LOC(KaroButtonGridToolTip,        "网格");
// The hand tool allows to move the canvas by dragging with the mouse.
NA_LOC(KaroButtonHandToolTip,        "手动");
NA_LOC(KaroButtonHelpToolTip,        "关于与帮助");
NA_LOC(KaroButtonHexagonsToolTip,    "六边形");
NA_LOC(KaroButtonLinesToolTip,       "线条");
NA_LOC(KaroButtonPaintToolTip,       "画笔");
NA_LOC(KaroButtonPreferencesToolTip, "首选项");
NA_LOC(KaroButtonRectanglesToolTip,  "矩形");
NA_LOC(KaroButtonRulerToolTip,       "尺");
NA_LOC(KaroButtonSelectToolTip,      "选择");
NA_LOC(KaroButtonSymbolEditorToolTip,  "符号编辑器");
NA_LOC(KaroButtonTextToolTip,        "文本");
NA_LOC(KaroButtonZoomInToolTip,      "放大");
NA_LOC(KaroButtonZoomOutToolTip,     "缩小");

// Strings for tooltip
NA_LOC(KaroButtonTextInputToolTip,   "文本输入");
NA_LOC(KaroSpaceKey,                 "空格");
NA_LOC(KaroEscKey,                   "Esc");

// Strings for Preferences. CheckBoxes and Radio buttons.
NA_LOC(KaroPreferencesToolsPalette,           "工具面板");
NA_LOC(KaroPreferencesAppearanceLight,        "浅色");
NA_LOC(KaroPreferencesAppearanceDark,         "深色");
NA_LOC(KaroPreferencesAppearanceSystem,       "系统");
NA_LOC(KaroPreferencesSmall,                  "小");
NA_LOC(KaroPreferencesMedium,                 "中");
NA_LOC(KaroPreferencesLarge,                  "大");
NA_LOC(KaroPreferencesAutoCloseTools,         "自动最小化");
NA_LOC(KaroPreferencesToolTipsTitle,          "工具提示");
NA_LOC(KaroPreferencesToolTipsVisible,        "显示工具提示");
NA_LOC(KaroPreferencesColorValuesVisible,     "显示颜色数值");
NA_LOC(KaroPreferencesScrolling,              "反转滚动方向");
NA_LOC(KaroPreferencesScrollWheelFlipNav,     "导航时");
NA_LOC(KaroPreferencesScrollWheelFlipZoom,    "缩放时（按住⌥）");
NA_LOC(KaroPreferencesScrollSpeedLabel,       "滚动速度");
NA_LOC(KaroPreferencesTabWhitespaces,         "制表符将被替换为");
NA_LOC(KaroPreferencesWhitespaces,              "个空格");
// "Graphic engine" is a technical term. Maybe not translatable.
NA_LOC(KaroPreferencesGraphicsEngine,         "图形引擎");
NA_LOC(KaroPreferencesGraphicsEngineOpenGL,   "OpenGL");  // Do not translate.
NA_LOC(KaroPreferencesGraphicsEngineMetal,    "Metal");  // Do not translate.
NA_LOC(KaroPreferencesRulerSizeLabel,         "尺寸标尺");
NA_LOC(KaroPreferencesGridOpacityLabel,       "网格透明度");

// Strings for document properties. Grid size, shape of document.
NA_LOC(KaroCanvasGridType,             "网格类型");
NA_LOC(KaroCanvasSubdivisions,         "子分区");
NA_LOC(KaroCanvasShowSubdivisions,     "显示");
NA_LOC(KaroCanvasGridSpacingLabel,     "网格间距");
NA_LOC(KaroCanvasGridLinesWidthLabel,  "网格线宽度");
// Aspect ratios of an image: Portrait, square and landscape
NA_LOC(KaroCanvasPortraitLabel,        "纵向");
NA_LOC(KaroCanvasSquareLabel,          "方形"); // width and height are equal.
NA_LOC(KaroCanvasLandscapeLabel,       "横向");
NA_LOC(KaroCanvasPagesLabel,           "页面");
NA_LOC(KaroCanvasShowPageBoundariesLabel, "显示页面边界");
NA_LOC(KaroCanvasPageSetup,        "页面设置 ...");

// Properties of symbols.
// Name of a symbol
NA_LOC(KaroSymbolEditNameLabel,   "名称");
// Drawing code of a symbol
NA_LOC(KaroSymbolEditCodeLabel,   "代码");
// Abbreviation for AmericanStandardCodeForInformationInterchange. Probably
// not translateable.
NA_LOC(KaroSymbolEditAsciiLabel,  "ASCII");
// Size of a symbol
NA_LOC(KaroSymbolEditSymbolLarge, "大");
// Inverting the black color.
NA_LOC(KaroSymbolEditInvertBlack, "反转黑色");

// Exporting a drawing.
NA_LOC(KaroExportTitle,          "导出 / 打印");
NA_LOC(KaroExportMarginLabel,    "页边距"); // Distance to page boundary
NA_LOC(KaroExportPaddingLabelX,  "内边距 x"); // Do not translate.
NA_LOC(KaroExportPaddingLabelY,  "y"); // Do not translate.
NA_LOC(KaroExportFontLabel,      "字体");
NA_LOC(KaroExportPrintBorder,    "边框");
NA_LOC(KaroExportPrintGrid,      "网格");
NA_LOC(KaroExportSymmetry,       "对称");
NA_LOC(KaroExportCompressHeightLabel,  "行高");
NA_LOC(KaroExportCompressHeight, "压缩高度"); // making height smaller.
NA_LOC(KaroExportAddCommentsLabel,     "评论");
NA_LOC(KaroExportAddComments,    "启用");
NA_LOC(KaroExportPrintFitOnOnePage,    "适合一页");
NA_LOC(KaroExportPrintOnMultiplePages, "打印在多个页面");

// Abbreviations for color spaces. Only translate if known to technical users.
NA_LOC(KaroColorspaceLabel, "颜色");
NA_LOC(KaroColorspaceRGB,   "RGB");
NA_LOC(KaroColorspaceCMYK,  "CMYK");

// Color names
NA_LOC(KaroColorName00, "黑色");
NA_LOC(KaroColorName01, "85% 灰色");
NA_LOC(KaroColorName02, "75% 灰色");
NA_LOC(KaroColorName03, "65% 灰色");
NA_LOC(KaroColorName04, "50% 灰色");
NA_LOC(KaroColorName05, "35% 灰色");
NA_LOC(KaroColorName06, "25% 灰色");
NA_LOC(KaroColorName07, "15% 灰色");
NA_LOC(KaroColorName08, "白色");
NA_LOC(KaroColorName09, "亮黑色");
NA_LOC(KaroColorName10, "浅红色");
NA_LOC(KaroColorName11, "浅橙色");
NA_LOC(KaroColorName12, "浅黄色");
NA_LOC(KaroColorName13, "浅绿黄色");
NA_LOC(KaroColorName14, "浅绿色");
NA_LOC(KaroColorName15, "浅青色");
NA_LOC(KaroColorName16, "浅蓝色");
NA_LOC(KaroColorName17, "浅紫色");
NA_LOC(KaroColorName18, "浅紫罗兰色");
NA_LOC(KaroColorName19, "浅品红色");
NA_LOC(KaroColorName20, "红色");
NA_LOC(KaroColorName21, "橙色");
NA_LOC(KaroColorName22, "黄色");
NA_LOC(KaroColorName23, "绿黄色");
NA_LOC(KaroColorName24, "绿色");
NA_LOC(KaroColorName25, "青色");
NA_LOC(KaroColorName26, "蓝色");
NA_LOC(KaroColorName27, "紫色");
NA_LOC(KaroColorName28, "紫罗兰色");
NA_LOC(KaroColorName29, "品红色");
NA_LOC(KaroColorName30, "深红色");
NA_LOC(KaroColorName31, "深橙色");
NA_LOC(KaroColorName32, "深黄色");
NA_LOC(KaroColorName33, "深绿黄色");
NA_LOC(KaroColorName34, "深绿色");
NA_LOC(KaroColorName35, "深青色");
NA_LOC(KaroColorName36, "深蓝色");
NA_LOC(KaroColorName37, "深紫色");
NA_LOC(KaroColorName38, "深紫罗兰色");
NA_LOC(KaroColorName39, "深品红色");
NA_LOC(KaroColorName40, "木色");
NA_LOC(KaroColorName41, "焦糖色");
NA_LOC(KaroColorName42, "芒果色");
NA_LOC(KaroColorName43, "草色"); // 如绿草地
NA_LOC(KaroColorName44, "森林色");
NA_LOC(KaroColorName45, "橄榄色"); // 如绿橄榄
NA_LOC(KaroColorName46, "海洋色");
NA_LOC(KaroColorName47, "蓝莓色");
NA_LOC(KaroColorName48, "口红色");
NA_LOC(KaroColorName49, "粉红色");

// Strings for language selection
NA_LOC(KaroPreferencesLanguage,               "语言 / 言語 / Language / Sprache");
NA_LOC(KaroPreferencesLanguageSameAsSystem,   "跟随系统");
NA_LOC(KaroPreferencesLanguageReport,         "报告翻译不当...");
NA_LOC(KaroPreferencesLanguageBadTranslationTitle, "报告翻译不当");
NA_LOC(KaroPreferencesLanguageBadTranslationText, "此应用程序的部分内容是由人工智能翻译的。通过发送电子邮件至 karograph@manderc.com（链接在关于窗口中）帮助改进翻译。请提供足够的信息，以便将您的建议正确地整合到适当的位置。\n\n非常感谢您的帮助！");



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
