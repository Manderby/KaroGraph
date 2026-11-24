
// This file is included in the KaroAsset c files directly.

KARO_HDEF KaroSymbolData* karoNewSymbolDataWithAssetASCII_64_79(KaroFontAssetId id) {
  KaroSymbolData* symbolData = karoNewSymbolData();

  switch(id) {
  case KARO_FONT_ASSET_64:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5,  2.5), naMakePos( 2.5,  2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 1.5,  0.5), 2,  90, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, -1.5), naMakePos( 2.5, -1.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 2.5,  2.5), naMakePos( 2.5, -1.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( -.5,  2.5), 3,   0, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  2.5), naMakePos(-3.5, -1.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( -.5, -1.5), 3, 180, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( -.5, -4.5), naMakePos( 1.5, -4.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '@');
    break;
  case KARO_FONT_ASSET_65:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(-3.5,  3), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,    3), 2.5, 0, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, -3.5), naMakePos( 1.5,  3), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,   .5), naMakePos( 1.5, .5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'A');
    break;
  case KARO_FONT_ASSET_66:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,   -1), 2.5, -90, 90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(  -1, -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  1.5), naMakePos(  -1,  1.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,  3.5),   2, -90, 90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  5.5), naMakePos(  -1,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(-3.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'B');
    break;
  case KARO_FONT_ASSET_67:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( -.5, 1.5), 4,  60,  90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( -.5, 2.5), 3,  90, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( -.5, -.5), 3, 180, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -.5), naMakePos(-3.5, 2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( -.5,  .5), 4, -90, -60, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, 'C');
    break;
  case KARO_FONT_ASSET_68:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-1.5,  -.5), 3, -90,  0, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-1.5,  2.5), 3,   0, 90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(-3.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5,  -.5), naMakePos( 1.5,  2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  5.5), naMakePos(-1.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(-1.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'D');
    break;
  case KARO_FONT_ASSET_69:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(-3.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  5.5), naMakePos( 1.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  1.5), naMakePos( -.5,  1.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos( 1.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'E');
    break;
  case KARO_FONT_ASSET_70:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(-3.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  5.5), naMakePos( 1.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  1.5), naMakePos( -.5, 1.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'F');
    break;
  case KARO_FONT_ASSET_71:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(   2,  5.5), naMakePos( -.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( -.5,  2.5), 3,  90, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  -.5), naMakePos(-3.5,  2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( -.5,  -.5), 3, 180, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( -.5, -3.5), naMakePos( 2.5 ,-3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 2.5, -3.5), naMakePos( 2.5,  1.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(  .5,  1.5), naMakePos( 2.5,  1.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'G');
    break;
  case KARO_FONT_ASSET_72:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(-3.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  1.5), naMakePos( 1.5,  1.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5,  5.5), naMakePos( 1.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'H');
    break;
  case KARO_FONT_ASSET_73:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( -3,  5.5), naMakePos(  2,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-.5, -3.5), naMakePos(-.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( -3, -3.5), naMakePos(  2, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'I');
    break;
  case KARO_FONT_ASSET_74:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( -.5, 5.5), naMakePos(1.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, 5.5), naMakePos(1.5, -.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-1.5, -.5), 3, -90,   0, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-1.5,  .5), 4, 240, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, 'J');
    break;
  case KARO_FONT_ASSET_75:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,   5.5), naMakePos(-3.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.5,     1), naMakePos( 1.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -1.75), naMakePos(   1,  5.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'K');
    break;
  case KARO_FONT_ASSET_76:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(-3.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos( 1.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'L');
    break;
  case KARO_FONT_ASSET_77:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(-3.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 2.5, -3.5), naMakePos( 2.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  5.5), naMakePos( -.5,  .5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 2.5,  5.5), naMakePos( -.5,  .5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'M');
    break;
  case KARO_FONT_ASSET_78:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(-3.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, -3.5), naMakePos( 1.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  5.5), naMakePos( 1.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'N');
    break;
  case KARO_FONT_ASSET_79:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,  3), 2.5,   0, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -1), naMakePos(-3.5, 3), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, -1), naMakePos( 1.5, 3), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1, -1), 2.5, 180, 360, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, 'O');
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
