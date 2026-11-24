
#ifndef KARO_PREFERENCES_INCLUDED
#define KARO_PREFERENCES_INCLUDED

#include "NAUtility/NATranslator.h"

#include "KaroCommon.h"
#include "KaroMath.h"

KARO_PROTOTYPE(NAString);



KARO_API void karoInitPreferences(void);

// Application preferences:

KARO_API NAString* karoNewPrefsLastOpenedVersion(void);
KARO_API void karoSetPrefsLastOpenedVersion(NAString* versionString);

KARO_API NALanguageCode3 karoGetPrefsPreferredLanguage();
KARO_API void karoSetPrefsPreferredLanguage(NALanguageCode3 languageCode);

KARO_API NABool karoGetPrefsFlipScrollNavigation(void);
KARO_API NABool karoTogglePrefsFlipScrollNavigation(void);

KARO_API NABool karoGetPrefsFlipScrollZoom(void);
KARO_API NABool karoTogglePrefsFlipScrollZoom(void);

KARO_API double karoGetPrefsScrollSpeed();
KARO_API void karoSetPrefsScrollSpeed(double speed);

KARO_API size_t karoGetPrefsTabToSpacesCount(void);
KARO_API void karoSetPrefsTabToSpacesCount(size_t count);

KARO_API KaroToolsAppearance karoGetPrefsToolsAppearance(void);
KARO_API void karoSetPrefsToolsAppearance(KaroToolsAppearance appearance);

KARO_API KaroToolsSize karoGetPrefsToolsSize(void);
KARO_API void karoSetPrefsToolsSize(KaroToolsSize toolsSize);

KARO_API NABool karoGetPrefsAutoCloseTools(void);
KARO_API NABool karoTogglePrefsAutoCloseTools(void);

KARO_API NABool karoGetPrefsToolTipsVisible(void);
KARO_API NABool karoTogglePrefsToolTipsVisible(void);

KARO_API NABool karoGetPrefsColorValuesVisible(void);
KARO_API NABool karoTogglePrefsColorValuesVisible(void);

KARO_API NABool karoGetPrefsColorValuesInCMYK(void);
KARO_API void karoSetPrefsColorValuesInCMYK(NABool inCMYK);

KARO_API KaroGraphicsEngine karoGetPrefsGraphicsEngine(void);
KARO_API void karoSetPrefsGraphicsEngine(KaroGraphicsEngine engine);

KARO_API double karoGetPrefsRulerSize(void);
KARO_API void karoSetPrefsRulerSize(double size);

KARO_API double karoGetPrefsGridOpacity(void);
KARO_API void karoSetPrefsGridOpacity(double opacity);



// Tool preferences:

KARO_API KaroTool karoGetPrefsToolsCurrentTool(void);
KARO_API void karoSetPrefsToolsCurrentTool(KaroTool unit);

KARO_API NABool karoGetPrefsToolsGridVisible(void);
KARO_API void karoSetPrefsToolsGridVisible(NABool visible);

KARO_API NABool karoGetPrefsToolsRulerVisible(void);
KARO_API void karoSetPrefsToolsRulerVisible(NABool visible);

KARO_API NABool karoGetPrefsToolsCrosshairVisible(void);
KARO_API void karoSetPrefsToolsCrosshairVisible(NABool visible);



// Document preferences:

KARO_API NABool karoGetPrefsDocumentGridSubdivisionsVisible(void);
KARO_API void karoSetPrefsDocumentGridSubdivisionsVisible(NABool visible);

KARO_API size_t karoGetPrefsDocumentGridSubdivisionsCount(void);
KARO_API void karoSetPrefsDocumentGridSubdivisionsCount(size_t count);

KARO_API double karoGetPrefsDocumentGridSpacing(void);
KARO_API void karoSetPrefsDocumentGridSpacing(double spacing);

KARO_API KaroLengthUnit karoGetPrefsDocumentGridSpacingUnit(void);
KARO_API void karoSetPrefsDocumentGridSpacingUnit(KaroLengthUnit unit);

KARO_API double karoGetPrefsDocumentGridLinesWidth(void);
KARO_API void karoSetPrefsDocumentGridLinesWidth(double width);

KARO_API KaroLengthUnit karoGetPrefsDocumentGridLinesWidthUnit(void);
KARO_API void karoSetPrefsDocumentGridLinesWidthUnit(KaroLengthUnit unit);

KARO_DEF NABool karoGetPrefsDocumentPageBoundariesVisible(void);
KARO_DEF void karoSetPrefsDocumentPageBoundariesVisible(NABool visible);



// Export preferences:

KARO_API KaroExportFormat karoGetPrefsExportFormat(void);
KARO_API void karoSetPrefsExportFormat(KaroExportFormat format);

KARO_API double karoGetPrefsExportMargin(void);
KARO_API void karoSetPrefsExportMargin(double margin);

KARO_API double karoGetPrefsExportPaddingX(void);
KARO_API void karoSetPrefsExportPaddingX(double paddingX);

KARO_API double karoGetPrefsExportPaddingY(void);
KARO_API void karoSetPrefsExportPaddingY(double paddingY);

KARO_API NABool karoGetPrefsExportPaddingSymmetry(void);
KARO_API void karoSetPrefsExportPaddingSymmetry(NABool symmetrical);

KARO_API KaroMonospaceFont karoGetPrefsExportFont(void);
KARO_API void karoSetPrefsExportFont(KaroMonospaceFont font);

KARO_API NABool karoGetPrefsExportCompressHeight(void);
KARO_API void karoSetPrefsExportCompressHeight(NABool compress);

KARO_API NABool karoGetPrefsExportAddCommentSymbols(void);
KARO_API void karoSetPrefsExportAddCommentSymbols(NABool addSymbols);

KARO_API KaroCommentType karoGetPrefsExportCommentSymbolType(void);
KARO_API void karoSetPrefsExportCommentSymbolType(KaroCommentType type);

KARO_API NABool karoGetPrefsExportBorderVisible(void);
KARO_API void karoSetPrefsExportBorderVisible(NABool visible);

KARO_API NABool karoGetPrefsExportGridVisible(void);
KARO_API void karoSetPrefsExportGridVisible(NABool visible);

KARO_API NABool karoGetPrefsExportUseCMYK(void);
KARO_API void karoSetPrefsExportUseCMYK(NABool useCMYK);

KARO_API KaroPagination karoGetPrefsExportPagination(void);
KARO_API void karoSetPrefsExportPagination(KaroPagination pagination);


#endif // KARO_PREFERENCES_INCLUDED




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
