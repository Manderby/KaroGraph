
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
NA_LOC_LANG("jpn");

// Hyperlink to online help. Do NOT translate!
NA_LOC(KaroApplicationHelpUrl, "http://manderc.com/apps/karograph/help/index_eng.php");
// Greeting message when opening the application. The %s are the application
// name and the version number. Example: "Welcome to KaroGraph Version 2.1.14"
NA_LOC(KaroNewVersionAlertTitle, "%s バージョン %s へようこそ");
NA_LOC(KaroNewVersionDescription, "");
NA_LOC(KaroVersionBuild, "バージョン %s（ビルド %s）");

// File menu
NA_LOC(KaroMenuFile,           "ファイル");
NA_LOC(KaroMenuItemNew,         "新規作成");
NA_LOC(KaroMenuItemOpen,        "開く ...");
NA_LOC(KaroMenuItemClose,       "閉じる");
NA_LOC(KaroMenuItemSave,        "保存");
NA_LOC(KaroMenuItemSaveAs,      "名前を付けて保存 ...");
NA_LOC(KaroMenuItemSaveAll,     "すべて保存");

NA_LOC(KaroMenuItemAdditionalView, "追加ビュー");
NA_LOC(KaroMenuItemCanvas,      "キャンバス ...");
NA_LOC(KaroMenuItemSymbolEditor,"シンボルエディター ...");
NA_LOC(KaroMenuItemExport,      "エクスポート ...");
NA_LOC(KaroMenuItemPrint,       "印刷 ...");
NA_LOC(KaroMenuItemPreferences, "環境設定 ...");

// Edit menu
NA_LOC(KaroMenuItemUndo,        "元に戻す");
NA_LOC(KaroMenuItemRedo,        "やり直し");

// Application
NA_LOC(KaroHelpWeb, "オンラインヘルプ");
NA_LOC(KaroMenuItemAbout,       "バージョン情報とヘルプ ...");
NA_LOC(KaroMenuItemQuitApp,     "を終了");

// Window title. The %d denotes a number like 1, 2, 3...
NA_LOC(KaroNewDocumentWithNumber, "新規ドキュメント %d");
NA_LOC(KaroNewDocumentButton, "新規ドキュメント");

// Document alerts
NA_LOC(KaroSaveDocumentQuestion, "ドキュメントを保存しますか？");
NA_LOC(KaroQuitWithoutSavingQuestion, "保存せずに終了しますか？"); 
NA_LOC(KaroQuitWithoutSavingText, "次のドキュメントには未保存の変更があります：\n%s");

// Error messages.
NA_LOC(KaroMetalNotSupportedTitle, "終了してから再度開いてください");
NA_LOC(KaroMetalNotSupportedText, "macOSの一部のシステム（主にSierraおよびHigh Sierra）では、Karo Graphのデフォルトのグラフィック設定が互換性がない場合があります。デフォルトのグラフィック設定が調整されましたが、アプリケーションを終了してから再度開く必要があります。\n\nその後もアプリケーションが起動しない場合や、グラフィックが不足してアプリケーションを使用できない場合は、開発者のウェブサイトを訪問して、お使いのシステム用に動作するこのアプリケーションの動作バージョンを入手する方法やエラーを報告する方法についての詳細情報を入手してください。\n\nこの不便をおかけして申し訳ありませんが、ご協力をお願いいたします");

// Document loading error message. This is the title the user is presented with.
// The actual error messages are in english only and are not translated.
NA_LOC(KaroFileOpeningErrors, "ファイルを完全に読み取ることができません。");
NA_LOC(KaroFileSaveErrorUrlUnusable, "ファイルパスが使用できません。");
NA_LOC(KaroFileSaveErrorUrlUnusableExplanation, "ファイルが移動されたか削除された可能性があります。別のURLを使って保存してください。");
NA_LOC(KaroFileSaveErrorDocAlreadyOpen, "指定されたURLのファイルはすでに開かれています。");

