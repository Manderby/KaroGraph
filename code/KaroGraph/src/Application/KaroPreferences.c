
#include "KaroPreferences.h"

#include "NAApp/NAApp.h"
#include "NAApp/NAPreferences.h"
#include "NAUtility/NANotifier.h"
#include "NAUtility/NAString.h"

#include "../Presentation/KaroUIManager.h"
#include "KaroApplication.h"
#include "KaroCommon.h"



// Application preferences

enum{
  LastOpenedVersion,
  PreferredLanguage,
  FlipScrollNavigation,
  FlipScrollZoom,
  ScrollSpeed,
  TabToSpacesCount,
  ToolsAppearance,
  ToolsSize,
  AutoCloseTools,
  ToolTipsVisible,
  ColorValuesVisible,
  ColorValuesInCMYK,
  GraphicsEngine,
  RulerSize,
  GridOpacity,
  ApplicationPreferencesCount
};

KARO_DEF const char* karo_ApplicationPrefs[ApplicationPreferencesCount] = {
  [LastOpenedVersion]              = "lastOpenedVersion",
  [PreferredLanguage]              = "preferredLanguage",
  [FlipScrollNavigation]           = "flipScrollNavigation",
  [ScrollSpeed]                    = "scrollSpeed",
  [FlipScrollZoom]                 = "flipScrollZoom",
  [TabToSpacesCount]               = "tabToSpacesCount",
  [ToolsAppearance]                = "toolsAppearance",
  [ToolsSize]                      = "toolsSize",
  [AutoCloseTools]                 = "autoCloseTools",
  [ToolTipsVisible]                = "toolTipsVisible",
  [ColorValuesVisible]             = "colorValuesVisible",
  [ColorValuesInCMYK]              = "colorValuesInCMYK",
  [GraphicsEngine]                 = "graphicsEngine",
  [RulerSize]                      = "rulerSize",
  [GridOpacity]                    = "gridOpacity",
};

KARO_HDEF void karo_InitApplicationPreferences() {
  NAString* initialVersion = naNewStringWithFormat("0");
  NAString* storedValue = naInitPreferencesString(
    karo_ApplicationPrefs[LastOpenedVersion],
    initialVersion);
  naDelete(storedValue);
  naDelete(initialVersion);
  
  naInitPreferencesi64(
    karo_ApplicationPrefs[PreferredLanguage],
    0,
    0,
    NA_MAX_i64);
  naInitPreferencesBool(
    karo_ApplicationPrefs[FlipScrollNavigation],
    NA_FALSE);
  naInitPreferencesDouble(
    karo_ApplicationPrefs[ScrollSpeed],
    KARO_SCROLL_SPEED_DEFAULT,
    KARO_SCROLL_SPEED_MIN,
    KARO_SCROLL_SPEED_MAX);
  naInitPreferencesBool(
    karo_ApplicationPrefs[FlipScrollZoom],
    NA_FALSE);
  naInitPreferencesi64(
    karo_ApplicationPrefs[TabToSpacesCount],
    KARO_TAB_SPACES_DEFAULT,
    KARO_TAB_SPACES_MIN,
    KARO_TAB_SPACES_MAX);
  naInitPreferencesEnum(
    karo_ApplicationPrefs[ToolsAppearance],
    KARO_TOOLS_APPEARANCE_DARK,
    KARO_TOOLS_APPEARANCE_COUNT);
  naInitPreferencesEnum(
    karo_ApplicationPrefs[ToolsSize],
    KARO_TOOLS_SIZE_MEDIUM,
    KARO_TOOLS_SIZE_COUNT);
  naInitPreferencesBool(
    karo_ApplicationPrefs[AutoCloseTools],
    NA_FALSE);
  naInitPreferencesBool(
    karo_ApplicationPrefs[ToolTipsVisible],
    NA_TRUE);
  naInitPreferencesBool(
    karo_ApplicationPrefs[ColorValuesVisible],
    NA_FALSE);
  naInitPreferencesBool(
    karo_ApplicationPrefs[ColorValuesInCMYK],
    NA_FALSE);
  naInitPreferencesEnum(
    karo_ApplicationPrefs[GraphicsEngine],
    KARO_GRAPHICS_ENGINE_METAL,
    KARO_GRAPHICS_ENGINE_COUNT);
  naInitPreferencesDouble(
    karo_ApplicationPrefs[RulerSize],
    KARO_RULER_SIZE_DEFAULT,
    KARO_RULER_SIZE_MIN,
    KARO_RULER_SIZE_MAX);
  naInitPreferencesDouble(
    karo_ApplicationPrefs[GridOpacity],
    KARO_RULER_OPACITY_DEFAULT,
    KARO_RULER_OPACITY_MIN,
    KARO_RULER_OPACITY_MAX);
}

