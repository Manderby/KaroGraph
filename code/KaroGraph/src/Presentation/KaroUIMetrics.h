
#ifndef KARO_UI_METRICS_INCLUDED
#define KARO_UI_METRICS_INCLUDED



#include "../Application/KaroCommon.h"

typedef struct KaroUIMetrics KaroUIMetrics;
struct KaroUIMetrics {
  double graphicScale;

  size_t buttonWidth;
  size_t buttonMargin;
  size_t largeMargin;

  size_t buttonVisualWidth;
  NASize buttonSize;
  
  double textOffsetLowerButton;
  double textOffsetCenterButton;
  double textOffsetUpperButton;
  
  size_t barHeight;
  size_t detailHeight;
  size_t headerHeightOrigin;
  
  size_t leftWidth;
  size_t middleWidth;
  size_t rightWidth;
  
  size_t expandedHeight;
  size_t toolsWidth;

  size_t distanceFromScreenBottom;

  size_t windowHMargin;
  size_t labelHMargin;
  size_t spaceVMargin;
  
  size_t lineHeightExtended;
  size_t lineHeight;
  size_t lineHeightCondensed;
  size_t titleLabelMargin;
};

KARO_API KaroUIMetrics karoGetUIMetrics(KaroToolsSize toolsSize);

KARO_API double karoGetUIMetricColumnWidth(size_t count);
KARO_API double karoGetUIMetricDefaultButtonWidth();
KARO_API double karoGetUIMetricIndentation();
KARO_API double karoGetUIMetricInterMargin();
KARO_API double karoGetUIMetricInterElemMargin();
KARO_API NASizes karoGetUIMetricButtonSize(KaroToolsSize toolsSize);

KARO_API double karoGetUIMetricLineHeightCondensed();
KARO_API double karoGetUIMetricLineHeight();
KARO_API double karoGetUIMetricLineHeightExtended();

KARO_API double karoGetBaseButtonMargin();

KARO_API NABorder2D karoGetUIMetricZeroPadding();
KARO_API NABorder2D karoGetUIMetricTitlePadding();
KARO_API NABorder2D karoGetUIMetricSectionPadding();



#endif // KARO_UI_METRICS_INCLUDED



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
