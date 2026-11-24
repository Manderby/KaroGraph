
#ifndef KARO_COMMON_INCLUDED
#define KARO_COMMON_INCLUDED

#include "NABase/NABase.h"
#include "NAMath/NACoord.h"

#include <stdlib.h>



#define karoError(text) naError(text)
#define karoCrash(text) naCrash(text)

#define KARO_API NA_API
#define KARO_DEF NA_DEF

#define KARO_HAPI NA_HAPI
#define KARO_HDEF NA_HDEF

#define KARO_HIAPI NA_HIAPI
#define KARO_HIDEF NA_HIDEF

// Just for marking functions which call a UI method not written in C.
#define KARO_UIAPI KARO_API
#define KARO_UIDEF KARO_DEF

#define KARO_PROTOTYPE(type) typedef struct type type

// The chunkSize used internally for all quad-trees.
#define KARO_CHUNKEXPONENT 4
#define KARO_CHUNKSIZE (1 << KARO_CHUNKEXPONENT)



// The Unit Haka is short for Half-Karo.
// One Karo is the distance between two rectangular raster gridlines.
// The user experiences the whole application in Karo coordinates but
// internally, everything is stored and computed with the Haka unit.
// This is because symbols snap not only to the raster, but also to the
// space in between the gridlines. To simplify implementation, this
// behaviour is reflected in the integer-raster every document consists
// of. That integer raster therefore is based on Hakas.
// The numbers here are given in PostScript points.
#define KARO_HAKA_SPACING_BASE 9.   // Changing this is serious!!!

// The default spacing used for new documents upon first start of the app.
#define KARO_HAKA_SPACING_DEFAULT 9.  // Currently the same as BASE
#define KARO_HAKA_SPACING_MIN 1.
#define KARO_HAKA_SPACING_MAX 15.2

// The gridline width is given in PostScript points
#define KARO_HAKA_GRIDLINE_WIDTH_DEFAULT 1.
#define KARO_HAKA_GRIDLINE_WIDTH_MIN .1
#define KARO_HAKA_GRIDLINE_WIDTH_MAX 3.

#define KARO_GRID_SUBDIVISIONS_DEFAULT 10
#define KARO_GRID_SUBDIVISIONS_MIN 2
#define KARO_GRID_SUBDIVISIONS_MAX 16

#define KARO_TAB_SPACES_DEFAULT 4
#define KARO_TAB_SPACES_MIN 0
#define KARO_TAB_SPACES_MAX 32

#define KARO_EXPORT_MARGIN_DEFAULT .5
#define KARO_EXPORT_MARGIN_MIN 0.
#define KARO_EXPORT_MARGIN_MAX 5.

#define KARO_EXPORT_PADDING_X_DEFAULT 2.5
#define KARO_EXPORT_PADDING_X_MIN 0.
#define KARO_EXPORT_PADDING_X_MAX 5.

#define KARO_EXPORT_PADDING_Y_DEFAULT 1.5
#define KARO_EXPORT_PADDING_Y_MIN 0.
#define KARO_EXPORT_PADDING_Y_MAX 5.

#define KARO_RULER_SIZE_DEFAULT 1.5
#define KARO_RULER_SIZE_MIN 1.
#define KARO_RULER_SIZE_MAX 2.

#define KARO_RULER_OPACITY_DEFAULT .3
#define KARO_RULER_OPACITY_MIN .1
#define KARO_RULER_OPACITY_MAX .8

#define KARO_SCROLL_SPEED_DEFAULT 1.
#define KARO_SCROLL_SPEED_MIN .25
#define KARO_SCROLL_SPEED_MAX 5.

#define KARO_RULER_BORDER_DISTANCE_HEAD 9
#define KARO_RULER_BORDER_DISTANCE_BASE 7

#define KARO_MAIN_UI_RESOLUTION_FACTOR 2.
#define KARO_TOOLS_BUTTON_BASE 36



typedef enum{
  KARO_TOOL_ARROW,
//  KARO_TOOL_CURVE,
  KARO_TOOL_DIAMOND,
  KARO_TOOL_DRAW,
  KARO_TOOL_ERASER,
  KARO_TOOL_HAND,
  KARO_TOOL_HEXAGON,
  KARO_TOOL_LINE,
  KARO_TOOL_PAINT,
  KARO_TOOL_RECTANGLE,
  KARO_TOOL_SELECTION,
  KARO_TOOL_TEXT,
  KARO_TOOL_COUNT
} KaroTool;

typedef enum{
  KARO_MONOSPACE_FONT_ANDALE_MONO = 0,
  KARO_MONOSPACE_FONT_COURIER,
  KARO_MONOSPACE_FONT_COURIER_NEW,
  KARO_MONOSPACE_FONT_MENLO,
  KARO_MONOSPACE_FONT_MONACO,
  KARO_MONOSPACE_FONT_COUNT
} KaroMonospaceFont;

typedef enum{
  KARO_INTERACTION_STATUS_UNDEFINED = 0,
  KARO_INTERACTION_STATUS_PROGRESS, // meaning: Currently in progress.
  KARO_INTERACTION_STATUS_ABOUT,
  KARO_INTERACTION_STATUS_CONDENSED,
  KARO_INTERACTION_STATUS_EXPANDED,
  KARO_INTERACTION_STATUS_PREFERENCES,
  KARO_INTERACTION_STATUS_CANVAS,
  KARO_INTERACTION_STATUS_SYMBOL_EDIT,
  KARO_INTERACTION_STATUS_EXPORT,
  KARO_INTERACTION_STATUS_APPLICATION_READY,
  KARO_INTERACTION_STATUS_WORK_READY,
} KaroInteractionStatus;