KARO_DEF NAString* karoNewPrefsLastOpenedVersion() {
  return naNewPreferencesString(karo_ApplicationPrefs[LastOpenedVersion]);
}
KARO_DEF void karoSetPrefsLastOpenedVersion(NAString* versionString) {
  naSetPreferencesString(karo_ApplicationPrefs[LastOpenedVersion], versionString);
}
KARO_DEF NALanguageCode3 karoGetPrefsPreferredLanguage() {
  return (NALanguageCode3)naGetPreferencesi64(karo_ApplicationPrefs[PreferredLanguage]);
}
KARO_DEF void karoSetPrefsPreferredLanguage(NALanguageCode3 languageCode) {
  NABool didChange = karoGetPrefsPreferredLanguage() != languageCode;
  naSetPreferencesi64(karo_ApplicationPrefs[PreferredLanguage], (int64)languageCode);
  KaroUIManager* uiManager = karoGetApplicationUIManager();
  if(didChange) {
    naPublish(
      uiManager,
      karoGetUIManagerTopic(),
      localizationChanged,
      NA_NULL);
  }

  naResetApplicationPreferredTranslatorLanguages();
  if(languageCode != 0) {
    naSetTranslatorLanguagePreference(languageCode);
  }
}
KARO_DEF NABool karoGetPrefsFlipScrollNavigation() {
  return naGetPreferencesBool(karo_ApplicationPrefs[FlipScrollNavigation]);
}
KARO_DEF NABool karoTogglePrefsFlipScrollNavigation() {
  return naTogglePreferencesBool(karo_ApplicationPrefs[FlipScrollNavigation]);
}
KARO_DEF NABool karoGetPrefsFlipScrollZoom() {
  return naGetPreferencesBool(karo_ApplicationPrefs[FlipScrollZoom]);
}
KARO_DEF NABool karoTogglePrefsFlipScrollZoom() {
  return naTogglePreferencesBool(karo_ApplicationPrefs[FlipScrollZoom]);
}
KARO_DEF double karoGetPrefsScrollSpeed() {
  return naGetPreferencesDouble(karo_ApplicationPrefs[ScrollSpeed]);
}
KARO_DEF void karoSetPrefsScrollSpeed(double speed) {
  naSetPreferencesDouble(karo_ApplicationPrefs[ScrollSpeed], speed);
}
KARO_DEF size_t karoGetPrefsTabToSpacesCount() {
  return (size_t)naGetPreferencesi64(karo_ApplicationPrefs[TabToSpacesCount]);
}
KARO_DEF void karoSetPrefsTabToSpacesCount(size_t count) {
  naSetPreferencesi64(karo_ApplicationPrefs[TabToSpacesCount], (int64)count);
}
KARO_DEF KaroToolsAppearance karoGetPrefsToolsAppearance() {
  return (KaroToolsAppearance)naGetPreferencesEnum(karo_ApplicationPrefs[ToolsAppearance]);
}
KARO_DEF void karoSetPrefsToolsAppearance(KaroToolsAppearance appearance) {
  NABool didChange = karoGetPrefsToolsAppearance() != appearance;
  naSetPreferencesEnum(karo_ApplicationPrefs[ToolsAppearance], appearance);
  KaroUIManager* uiManager = karoGetApplicationUIManager();
  if(didChange) {
    naPublish(
      uiManager,
      karoGetUIManagerTopic(),
      toolsAppearanceChanged,
      NA_NULL);
  }
}
KARO_DEF KaroToolsSize karoGetPrefsToolsSize() {
  return (KaroToolsSize)naGetPreferencesEnum(karo_ApplicationPrefs[ToolsSize]);
}
KARO_DEF void karoSetPrefsToolsSize(KaroToolsSize toolsSize) {
  NABool didChange = karoGetPrefsToolsSize() != toolsSize;
  naSetPreferencesEnum(karo_ApplicationPrefs[ToolsSize], toolsSize);
  KaroUIManager* uiManager = karoGetApplicationUIManager();
  // Upon application startup, it may happen that the uiManager is not yet
  // created.
  if(didChange && uiManager) {
    naPublish(
      uiManager,
      karoGetUIManagerTopic(),
      toolsAppearanceChanged,
      NA_NULL);
  }
}
KARO_DEF NABool karoGetPrefsAutoCloseTools() {
  return naGetPreferencesBool(karo_ApplicationPrefs[AutoCloseTools]);
}
KARO_DEF NABool karoTogglePrefsAutoCloseTools() {
  return naTogglePreferencesBool(karo_ApplicationPrefs[AutoCloseTools]);
}
KARO_DEF NABool karoGetPrefsToolTipsVisible() {
  return naGetPreferencesBool(karo_ApplicationPrefs[ToolTipsVisible]);
}
KARO_DEF NABool karoTogglePrefsToolTipsVisible() {
  return naTogglePreferencesBool(karo_ApplicationPrefs[ToolTipsVisible]);
}
KARO_DEF NABool karoGetPrefsColorValuesVisible() {
  return naGetPreferencesBool(karo_ApplicationPrefs[ColorValuesVisible]);
}
KARO_DEF NABool karoTogglePrefsColorValuesVisible() {
  return naTogglePreferencesBool(karo_ApplicationPrefs[ColorValuesVisible]);
}
KARO_DEF NABool karoGetPrefsColorValuesInCMYK() {
  return naGetPreferencesBool(karo_ApplicationPrefs[ColorValuesInCMYK]);
}
KARO_DEF void karoSetPrefsColorValuesInCMYK(NABool inCMYK) {
  naSetPreferencesBool(karo_ApplicationPrefs[ColorValuesInCMYK], inCMYK);
}
KARO_DEF KaroGraphicsEngine karoGetPrefsGraphicsEngine() {
  return (KaroGraphicsEngine)naGetPreferencesEnum(karo_ApplicationPrefs[GraphicsEngine]);
}
KARO_DEF void karoSetPrefsGraphicsEngine(KaroGraphicsEngine engine) {
  NABool didChange = karoGetPrefsGraphicsEngine() != engine;
  naSetPreferencesEnum(karo_ApplicationPrefs[GraphicsEngine], engine);
  KaroUIManager* uiManager = karoGetApplicationUIManager();
  // Upon application startup, it may happen that the uiManager is not yet
  // created.
  if(didChange && uiManager) {
    naPublish(
      uiManager,
      karoGetUIManagerTopic(),
      graphicsEngineChanged,
      NA_NULL);
  }
}
KARO_DEF double karoGetPrefsRulerSize() {
  return naGetPreferencesDouble(karo_ApplicationPrefs[RulerSize]);
}
KARO_DEF void karoSetPrefsRulerSize(double size) {
  NABool didChange = karoGetPrefsRulerSize() != size;
  naSetPreferencesDouble(karo_ApplicationPrefs[RulerSize], size);
  if(didChange) {
    naPublish(
      karoGetApplicationUIManager(),
      karoGetUIManagerTopic(),
      visualRepresentationChanged,
      NA_NULL);
  }
}
KARO_DEF double karoGetPrefsGridOpacity() {
  return naGetPreferencesDouble(karo_ApplicationPrefs[GridOpacity]);
}
KARO_DEF void karoSetPrefsGridOpacity(double opacity) {
  NABool didChange = karoGetPrefsGridOpacity() != opacity;
  naSetPreferencesDouble(karo_ApplicationPrefs[GridOpacity], opacity);
  if(didChange) {
    naPublish(
      karoGetApplicationUIManager(),
      karoGetUIManagerTopic(),
      visualRepresentationChanged,
      NA_NULL);
  }
}



