
// This file is included in the KaroAsset.c files directly.

KARO_HDEF KaroSymbolData* karoNewSymbolDataWithAssetASCII_32_47(KaroFontAssetId id) {
  KaroSymbolData* symbolData = karoNewSymbolData();

  switch(id) {
  case KARO_FONT_ASSET_32:
    karoSetSymbolDataAscii(symbolData, ' ');
    break;
  case KARO_FONT_ASSET_33:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-.5,  5.5), naMakePos(-.5, .5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-.5, -3.5), 1, 0, 0, 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '!');
    break;
  case KARO_FONT_ASSET_34:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, 5.5), naMakePos(-3.5, 3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(  .5, 5.5), naMakePos( 0.5, 3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '\"');
    break;
  case KARO_FONT_ASSET_35:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-2.5,  5.5), naMakePos(-2.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5,  5.5), naMakePos( 1.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  3.5), naMakePos( 2.5 , 3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -1.5), naMakePos( 2.5, -1.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '#');
    break;
  case KARO_FONT_ASSET_36:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( -.5,  5.5), naMakePos(-.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.5,  5.5), naMakePos( .5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.5,  1.5), naMakePos(  0,  1.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(  -1, -3.5), naMakePos(  0, -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(   0,   -1), 2.5, -90,  90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-1.5,  3.5),   2,  90, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  .5,  3.5),   2,  30,  90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,  -.5),   3, 210, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, '$');
    break;
  case KARO_FONT_ASSET_37:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(2.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-2.5,  4.5), 2, 0, 0, 2, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 1.5, -2.5), 2, 0, 0, 2, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '%');
    break;
  case KARO_FONT_ASSET_38:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( -1,  1.5), naMakePos(2.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( -1,  3.5),   2,  0,                   0, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( -1,   -1), 2.5, 90, 304.992020198558662, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(1.1, -2.5), naMakePos(2.5,    0), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(0.433655860908321, -3.048079801297601), naMakePos(1.1, -2.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '&');
    break;
  case KARO_FONT_ASSET_39:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.5, 5.5), naMakePos(-1.5, 3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '\'');
    break;
  case KARO_FONT_ASSET_40:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(10.5, .5), 12, 150, 210, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, '(');
    break;
  case KARO_FONT_ASSET_41:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-11.5, .5), 12, -30, 30, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, ')');
    break;
  case KARO_FONT_ASSET_42:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, .5), naMakePos( 1.5, .5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-2.5,  3), naMakePos(  .5, -2), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(  .5,  3), naMakePos(-2.5, -2), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '*');
    break;
  case KARO_FONT_ASSET_43:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3,  .5), naMakePos( 1,   .5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1, 2.5), naMakePos(-1, -1.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '+');
    break;
  case KARO_FONT_ASSET_44:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-3.5, -3.5), 3, -60, 0, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, ',');
    break;
  case KARO_FONT_ASSET_45:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3, .5), naMakePos(1, .5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '-');
    break;
  case KARO_FONT_ASSET_46:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-.5, -3.5), 1, 0, 0, 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '.');
    break;
  case KARO_FONT_ASSET_47:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(1.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '/');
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