typedef enum{
  KARO_LINE_THICKNESS_DOTTED,
  KARO_LINE_THICKNESS_DASHED,
  KARO_LINE_THICKNESS_1,
  KARO_LINE_THICKNESS_3,
  KARO_LINE_THICKNESS_5,
  KARO_LINE_THICKNESS_COUNT
} KaroLineThickness;

typedef enum{
  KARO_COMMENT_TYPE_NONE = 0,
  KARO_COMMENT_TYPE_DOUBLE_SLASH,
  KARO_COMMENT_TYPE_TRIPLE_SLASH,
  KARO_COMMENT_TYPE_SLASH_STAR,
  KARO_COMMENT_TYPE_SLASH_DOUBLE_STAR,
  KARO_COMMENT_TYPE_SLASH_STAR_EXCLAMATION,
  KARO_COMMENT_TYPE_HASH,
  KARO_COMMENT_TYPE_PERCENT,
  KARO_COMMENT_TYPE_EXCLAMATION,
  KARO_COMMENT_TYPE_REM,
  KARO_COMMENT_TYPE_APOSTROPH,
  KARO_COMMENT_TYPE_COUNT
} KaroCommentType;

typedef enum{
  KARO_TOOLS_APPEARANCE_LIGHT,
  KARO_TOOLS_APPEARANCE_DARK,
  KARO_TOOLS_APPEARANCE_SYSTEM,
  KARO_TOOLS_APPEARANCE_COUNT
} KaroToolsAppearance;

typedef enum{
  KARO_TOOLS_SIZE_SMALL,
  KARO_TOOLS_SIZE_MEDIUM,
  KARO_TOOLS_SIZE_LARGE,
  KARO_TOOLS_SIZE_COUNT
} KaroToolsSize;

typedef enum{
  KARO_GRAPHICS_ENGINE_OPENGL,
  KARO_GRAPHICS_ENGINE_METAL,
  KARO_GRAPHICS_ENGINE_COUNT
} KaroGraphicsEngine;

typedef enum{
  KARO_PAGINATION_FIT_ON_ONE_PAGE,
  KARO_PAGINATION_ON_MULTIPLE_PAGES,
  KARO_PAGINATION_COUNT
} KaroPagination;

typedef NAByte KaroSymbolId;

typedef enum{
  KARO_ARROW_HEAD_NONE,
  KARO_ARROW_HEAD_FILLED_STUMP,
  KARO_ARROW_HEAD_FILLED_POINTY,
  KARO_ARROW_HEAD_FILLED_SPEAR,
  KARO_ARROW_HEAD_LINE_POINTY,
  KARO_ARROW_HEAD_LINE_STUMP,
} KaroArrowHead;

#define KARO_ARROW_1_DIRECTION_IN 0x01u // OUT if not set.
#define KARO_ARROW_2_DIRECTION_IN 0x02u // OUT if not set.

typedef enum{
  KARO_EXPORT_FORMAT_TXT = 0,
  KARO_EXPORT_FORMAT_EPS,
  KARO_EXPORT_FORMAT_SVG,
  KARO_EXPORT_FORMAT_PDF,
  KARO_EXPORT_FORMAT_PRINT,
  KARO_EXPORT_FORMAT_COUNT
} KaroExportFormat; // todo: add raster images

typedef enum{
  KARO_RASTER_ASPECT_PORTRAIT = 0,
  KARO_RASTER_ASPECT_SQUARE,
  KARO_RASTER_ASPECT_LANDSCAPE,
  KARO_RASTER_ASPECT_COUNT
} KaroRasterAspect;

typedef enum{
  KARO_GRID_TYPE_RECTANGLES,
  KARO_GRID_TYPE_DIAMONDS,
  KARO_GRID_TYPE_TRIANGLES,
  KARO_GRID_TYPE_COMBS,
  KARO_GRID_TYPE_DOTS,
  KARO_GRID_TYPE_CHECKERS,
  KARO_GRID_TYPE_COUNT
} KaroGridType;

typedef enum {
  KARO_CURSOR_DEFAULT,
  KARO_CURSOR_HAND,
  KARO_CURSOR_CROSSHAIR,
  KARO_CURSOR_RECTANGLE,
  KARO_CURSOR_TEXT,
//  KARO_CURSOR_DRAG,
  KARO_CURSOR_COUNT
} KaroCursorId;

extern const char* karo_font_titles[KARO_MONOSPACE_FONT_COUNT];
extern const char* karo_ps_font_titles[KARO_MONOSPACE_FONT_COUNT];

// Returns the global Tick number.
KARO_API size_t karoGetGlobalTick(void);
// Advances the global tick number.
KARO_API size_t karoTick(void);

NABool karoGetToolHasArrowHead(KaroTool tool);
NABool karoGetToolHasLineThickness(KaroTool tool);

// Converts a given position in raster coordinates to a real position
KARO_API NAPos  karoConvertHakaToPointPos(NASize hakaSize, NAPos pos);
KARO_API NAPos  karoConvertPointToHakaPos(NASize hakaSize, NAPos pos);
KARO_API NARect karoConvertHakaToPointRect(NASize hakaSize, NARect rect);
KARO_API NARect karoConvertPointToHakaRect(NASize hakaSize, NARect rect);

// Gets information about the given raster aspect
KARO_API NASize karoGetRasterAspectHakaSize(KaroRasterAspect aspect, double gridSpacing);
KARO_API int64  karoGetRasterAspectLineHeight(KaroRasterAspect aspect);

#define KARO_DOCUMENT_SYMBOL_COUNT 50

#define KARO_DEFAULT_ASCII 'X'

#endif // KARO_COMMON_INCLUDED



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
