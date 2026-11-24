
#include "KaroCommon.h"

#include "NAMath/NAMathOperators.h"


const char* karo_font_titles[KARO_MONOSPACE_FONT_COUNT] = {
  [KARO_MONOSPACE_FONT_ANDALE_MONO] = "Andale Mono",
  [KARO_MONOSPACE_FONT_COURIER]     = "Courier",
  [KARO_MONOSPACE_FONT_COURIER_NEW] = "Courier New",
  [KARO_MONOSPACE_FONT_MENLO]       = "Menlo",
  [KARO_MONOSPACE_FONT_MONACO]      = "Monaco"
};

const char* karo_ps_font_titles[KARO_MONOSPACE_FONT_COUNT] = {
  [KARO_MONOSPACE_FONT_ANDALE_MONO] = "AndaleMono",
  [KARO_MONOSPACE_FONT_COURIER]     = "Courier",
  [KARO_MONOSPACE_FONT_COURIER_NEW] = "CourierNewPSMT",
  [KARO_MONOSPACE_FONT_MENLO]       = "Menlo-Regular",
  [KARO_MONOSPACE_FONT_MONACO]      = "Monaco"
};



size_t karo_globaltick = 0;

KARO_DEF size_t karoGetGlobalTick() {
  return karo_globaltick;
}

KARO_DEF size_t karoTick() {
  karo_globaltick++;
  return karo_globaltick;
}



NABool karoGetToolHasArrowHead(KaroTool tool) {
  return tool == KARO_TOOL_ARROW;
}



NABool karoGetToolHasLineThickness(KaroTool tool) {
  switch(tool) {
//  case KARO_TOOL_CURVE:
  case KARO_TOOL_DIAMOND:
  case KARO_TOOL_HEXAGON:
  case KARO_TOOL_LINE:
  case KARO_TOOL_PAINT:
  case KARO_TOOL_RECTANGLE:
    return NA_TRUE;
  default:
    return NA_FALSE;
  }
}



KARO_DEF NAPos karoConvertHakaToPointPos(NASize hakaSize, NAPos pos) {
  return naMakePos(pos.x * hakaSize.width, pos.y * hakaSize.height);
}
KARO_DEF NAPos karoConvertPointToHakaPos(NASize hakaSize, NAPos pos) {
  return naMakePos(pos.x / hakaSize.width, pos.y / hakaSize.height);
}
KARO_DEF NARect karoConvertHakaToPointRect(NASize hakaSize, NARect rect) {
  return naMakeRectE(karoConvertHakaToPointPos(hakaSize, rect.pos), naMakeSizeE(rect.size.width * hakaSize.width, rect.size.height * hakaSize.height));
}
KARO_DEF NARect karoConvertPointToHakaRect(NASize hakaSize, NARect rect) {
  return naMakeRectE(karoConvertPointToHakaPos(hakaSize, rect.pos), naMakeSizeE(rect.size.width / hakaSize.width, rect.size.height / hakaSize.height));
}



KARO_DEF NASize karoGetRasterAspectHakaSize(KaroRasterAspect aspect, double gridSpacing) {
  NASize hakaSize;
  switch(aspect) {
  case KARO_RASTER_ASPECT_PORTRAIT:
    hakaSize.height = naTan(NA_PI / 3.) * gridSpacing;
    hakaSize.width  = gridSpacing;
    break;
  case KARO_RASTER_ASPECT_SQUARE:
    hakaSize.height = gridSpacing;
    hakaSize.width  = gridSpacing;
    break;
  case KARO_RASTER_ASPECT_LANDSCAPE:
    hakaSize.height = naTan(NA_PI / 6.) * gridSpacing;
    hakaSize.width  = gridSpacing;
    break;
  default:
    #ifndef NDEBUG
      karoError("Invalid raster aspect ratio");
    #endif
    hakaSize.height = gridSpacing;
    hakaSize.width  = gridSpacing;
    break;
  }
  return hakaSize;
}



KARO_DEF int64 karoGetRasterAspectLineHeight(KaroRasterAspect aspect) {
  int64 lineHeight;
  switch(aspect) {
  case KARO_RASTER_ASPECT_PORTRAIT:
    lineHeight = 1;
    break;
  case KARO_RASTER_ASPECT_SQUARE:
    lineHeight = 2;
    break;
  case KARO_RASTER_ASPECT_LANDSCAPE:
    lineHeight = 3;
    break;
  default:
    #ifndef NDEBUG
      karoError("Invalid raster aspect ratio");
    #endif
    lineHeight = 1;
    break;
  }
  return lineHeight;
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