// Tools preferences

enum{
  CurrentTool,
  GridVisible,
  RulerVisible,
  CrosshairVisible,
  ToolsPreferencesCount,
};

KARO_DEF const char* karo_ToolsPrefs[ToolsPreferencesCount] = {
  [CurrentTool]              = "currentTool",
  [GridVisible]              = "gridVisible",
  [RulerVisible]             = "rulerVisible",
  [CrosshairVisible]         = "crosshairVisible",
};

KARO_HDEF void karo_InitToolsPreferences() {
  naInitPreferencesEnum(
    karo_ToolsPrefs[CurrentTool],
    KARO_TOOL_DRAW,
    KARO_TOOL_COUNT);    
  naInitPreferencesBool(
    karo_ToolsPrefs[GridVisible],
    NA_TRUE);
  naInitPreferencesBool(
    karo_ToolsPrefs[RulerVisible],
    NA_FALSE);
  naInitPreferencesBool(
    karo_ToolsPrefs[CrosshairVisible],
    NA_FALSE);
}

KARO_DEF KaroTool karoGetPrefsToolsCurrentTool() {
  return (KaroTool)naGetPreferencesEnum(karo_ToolsPrefs[CurrentTool]);
}
KARO_DEF void karoSetPrefsToolsCurrentTool(KaroTool unit) {
  naSetPreferencesEnum(karo_ToolsPrefs[CurrentTool], unit);
}
KARO_DEF NABool karoGetPrefsToolsGridVisible() {
  return naGetPreferencesBool(karo_ToolsPrefs[GridVisible]);
}
KARO_DEF void karoSetPrefsToolsGridVisible(NABool visible) {
  naSetPreferencesBool(karo_ToolsPrefs[GridVisible], visible);
}
KARO_DEF NABool karoGetPrefsToolsRulerVisible() {
  return naGetPreferencesBool(karo_ToolsPrefs[RulerVisible]);
}
KARO_DEF void karoSetPrefsToolsRulerVisible(NABool visible) {
  naSetPreferencesBool(karo_ToolsPrefs[RulerVisible], visible);
}
KARO_DEF NABool karoGetPrefsToolsCrosshairVisible() {
  return naGetPreferencesBool(karo_ToolsPrefs[CrosshairVisible]);
}
KARO_DEF void karoSetPrefsToolsCrosshairVisible(NABool visible) {
  naSetPreferencesBool(karo_ToolsPrefs[CrosshairVisible], visible);
}