// Strings for Buttons.
NA_LOC(KaroButtonDone,           "完了");
NA_LOC(KaroButtonCancel,         "キャンセル");
NA_LOC(KaroButtonSave,           "保存");
NA_LOC(KaroButtonDiscard,        "破棄");
NA_LOC(KaroButtonQuit,           "終了");
NA_LOC(KaroButtonExport,         "エクスポート...");
NA_LOC(KaroButtonPrint,          "印刷...");
NA_LOC(KaroButtonCompactToolTip, "折りたたむ（タブ）");
NA_LOC(KaroButtonExpandToolTip,  "ツール（タブ）");

// Strings for progress indication
NA_LOC(KaroProgressOpeningDocument,   "ドキュメントを開いています ...");
NA_LOC(KaroProgressSavingDocument,    "ドキュメントを保存しています ...");
NA_LOC(KaroProgressRevertingDocument, "ドキュメントを元に戻しています ...");
NA_LOC(KaroProgressExportingDocument, "ドキュメントをエクスポートしています ...");
NA_LOC(KaroProgressPrintingDocument,  "ドキュメントを印刷しています ...");

// Arrow Heads:
NA_LOC(KaroArrowHead1ToolTip, "矢印頭 1");
NA_LOC(KaroArrowHead2ToolTip, "矢印頭 2");
NA_LOC(KaroArrowHead3ToolTip, "矢印頭 3");
NA_LOC(KaroArrowHead4ToolTip, "矢印頭 4");
NA_LOC(KaroArrowHead5ToolTip, "矢印頭 5");

// Line properties:
// A dotted line like so: . . . . . . . 
NA_LOC(KaroLineDottedToolTip, "点線");
// A dashed line like so: - - - - - - -
NA_LOC(KaroLineDashedToolTip, "破線");
// Three line thicknesses: Thin, Medium, Thick
NA_LOC(KaroLineWidth1ToolTip, "細い");
NA_LOC(KaroLineWidth3ToolTip, "中くらい");
NA_LOC(KaroLineWidth5ToolTip, "太い");

// Strings for draw tool buttons.
NA_LOC(KaroButtonArrowToolTip,       "矢印");
NA_LOC(KaroButtonCanvasToolTip,      "キャンバス");
// Centering the view of the document.
NA_LOC(KaroButtonCenterToolTip,      "ドキュメントを中央に揃える");
NA_LOC(KaroButtonCrosshairToolTip,   "十字線");
NA_LOC(KaroButtonDiamondsToolTip,    "ダイヤモンド");
NA_LOC(KaroButtonDocumentToolTip,    "ドキュメント");
NA_LOC(KaroButtonDrawToolTip,        "描画");
NA_LOC(KaroButtonEraseToolTip,       "消しゴム");
NA_LOC(KaroButtonExportToolTip,      "エクスポート / 印刷");
NA_LOC(KaroButtonFileToolTip,        "ファイル");
NA_LOC(KaroButtonGridToolTip,        "グリッド");
// The hand tool allows to move the canvas by dragging with the mouse.
NA_LOC(KaroButtonHandToolTip,        "手");
NA_LOC(KaroButtonHelpToolTip,        "バージョン情報とヘルプ");
NA_LOC(KaroButtonHexagonsToolTip,    "六角形");
NA_LOC(KaroButtonLinesToolTip,       "線");
NA_LOC(KaroButtonPaintToolTip,       "ペイント ブラシ");
NA_LOC(KaroButtonPreferencesToolTip, "環境設定");
NA_LOC(KaroButtonRectanglesToolTip,  "四角形");
NA_LOC(KaroButtonRulerToolTip,       "定規");
NA_LOC(KaroButtonSelectToolTip,      "選択");
NA_LOC(KaroButtonSymbolEditorToolTip,  "シンボルエディター");
NA_LOC(KaroButtonTextToolTip,        "テキスト");
NA_LOC(KaroButtonZoomInToolTip,      "ズームイン");
NA_LOC(KaroButtonZoomOutToolTip,     "ズームアウト");

// Strings for tooltip
NA_LOC(KaroButtonTextInputToolTip,   "テキスト入力");
NA_LOC(KaroSpaceKey,                 "スペース");
NA_LOC(KaroEscKey,                   "Esc");

