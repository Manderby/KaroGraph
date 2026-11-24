
// This file is included in the KaroAsset c files directly.

KARO_HDEF KaroSymbolData* karoNewSymbolDataWithAssetASCII_80_95(KaroFontAssetId id) {
  KaroSymbolData* symbolData = karoNewSymbolData();

  switch(id) {
  case KARO_FONT_ASSET_80:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  1.5), naMakePos( -.5, 1.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( -.5,  3.5), 2, -90, 90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  5.5), naMakePos( -.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(-3.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'P');
    break;
  case KARO_FONT_ASSET_81:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,    3), 2.5,   0, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,   -1), 2.5, 180, 360, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,   -1), naMakePos(-3.5,    3), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5,   -1), naMakePos( 1.5,    3), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(   1, -3.5),   2, 180, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(   1, -5.5), naMakePos( 1.5, -5.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'Q');
    break;
  case KARO_FONT_ASSET_82:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  1.5), naMakePos( -.5,  1.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( -.5,  3.5), 2, -90, 90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  5.5), naMakePos( -.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(-3.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.5,  1.5), naMakePos( 1.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'R');
    break;
  case KARO_FONT_ASSET_83:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-1, 2.5),   3,  50,  90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-1, 3.5),   2,  90, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-1,  -1), 2.5, -90,  90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-1, -.5),   3, 210, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, 'S');
    break;
  case KARO_FONT_ASSET_84:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-.5, -3.5), naMakePos(-.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( -3,  5.5), naMakePos(  2, 5.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'T');
    break;
  case KARO_FONT_ASSET_85:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,   -1), 2.5, 180, 270, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,   -1), naMakePos(-3.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(  -1, -3.5), naMakePos( 1.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, -3.5), naMakePos( 1.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'U');
    break;
  case KARO_FONT_ASSET_86:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, 5.5), naMakePos(-1, -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, 5.5), naMakePos(-1, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'V');
    break;
  case KARO_FONT_ASSET_87:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-2.5, -3.5), naMakePos(-3.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, -3.5), naMakePos( 2.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-2.5, -3.5), naMakePos( -.5, 1.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, -3.5), naMakePos( -.5, 1.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'W');
    break;
  case KARO_FONT_ASSET_88:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos( 1.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, -3.5), naMakePos(-3.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'X');
    break;
  case KARO_FONT_ASSET_89:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1, 1), naMakePos( 1.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1, 1), naMakePos(-3.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1, 1), naMakePos(  -1, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'Y');
    break;
  case KARO_FONT_ASSET_90:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  5.5), naMakePos(1.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(1.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(1.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'Z');
    break;
  case KARO_FONT_ASSET_91:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.5, -4.5), naMakePos(  .5, -4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.5, -4.5), naMakePos(-1.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.5,  5.5), naMakePos(  .5,  5.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '[');
    break;
  case KARO_FONT_ASSET_92:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(1.5, -3.5), naMakePos(-3.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '\\');
    break;
  case KARO_FONT_ASSET_93:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.1, -4.5), naMakePos(.5, -4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(  .5, -4.5), naMakePos(.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.5,  5.5), naMakePos(.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, ']');
    break;
  case KARO_FONT_ASSET_94:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3, 2.5), naMakePos(-1, 5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1, 2.5), naMakePos(-1, 5.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '^');
    break;
  case KARO_FONT_ASSET_95:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-4.5, -6.5), naMakePos(1.5, -6.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '_');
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
