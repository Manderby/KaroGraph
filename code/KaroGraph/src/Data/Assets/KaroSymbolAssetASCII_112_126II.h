
// This file is included in the KaroAsset c files directly.

KARO_HDEF KaroSymbolData* karoNewSymbolDataWithAssetASCII_112_126(KaroFontAssetId id) {
  KaroSymbolData* symbolData = karoNewSymbolData();

  switch(id) {
  case KARO_FONT_ASSET_112:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, 2.5), naMakePos(-3.5, -6.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,   0), 2.5,   0, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,  -1), 2.5, 180, 360, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5,  -1), naMakePos( 1.5,    0), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'p');
    break;
  case KARO_FONT_ASSET_113:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,   0), 2.5,   0, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,  -1), 2.5, 180, 360, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  -1), naMakePos(-3.5,    0), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, 2.5), naMakePos( 1.5, -6.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'q');
    break;
  case KARO_FONT_ASSET_114:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  2.5), naMakePos(-3.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  .5, -1.5), 4, 90, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(  .5,  2.5), naMakePos( 1.5,  2.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'r');
    break;
  case KARO_FONT_ASSET_115:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-2,  2.5), naMakePos(1,  2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-2,    1), 1.5,  90, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-2,  -.5), naMakePos(0,  -.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 0,   -2), 1.5, -90,  90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3, -3.5), naMakePos(0, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 's');
    break;
  case KARO_FONT_ASSET_116:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(  -4,  2.5), naMakePos(   1,  2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.5, -1.5), naMakePos(-1.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  .5, -1.5), 2, 180, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(  .5, -3.5), naMakePos(   1, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 't');
    break;
  case KARO_FONT_ASSET_117:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,   -1), 2.5, 180, 360, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,   -1), naMakePos(-3.5, 2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, -3.5), naMakePos( 1.5, 2.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'u');
    break;
  case KARO_FONT_ASSET_118:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1, -3.5), naMakePos(-3.5, 2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1, -3.5), naMakePos( 1.5, 2.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'v');
    break;
  case KARO_FONT_ASSET_119:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-2.5, -3.5), naMakePos(-3.5, 2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, -3.5), naMakePos( 2.5, 2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, -3.5), naMakePos( -.5,  -0), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-2.5, -3.5), naMakePos( -.5,  -0), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'w');
    break;
  case KARO_FONT_ASSET_120:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos( 1.5, 2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, -3.5), naMakePos(-3.5, 2.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'x');
    break;
  case KARO_FONT_ASSET_121:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(   -1, -3.5), naMakePos(-3.5, 2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-2.25, -6.5), naMakePos( 1.5, 2.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'y');
    break;
  case KARO_FONT_ASSET_122:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5,  2.5), naMakePos(-3.5,  2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos( 1.5,  2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, -3.5), naMakePos(-3.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'z');
    break;
  case KARO_FONT_ASSET_123:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  .5,  3.5), 2,  90, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.5,  2.5), naMakePos(-1.5,  3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-3.5,  2.5), 2, -90,   0, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-3.5, -1.5), 2,   0,  90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.5, -2.5), naMakePos(-1.5, -1.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  .5, -2.5), 2, 180, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, '{');
    break;
  case KARO_FONT_ASSET_124:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.5, -4.5), naMakePos(-1.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '|');
    break;
  case KARO_FONT_ASSET_125:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-2.5,  3.5), 2,   0,  90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( -.5,  2.5), naMakePos(-.5,  3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 1.5,  2.5), 2, 180, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 1.5, -1.5), 2,  90, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( -.5, -2.5), naMakePos(-.5, -1.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-2.5, -2.5), 2, -90,   0, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, '}');
    break;
  case KARO_FONT_ASSET_126:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-3, .6666666), 1.732050807568877,  30, 150, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 0, 2.333333), 1.732050807568877, 210, 330, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, '~');
    break;
  default:
    #ifndef NDEBUG
      karoError("enumeration not handeled here.");
    #endif
    break;
  }
  
  return symbolData;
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