// Strings for Preferences. CheckBoxes and Radio buttons.
NA_LOC(KaroPreferencesToolsPalette,           "ツールパレット");
NA_LOC(KaroPreferencesAppearanceLight,        "ライト");
NA_LOC(KaroPreferencesAppearanceDark,         "ダーク");
NA_LOC(KaroPreferencesAppearanceSystem,       "システム");
NA_LOC(KaroPreferencesSmall,                  "小さい");
NA_LOC(KaroPreferencesMedium,                 "中くらい");
NA_LOC(KaroPreferencesLarge,                  "大きい");
NA_LOC(KaroPreferencesAutoCloseTools,         "自動的に最小化する");
NA_LOC(KaroPreferencesToolTipsTitle,          "ツールチップ");
NA_LOC(KaroPreferencesToolTipsVisible,        "ツールチップを表示");
NA_LOC(KaroPreferencesColorValuesVisible,     "色の値を表示");
NA_LOC(KaroPreferencesScrolling,              "スクロール方向を反転");
NA_LOC(KaroPreferencesScrollWheelFlipNav,     "ナビゲーション時");
NA_LOC(KaroPreferencesScrollWheelFlipZoom,    "ズーム時（⌥キーを押しながら）");
NA_LOC(KaroPreferencesScrollSpeedLabel,       "スクロール速度");
NA_LOC(KaroPreferencesTabWhitespaces,         "タブは次に置換されます");
NA_LOC(KaroPreferencesWhitespaces,              "個のスペース");
// "Graphic engine" is a technical term. Maybe not translatable.
NA_LOC(KaroPreferencesGraphicsEngine,         "グラフィックエンジン");
NA_LOC(KaroPreferencesGraphicsEngineOpenGL,   "OpenGL");  // Do not translate.
NA_LOC(KaroPreferencesGraphicsEngineMetal,    "Metal");  // Do not translate.
NA_LOC(KaroPreferencesRulerSizeLabel,         "定規のサイズ");
NA_LOC(KaroPreferencesGridOpacityLabel,       "グリッドの不透明度");

// Strings for document properties. Grid size, shape of document.
NA_LOC(KaroCanvasGridType,             "グリッドタイプ");
NA_LOC(KaroCanvasSubdivisions,         "サブディビジョン");
NA_LOC(KaroCanvasShowSubdivisions,     "表示");
NA_LOC(KaroCanvasGridSpacingLabel,     "グリッド間隔");
NA_LOC(KaroCanvasGridLinesWidthLabel,  "グリッド線の幅");
// Aspect ratios of an image: Portrait, square and landscape
NA_LOC(KaroCanvasPortraitLabel,        "ポートレート");
NA_LOC(KaroCanvasSquareLabel,          "正方形"); // width and height are equal.
NA_LOC(KaroCanvasLandscapeLabel,       "ランドスケープ");
NA_LOC(KaroCanvasPagesLabel,           "ページ");
NA_LOC(KaroCanvasShowPageBoundariesLabel, "ページ境界を表示");
NA_LOC(KaroCanvasPageSetup,        "ページ設定 ...");

// Properties of symbols.
// Name of a symbol
NA_LOC(KaroSymbolEditNameLabel,   "名前");
// Drawing code of a symbol
NA_LOC(KaroSymbolEditCodeLabel,   "コード");
// Abbreviation for AmericanStandardCodeForInformationInterchange. Probably
// not translateable.
NA_LOC(KaroSymbolEditAsciiLabel,  "ASCII");
// Size of a symbol
NA_LOC(KaroSymbolEditSymbolLarge, "大きい");
// Inverting the black color.
NA_LOC(KaroSymbolEditInvertBlack, "黒を反転");

// Exporting a drawing.
NA_LOC(KaroExportTitle,          "エクスポート / 印刷");
NA_LOC(KaroExportMarginLabel,    "マージン"); // Distance to page boundary
NA_LOC(KaroExportPaddingLabelX,  "パディング x"); // Do not translate.
NA_LOC(KaroExportPaddingLabelY,  "y"); // Do not translate.
NA_LOC(KaroExportFontLabel,      "フォント");
NA_LOC(KaroExportPrintBorder,    "境界線");
NA_LOC(KaroExportPrintGrid,      "グリッド");
NA_LOC(KaroExportSymmetry,       "対称");
NA_LOC(KaroExportCompressHeightLabel,  "行の高さ");
NA_LOC(KaroExportCompressHeight, "高さの圧縮"); // making height smaller.
NA_LOC(KaroExportAddCommentsLabel,     "コメント");
NA_LOC(KaroExportAddComments,    "有効にする");
NA_LOC(KaroExportPrintFitOnOnePage,    "1ページに収める");
NA_LOC(KaroExportPrintOnMultiplePages, "複数ページに印刷する");