// Document preferences

enum{
  GridSubdivisionsVisible,
  GridSubDivisionsCount,
  GridSpacing,
  GridSpacingUnit,
  GridLinesWidth,
  GridLinesWidthUnit,
  PageBoundariesVisible,
  DocumentPreferencesCount,
};

KARO_DEF const char* karo_DocumentPrefs[DocumentPreferencesCount] = {
  [GridSubdivisionsVisible]  = "gridSubdivisionsVisible",
  [GridSubDivisionsCount]    = "gridSubdivisionsCount",
  [GridSpacing]              = "gridSpacing",
  [GridSpacingUnit]          = "gridSpacingUnit",
  [GridLinesWidth]           = "gridLinesWidth",
  [GridLinesWidthUnit]       = "gridLinesWidthUnit",
  [PageBoundariesVisible]    = "pageBoundariesVisible",
};

KARO_HDEF void karo_InitDocumentPreferences() {
  naInitPreferencesBool(
    karo_DocumentPrefs[GridSubdivisionsVisible],
    NA_TRUE);
  naInitPreferencesi64(
    karo_DocumentPrefs[GridSubDivisionsCount],
    KARO_GRID_SUBDIVISIONS_DEFAULT,
    KARO_GRID_SUBDIVISIONS_MIN,
    KARO_GRID_SUBDIVISIONS_MAX);
  naInitPreferencesDouble(
    karo_DocumentPrefs[GridSpacing],
    KARO_HAKA_SPACING_DEFAULT,
    KARO_HAKA_SPACING_MIN,
    KARO_HAKA_SPACING_MAX);
  naInitPreferencesEnum(
    karo_DocumentPrefs[GridSpacingUnit],
    KARO_LENGTH_UNIT_POINT,
    KARO_LENGTH_UNIT_COUNT);    
  naInitPreferencesDouble(
    karo_DocumentPrefs[GridLinesWidth],
    KARO_HAKA_GRIDLINE_WIDTH_DEFAULT,
    KARO_HAKA_GRIDLINE_WIDTH_MIN,
    KARO_HAKA_GRIDLINE_WIDTH_MAX);
  naInitPreferencesEnum(
    karo_DocumentPrefs[GridLinesWidthUnit],
    KARO_LENGTH_UNIT_POINT,
    KARO_LENGTH_UNIT_COUNT);
  naInitPreferencesBool(
    karo_DocumentPrefs[PageBoundariesVisible],
    NA_FALSE);
}

