
// This file is included in the KaroAsset c files directly.

KARO_HDEF KaroSymbolData* karoNewSymbolDataWithAssetASCII_48_63(KaroFontAssetId id) {
  KaroSymbolData* symbolData = karoNewSymbolData();

  switch(id) {
  case KARO_FONT_ASSET_48:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1, -1), 2.5, -180,   0, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,  3), 2.5,    0, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -1), naMakePos(-3.5, 3), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 1.5, -1), naMakePos( 1.5, 3), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(  -3, -2), naMakePos(   1, 4), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '0');
    break;
  case KARO_FONT_ASSET_49:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-2.5,  3.5), naMakePos(-.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( -.5,  5.5), naMakePos(-.5, -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(  -3, -3.5), naMakePos(  2, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '1');
    break;
  case KARO_FONT_ASSET_50:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(              1.5,             -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -3.5), naMakePos(0.521782082977391, 2.02949083343503), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-1.5,  3.5), 2.5, -36.029638292445476,   0, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,  3.5),   2,                   0,  90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,    3), 2.5,                  90, 150, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, '2');
    break;
  case KARO_FONT_ASSET_51:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-1,  -1), 2.5,  -90,  90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-1, -.5),   3, -150, -90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-1, 3.5),   2,  -90,  90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-1,   3), 2.5,   90, 150, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, '3');
    break;
  case KARO_FONT_ASSET_52:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(  .5,   1), naMakePos( .5, -3.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -.5), naMakePos(1.5,  -.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, -.5), naMakePos(  0,  5.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '4');
    break;
  case KARO_FONT_ASSET_53:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  5.5), naMakePos( 1.5,  5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  5.5), naMakePos(-3.5,  1.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  1.5), naMakePos(  -1,  1.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,   -1), 2.5, -90, 90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(  -3, -3.5), naMakePos(  -1, -3.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '5');
    break;
  case KARO_FONT_ASSET_54:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  -1,  -1), 2.5,  0, 360, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(  .5, 1.5),   4, 90, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5, 1.5), naMakePos(-3.5, -1), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '6');
    break;
  case KARO_FONT_ASSET_55:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3.5,  5.5), naMakePos(1.5, 5.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(13.5, -3.5), 15, 143.1300512917725, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, '7');
    break;
  case KARO_FONT_ASSET_56:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-1,  -1), 2.5, 0, 360, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-1, 3.5),   2, 0, 360, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, '8');
    break;
  case KARO_FONT_ASSET_57:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( -1, .5),   4, -120, -90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( -1, -1), 2.5,  -90,   0, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(1.5,  3), naMakePos(1.5, -1), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( -1,  3), 2.5,    0, 360, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataAscii(symbolData, '9');
    break;
  case KARO_FONT_ASSET_58:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-.5, -3.5), 1, 0, 0, 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-.5,  1.5), 1, 0, 0, 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, ':');
    break;
  case KARO_FONT_ASSET_59:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-3.5, -3.5), 3, -60, 0, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( -.5,  1.5), 1,   0, 0, 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, ';');
    break;
  case KARO_FONT_ASSET_60:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3, .5), naMakePos(1,  3), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3, .5), naMakePos(1, -2), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '<');
    break;
  case KARO_FONT_ASSET_61:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3,  2.5), naMakePos(1,  2.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3, -1.5), naMakePos(1, -1.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '=');
    break;
  case KARO_FONT_ASSET_62:
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(1, .5), naMakePos(-3,  3), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(1, .5), naMakePos(-3, -2), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '>');
    break;
  case KARO_FONT_ASSET_63:
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(   -.5,    3),   2.5,                  90, 150, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(   -.5,  3.5),     2,                   0,  90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-0.125,  3.5), 1.625, -67.380180482061888,   0, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 1.125,   .5), 1.625, 112.619819517938112, 180, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(   -.5, -3.5),     1,                   0,   0, 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '?');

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