// Abbreviations for color spaces. Only translate if known to technical users.
NA_LOC(KaroColorspaceLabel, "色");
NA_LOC(KaroColorspaceRGB,   "RGB");
NA_LOC(KaroColorspaceCMYK,  "CMYK");

// Color names
NA_LOC(KaroColorName00, "黒");
NA_LOC(KaroColorName01, "85% グレー");
NA_LOC(KaroColorName02, "75% グレー");
NA_LOC(KaroColorName03, "65% グレー");
NA_LOC(KaroColorName04, "50% グレー");
NA_LOC(KaroColorName05, "35% グレー");
NA_LOC(KaroColorName06, "25% グレー");
NA_LOC(KaroColorName07, "15% グレー");
NA_LOC(KaroColorName08, "白");
NA_LOC(KaroColorName09, "鮮明な黒");
NA_LOC(KaroColorName10, "薄い赤");
NA_LOC(KaroColorName11, "薄いオレンジ");
NA_LOC(KaroColorName12, "薄い黄色");
NA_LOC(KaroColorName13, "薄いライム");
NA_LOC(KaroColorName14, "薄い緑");
NA_LOC(KaroColorName15, "薄いシアン");
NA_LOC(KaroColorName16, "薄い青");
NA_LOC(KaroColorName17, "薄い紫");
NA_LOC(KaroColorName18, "薄い紫");
NA_LOC(KaroColorName19, "薄いマゼンタ");
NA_LOC(KaroColorName20, "赤");
NA_LOC(KaroColorName21, "オレンジ");
NA_LOC(KaroColorName22, "黄色");
NA_LOC(KaroColorName23, "ライム");
NA_LOC(KaroColorName24, "緑");
NA_LOC(KaroColorName25, "シアン");
NA_LOC(KaroColorName26, "青");
NA_LOC(KaroColorName27, "紫");
NA_LOC(KaroColorName28, "紫");
NA_LOC(KaroColorName29, "マゼンタ");
NA_LOC(KaroColorName30, "濃い赤");
NA_LOC(KaroColorName31, "濃いオレンジ");
NA_LOC(KaroColorName32, "濃い黄色");
NA_LOC(KaroColorName33, "濃いライム");
NA_LOC(KaroColorName34, "濃い緑");
NA_LOC(KaroColorName35, "濃いシアン");
NA_LOC(KaroColorName36, "濃い青");
NA_LOC(KaroColorName37, "濃い紫");
NA_LOC(KaroColorName38, "濃い紫");
NA_LOC(KaroColorName39, "濃いマゼンタ");
NA_LOC(KaroColorName40, "木材");
NA_LOC(KaroColorName41, "キャラメル");
NA_LOC(KaroColorName42, "マンゴー");
NA_LOC(KaroColorName43, "草"); // like a green meadow
NA_LOC(KaroColorName44, "森林");
NA_LOC(KaroColorName45, "オリーブ"); // like a green olive
NA_LOC(KaroColorName46, "海洋");
NA_LOC(KaroColorName47, "ブルーベリー");
NA_LOC(KaroColorName48, "口紅");
NA_LOC(KaroColorName49, "豚");

// Strings for language selection
NA_LOC(KaroPreferencesLanguage,               "言語 / Language / Sprache / Idioma");
NA_LOC(KaroPreferencesLanguageSameAsSystem,   "システムと同じ");
NA_LOC(KaroPreferencesLanguageReport,         "翻訳ミスを報告する...");
NA_LOC(KaroPreferencesLanguageBadTranslationTitle, "翻訳ミスを報告する");
NA_LOC(KaroPreferencesLanguageBadTranslationText, "このアプリケーションの一部は人工知能によって翻訳されています。翻訳を改善するために、karograph@manderc.com にメールを送信してください（リンクは情報ウィンドウにあります）。あなたの提案を適切な場所に組み込むための十分な情報を提供してください。\n\nあなたの助けは非常に感謝されます！");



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