KARO_DEF NABool karoGetPrefsDocumentGridSubdivisionsVisible() {
  return naGetPreferencesBool(karo_DocumentPrefs[GridSubdivisionsVisible]);
}
KARO_DEF void karoSetPrefsDocumentGridSubdivisionsVisible(NABool visible) {
  naSetPreferencesBool(karo_DocumentPrefs[GridSubdivisionsVisible], visible);
}
KARO_DEF size_t karoGetPrefsDocumentGridSubdivisionsCount() {
  return (size_t)naGetPreferencesi64(karo_DocumentPrefs[GridSubDivisionsCount]);
}
KARO_DEF void karoSetPrefsDocumentGridSubdivisionsCount(size_t count) {
  naSetPreferencesi64(karo_DocumentPrefs[GridSubDivisionsCount], (int64)count);
}
KARO_DEF double karoGetPrefsDocumentGridSpacing() {
  return naGetPreferencesDouble(karo_DocumentPrefs[GridSpacing]);
}
KARO_DEF void karoSetPrefsDocumentGridSpacing(double spacing) {
  naSetPreferencesDouble(karo_DocumentPrefs[GridSpacing], spacing);
}
KARO_DEF KaroLengthUnit karoGetPrefsDocumentGridSpacingUnit() {
  return (KaroLengthUnit)naGetPreferencesEnum(karo_DocumentPrefs[GridSpacingUnit]);
}
KARO_DEF void karoSetPrefsDocumentGridSpacingUnit(KaroLengthUnit unit) {
  naSetPreferencesEnum(karo_DocumentPrefs[GridSpacingUnit], unit);
}
KARO_DEF double karoGetPrefsDocumentGridLinesWidth() {
  return naGetPreferencesDouble(karo_DocumentPrefs[GridLinesWidth]);
}
KARO_DEF void karoSetPrefsDocumentGridLinesWidth(double width) {
  naSetPreferencesDouble(karo_DocumentPrefs[GridLinesWidth], width);
}
KARO_DEF KaroLengthUnit karoGetPrefsDocumentGridLinesWidthUnit() {
  return (KaroLengthUnit)naGetPreferencesEnum(karo_DocumentPrefs[GridLinesWidthUnit]);
}
KARO_DEF void karoSetPrefsDocumentGridLinesWidthUnit(KaroLengthUnit unit) {
  naSetPreferencesEnum(karo_DocumentPrefs[GridLinesWidthUnit], unit);
}
KARO_DEF NABool karoGetPrefsDocumentPageBoundariesVisible() {
  return naGetPreferencesBool(karo_DocumentPrefs[PageBoundariesVisible]);
}
KARO_DEF void karoSetPrefsDocumentPageBoundariesVisible(NABool visible) {
  naSetPreferencesBool(karo_DocumentPrefs[PageBoundariesVisible], visible);
}



// Export preferences

enum{
  ExportFormat,
  ExportMargin,
  ExportPaddingX,
  ExportPaddingY,
  ExportUsePaddingSymmetry,
  ExportFont,
  ExportCompressHeight,
  ExportAddCommentSymbols,
  ExportCommentSymbolType,
  ExportBorderVisible,
  ExportGridVisible,
  ExportUseCMYK,
  ExportPagination,
  ExportPreferencesCount
};

