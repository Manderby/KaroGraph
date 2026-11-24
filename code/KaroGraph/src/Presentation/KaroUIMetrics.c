
#include "KaroUIMetrics.h"
#include "../Application/KaroPreferences.h"
#include "NAApp/NAApp.h"


#define KARO_UI_METRICS_DEFAULT_BUTTON_MARGIN 3
#define KARO_UI_METRICS_DEFAULT_LARGE_MARGIN 6

#define KARO_UI_COLUMN_UNIT 12
#define KARO_UI_LABEL_H_MARGIN 6

KARO_DEF KaroUIMetrics karoGetUIMetrics(KaroToolsSize toolsSize) {
  KaroUIMetrics uiMetrics;
  
  switch(toolsSize) {
  case KARO_TOOLS_SIZE_SMALL:
    uiMetrics.graphicScale = 2. / 3.;
    uiMetrics.textOffsetLowerButton = -8.;
    uiMetrics.textOffsetCenterButton = 0.;
    uiMetrics.textOffsetUpperButton = 5.;
    break;
  case KARO_TOOLS_SIZE_MEDIUM:
    uiMetrics.graphicScale = 1.;
    uiMetrics.textOffsetLowerButton = -5.;
    uiMetrics.textOffsetCenterButton = 5.;
    uiMetrics.textOffsetUpperButton = 14.;
    break;
  case KARO_TOOLS_SIZE_LARGE:
    uiMetrics.graphicScale = 4. / 3.;
    uiMetrics.textOffsetLowerButton = 0.;
    uiMetrics.textOffsetCenterButton = 10.;
    uiMetrics.textOffsetUpperButton = 19.;
    break;
  default:
    #if NA_DEBUG
      karoError("Invalid option for tools size.");
    #endif
    break;
  }
  
  uiMetrics.buttonWidth = (size_t)naRound(KARO_TOOLS_BUTTON_BASE * uiMetrics.graphicScale);
  uiMetrics.buttonMargin = (size_t)naRound(KARO_UI_METRICS_DEFAULT_BUTTON_MARGIN * uiMetrics.graphicScale);
  uiMetrics.largeMargin = (size_t)naRound(KARO_UI_METRICS_DEFAULT_LARGE_MARGIN * uiMetrics.graphicScale);
  
  uiMetrics.buttonVisualWidth = uiMetrics.buttonWidth - 1;
  uiMetrics.buttonSize = naMakeSize((double)uiMetrics.buttonWidth, (double)uiMetrics.buttonWidth);
  
  uiMetrics.barHeight = uiMetrics.buttonVisualWidth + 2 * uiMetrics.largeMargin;
  uiMetrics.detailHeight = 10 * uiMetrics.buttonVisualWidth + 9 * uiMetrics.buttonMargin + 2 * uiMetrics.largeMargin;
  uiMetrics.headerHeightOrigin = uiMetrics.barHeight + uiMetrics.detailHeight;

  // The middleWidth must be an even number. Otherwise that causes problems
  // on macOS when drawing space backgrounds. Don't worry if you just add 1.
  // In the middle, it is not too obvious if it is slightly off-centered.
  uiMetrics.leftWidth   = 5 * uiMetrics.buttonVisualWidth + 4 * uiMetrics.buttonMargin + 2 * uiMetrics.largeMargin;
  uiMetrics.middleWidth = 5 * uiMetrics.buttonVisualWidth + 4 * uiMetrics.buttonMargin + 2 * uiMetrics.largeMargin + 1;
  uiMetrics.rightWidth  = 5 * uiMetrics.buttonVisualWidth + 4 * uiMetrics.buttonMargin + 2 * uiMetrics.largeMargin;

  uiMetrics.expandedHeight = uiMetrics.barHeight + uiMetrics.detailHeight + uiMetrics.barHeight;
  uiMetrics.toolsWidth = uiMetrics.leftWidth + uiMetrics.middleWidth + uiMetrics.rightWidth;

  uiMetrics.distanceFromScreenBottom = 50;

  uiMetrics.windowHMargin = 24;
  uiMetrics.labelHMargin = KARO_UI_LABEL_H_MARGIN;
  uiMetrics.spaceVMargin = 12;
  
  uiMetrics.lineHeightExtended = 27;
  uiMetrics.lineHeight = 24;
  uiMetrics.lineHeightCondensed = 21;
  uiMetrics.titleLabelMargin = 3;

  return uiMetrics;
}



KARO_DEF double karoGetUIMetricColumnWidth(size_t count) {
  #if NA_DEBUG
    if(count == 0)
      karoError("Count must be greater than zero");
  #endif
  return (double)(KARO_UI_COLUMN_UNIT * count + KARO_UI_LABEL_H_MARGIN * (count - 1));
}

KARO_DEF double karoGetUIMetricDefaultButtonWidth() {
  return karoGetUIMetricColumnWidth(5);
}

KARO_DEF double karoGetUIMetricIndentation() {
  return 24.;
}
KARO_DEF double karoGetUIMetricInterMargin() {
  return 30.;
}
KARO_DEF double karoGetUIMetricInterElemMargin() {
  return (double)KARO_UI_LABEL_H_MARGIN;
}



KARO_DEF double karoGetUIMetricLineHeightCondensed() {
  return (double)NA_LAYOUT_LINE_HEIGHT - 3.;
}
KARO_DEF double karoGetUIMetricLineHeight() {
  return (double)NA_LAYOUT_LINE_HEIGHT;
}
KARO_DEF double karoGetUIMetricLineHeightExtended() {
  return (double)NA_LAYOUT_LINE_HEIGHT + 3.;
}



KARO_DEF NASizes karoGetUIMetricButtonSize(KaroToolsSize toolsSize) {
  switch(toolsSize) {
  case KARO_TOOLS_SIZE_SMALL:
    return naMakeSizes(KARO_TOOLS_BUTTON_BASE * 2 / 3, KARO_TOOLS_BUTTON_BASE * 2 / 3);
  case KARO_TOOLS_SIZE_MEDIUM:
    break;
  case KARO_TOOLS_SIZE_LARGE:
    return naMakeSizes(KARO_TOOLS_BUTTON_BASE * 4 / 3, KARO_TOOLS_BUTTON_BASE * 4 / 3);
  default:
    #if NA_DEBUG
      karoError("Invalid option for tools size.");
    #endif
    break;
  }
  return naMakeSizes(KARO_TOOLS_BUTTON_BASE, KARO_TOOLS_BUTTON_BASE);
}



KARO_DEF double karoGetBaseButtonMargin() {
  return KARO_UI_METRICS_DEFAULT_BUTTON_MARGIN;
}



KARO_DEF NABorder2D karoGetUIMetricZeroPadding() {
  return naMakeBorder2D(0., 0., 0., 0.);
}
KARO_DEF NABorder2D karoGetUIMetricTitlePadding() {
  return naMakeBorder2D(24., 24., 6, 6);
}
KARO_DEF NABorder2D karoGetUIMetricSectionPadding() {
  return naMakeBorder2D(24, 24, 12, 12);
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
