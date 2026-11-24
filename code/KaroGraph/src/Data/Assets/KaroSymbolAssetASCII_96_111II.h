
// This file is included in the KaroAsset c files directly.

KARO_HDEF KaroSymbolData* karoNewSymbolDataWithAssetASCII_96_111(KaroFontAssetId id) {
  KaroSymbolData* symbolData = karoNewSymbolData();

  switch(id) {
  case KARO_FONT_ASSET_96:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.5, 5.5), naMakePos(.5, 2.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '`');
    break;
  case KARO_FONT_ASSET_97:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-2.5,  2.5), naMakePos( -1,  2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,    0), 2.5,   0,  90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(  -2,  -.5), naMakePos(1.5,  -.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -2,   -2), 1.5,  90, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(  -2, -3.5), naMakePos( -1, -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,   -1), 2.5, -90,   0, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5,   -0), naMakePos(1.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'a');
    break;
  case KARO_FONT_ASSET_98:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,    0), 2.5,   0, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,   -1), 2.5, 180, 360, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(-3.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5,   -1), naMakePos( 1.5,   0), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'b');
    break;
  case KARO_FONT_ASSET_99:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-.5, -1.5), 4,  60, 90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-.5,  -.5), 3,  90, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-.5,   .5), 4, 270, 300, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, 'c');
    break;
  case KARO_FONT_ASSET_100:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,    0), 2.5,   0, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,   -1), 2.5, 180, 360, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,   -1), naMakePos(-3.5,   0), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, -3.5), naMakePos( 1.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'd');
    break;
  case KARO_FONT_ASSET_101:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  -.5), naMakePos(1.5,  -.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,    0), 2.5,   0, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,   -1), 2.5, 180, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(  -1, -3.5), naMakePos( .5, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'e');
    break;
  case KARO_FONT_ASSET_102:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  .5,  3.5), 2, 90, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(  .5,  5.5), naMakePos( 1.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  2.5), naMakePos(  .5, 2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.5, -3.5), naMakePos(-1.5, 3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'f');
    break;
  case KARO_FONT_ASSET_103:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,    0), 2.5,   0, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,   -1), 2.5, 180, 360, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,   -1), naMakePos(-3.5,    0), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5,   -4), naMakePos( 1.5,  2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,   -4), 2.5, 270, 360, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-2.5, -6.5), naMakePos(  -1, -6.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'g');
    break;
  case KARO_FONT_ASSET_104:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  5.5), naMakePos(-3.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,    0), 2.5, 0, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, -3.5), naMakePos( 1.5,  -.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'h');
    break;
  case KARO_FONT_ASSET_105:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-.5,  5.5), 1, 0, 0, 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( -2,  2.5), naMakePos(-.5,  2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-.5, -3.5), naMakePos(-.5,  2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( -3, -3.5), naMakePos(  2, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'i');
    break;
  case KARO_FONT_ASSET_106:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(   0,  5.5), 1, 0, 0, 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.5,  2.5), naMakePos(.5, 2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(  .5, -4.5), naMakePos(.5, 2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-1.5, -4.5), 2, -180, 0, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, 'j');
    break;
  case KARO_FONT_ASSET_107:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( -3.5, 5.5), naMakePos(-3.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( -3.5,  -2), naMakePos(   1,  2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.25, .25), naMakePos( 1.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'k');
    break;
  case KARO_FONT_ASSET_108:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.5,  5.5), naMakePos(-1.5, -1.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  .5, -1.5), 2, 180, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, 'l');
    break;
  case KARO_FONT_ASSET_109:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  2.5), naMakePos(-3.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -2,    1), 1.5, 0, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( -.5, -3.5), naMakePos( -.5,    1), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(   1,    1), 1.5, 0, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 2.5, -3.5), naMakePos( 2.5,    1), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'm');
    break;
  case KARO_FONT_ASSET_110:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  2.5), naMakePos(-3.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,    0), 2.5, 0, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, -3.5), naMakePos( 1.5,  -.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'n');
    break;
  case KARO_FONT_ASSET_111:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,  0), 2.5,   0, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1, -1), 2.5, 180, 360, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -1), naMakePos(-3.5, 0), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, -1), naMakePos( 1.5, 0), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'o');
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