KARO_DEF const char* karo_ExportPrefs[ExportPreferencesCount] = {
  [ExportFormat]             = "exportFormat",
  [ExportMargin]             = "exportMargin",
  [ExportPaddingX]           = "exportPaddingX",
  [ExportPaddingY]           = "exportPaddingY",
  [ExportUsePaddingSymmetry] = "exportUsePaddingSymmetry",
  [ExportFont]               = "exportFont",
  [ExportCompressHeight]     = "exportCompressHeight",
  [ExportAddCommentSymbols]  = "exportAddCommentSymbols",
  [ExportCommentSymbolType]  = "exportCommentType",
  [ExportBorderVisible]      = "exportBorderVisible",
  [ExportGridVisible]        = "exportGridVisible",
  [ExportUseCMYK]            = "exportUseCMYK",
  [ExportPagination]         = "exportPagination",
};

KARO_HDEF void karo_InitExportPreferences() {
  naInitPreferencesEnum(
    karo_ExportPrefs[ExportFormat],
    KARO_EXPORT_FORMAT_PDF,
    KARO_EXPORT_FORMAT_COUNT);
  naInitPreferencesDouble(
    karo_ExportPrefs[ExportMargin],
    KARO_EXPORT_MARGIN_DEFAULT,
    KARO_EXPORT_MARGIN_MIN,
    KARO_EXPORT_MARGIN_MAX);
  naInitPreferencesDouble(
    karo_ExportPrefs[ExportPaddingX],
    KARO_EXPORT_PADDING_X_DEFAULT,
    KARO_EXPORT_PADDING_X_MIN,
    KARO_EXPORT_PADDING_X_MAX);
  naInitPreferencesDouble(
    karo_ExportPrefs[ExportPaddingY],
    KARO_EXPORT_PADDING_Y_DEFAULT,
    KARO_EXPORT_PADDING_Y_MIN,
    KARO_EXPORT_PADDING_Y_MAX);
  naInitPreferencesBool(
    karo_ExportPrefs[ExportUsePaddingSymmetry],
    NA_TRUE);
  naInitPreferencesEnum(
    karo_ExportPrefs[ExportFont],
    KARO_MONOSPACE_FONT_COURIER,
    KARO_MONOSPACE_FONT_COUNT);
  naInitPreferencesBool(
    karo_ExportPrefs[ExportCompressHeight],
    NA_TRUE);
  naInitPreferencesBool(
    karo_ExportPrefs[ExportAddCommentSymbols],
    NA_FALSE);
  naInitPreferencesEnum(
    karo_ExportPrefs[ExportCommentSymbolType],
    KARO_COMMENT_TYPE_DOUBLE_SLASH,
    KARO_COMMENT_TYPE_COUNT);
  naInitPreferencesBool(
    karo_ExportPrefs[ExportBorderVisible],
    NA_TRUE);
  naInitPreferencesBool(
    karo_ExportPrefs[ExportGridVisible],
    NA_TRUE);
  naInitPreferencesBool(
    karo_ExportPrefs[ExportUseCMYK],
    NA_TRUE);
  naInitPreferencesEnum(
    karo_ExportPrefs[ExportPagination],
    KARO_PAGINATION_FIT_ON_ONE_PAGE,
    KARO_PAGINATION_COUNT);
}

KARO_DEF KaroExportFormat karoGetPrefsExportFormat() {
  return (KaroExportFormat)naGetPreferencesEnum(karo_ExportPrefs[ExportFormat]);
}
KARO_DEF void karoSetPrefsExportFormat(KaroExportFormat format) {
  naSetPreferencesEnum(karo_ExportPrefs[ExportFormat], format);
}
KARO_DEF double karoGetPrefsExportMargin() {
  return naGetPreferencesDouble(karo_ExportPrefs[ExportMargin]);
}
KARO_DEF void karoSetPrefsExportMargin(double margin) {
  naSetPreferencesDouble(karo_ExportPrefs[ExportMargin], margin);
}
KARO_DEF double karoGetPrefsExportPaddingX() {
  return naGetPreferencesDouble(karo_ExportPrefs[ExportPaddingX]);
}
KARO_DEF void karoSetPrefsExportPaddingX(double paddingX) {
  naSetPreferencesDouble(karo_ExportPrefs[ExportPaddingX], paddingX);
}
KARO_DEF double karoGetPrefsExportPaddingY() {
  return naGetPreferencesDouble(karo_ExportPrefs[ExportPaddingY]);
}
KARO_DEF void karoSetPrefsExportPaddingY(double paddingY) {
  naSetPreferencesDouble(karo_ExportPrefs[ExportPaddingY], paddingY);
}
KARO_DEF NABool karoGetPrefsExportPaddingSymmetry() {
  return naGetPreferencesBool(karo_ExportPrefs[ExportUsePaddingSymmetry]);
}
KARO_DEF void karoSetPrefsExportPaddingSymmetry(NABool symmetrical) {
  naSetPreferencesBool(karo_ExportPrefs[ExportUsePaddingSymmetry], symmetrical);
}
KARO_DEF KaroMonospaceFont karoGetPrefsExportFont() {
  return (KaroMonospaceFont)naGetPreferencesEnum(karo_ExportPrefs[ExportFont]);
}
KARO_DEF void karoSetPrefsExportFont(KaroMonospaceFont fon) {
  naSetPreferencesEnum(karo_ExportPrefs[ExportFont], fon);
}
KARO_DEF NABool karoGetPrefsExportCompressHeight() {
  return naGetPreferencesBool(karo_ExportPrefs[ExportCompressHeight]);
}
KARO_DEF void karoSetPrefsExportCompressHeight(NABool compress) {
  naSetPreferencesBool(karo_ExportPrefs[ExportCompressHeight], compress);
}
KARO_DEF NABool karoGetPrefsExportAddCommentSymbols() {
  return naGetPreferencesBool(karo_ExportPrefs[ExportAddCommentSymbols]);
}
KARO_DEF void karoSetPrefsExportAddCommentSymbols(NABool addSymbols) {
  naSetPreferencesBool(karo_ExportPrefs[ExportAddCommentSymbols], addSymbols);
}
KARO_DEF KaroCommentType karoGetPrefsExportCommentSymbolType() {
  return (KaroCommentType)naGetPreferencesEnum(karo_ExportPrefs[ExportCommentSymbolType]);
}
KARO_DEF void karoSetPrefsExportCommentSymbolType(KaroCommentType type) {
  naSetPreferencesEnum(karo_ExportPrefs[ExportCommentSymbolType], type);
}
KARO_DEF NABool karoGetPrefsExportBorderVisible() {
  return naGetPreferencesBool(karo_ExportPrefs[ExportBorderVisible]);
}
KARO_DEF void karoSetPrefsExportBorderVisible(NABool visible) {
  naSetPreferencesBool(karo_ExportPrefs[ExportBorderVisible], visible);
}
KARO_DEF NABool karoGetPrefsExportGridVisible() {
  return naGetPreferencesBool(karo_ExportPrefs[ExportGridVisible]);
}
KARO_DEF void karoSetPrefsExportGridVisible(NABool visible) {
  naSetPreferencesBool(karo_ExportPrefs[ExportGridVisible], visible);
}
KARO_DEF NABool karoGetPrefsExportUseCMYK() {
  return naGetPreferencesBool(karo_ExportPrefs[ExportUseCMYK]);
}
KARO_DEF void karoSetPrefsExportUseCMYK(NABool useCMYK) {
  naSetPreferencesBool(karo_ExportPrefs[ExportUseCMYK], useCMYK);
}
KARO_DEF KaroPagination karoGetPrefsExportPagination() {
  return (KaroPagination)naGetPreferencesEnum(karo_ExportPrefs[ExportPagination]);
}
KARO_DEF void karoSetPrefsExportPagination(KaroPagination pagination) {
  naSetPreferencesEnum(karo_ExportPrefs[ExportPagination], pagination);
}



KARO_DEF void karoInitPreferences() {
  karo_InitApplicationPreferences();
  karo_InitToolsPreferences();
  karo_InitDocumentPreferences();  
  karo_InitExportPreferences();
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
