
#include "../../Application/KaroCommon.h"
#include "../../Business/KaroSymbolData.h"
#include "KaroAsset.h"
#include "KaroAssetIds.h"



KARO_HDEF KaroSymbolData* karoNewSymbolDataWithDocAsset(KaroDocAssetld id) {
  KaroSymbolData* symbolData = karoNewSymbolData();

  NASize hakaSizep = karoGetRasterAspectHakaSize(KARO_RASTER_ASPECT_PORTRAIT, KARO_HAKA_SPACING_BASE);
  NASize hakaSizes = karoGetRasterAspectHakaSize(KARO_RASTER_ASPECT_SQUARE, KARO_HAKA_SPACING_BASE);
  NASize hakaSizel = karoGetRasterAspectHakaSize(KARO_RASTER_ASPECT_LANDSCAPE, KARO_HAKA_SPACING_BASE);

  switch(id) {
  case KARO_DOC_ASSET_BOX_BIG:
    karoSetSymbolDataName(symbolData, "Big Box");
    KARO_ADD_SYMB_PRIM_RECT  (naMakeBorder2D(-9, 9, -9, 9), 1, 0, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataInvertBlack(symbolData, NA_TRUE);
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'O');
    break;
  case KARO_DOC_ASSET_BOX_SMALL:
    karoSetSymbolDataName(symbolData, "Small Box");
    KARO_ADD_SYMB_PRIM_RECT  (naMakeBorder2D(-4.5, 4.5, -4.5, 4.5), 1, 0, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataInvertBlack(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'o');
    break;
  case KARO_DOC_ASSET_BOX_SMALL_WITH_CHECK:
    karoSetSymbolDataName(symbolData, "Small Box with Check");
    KARO_ADD_SYMB_PRIM_RECT  (naMakeBorder2D(-4.5, 4.5, -4.5, 4.5), 1, 0, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-2, 0), naMakePos(-.5, -2), 2, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-.5, -2), naMakePos(2, 2), 2, 0));
    karoSetSymbolDataInvertBlack(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'v');
    break;
  case KARO_DOC_ASSET_BOX_SMALL_WITH_CROSS:
    karoSetSymbolDataName(symbolData, "Small Box with Cross");
    KARO_ADD_SYMB_PRIM_RECT  (naMakeBorder2D(-4.5, 4.5, -4.5, 4.5), 1, 0, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-2, -2), naMakePos( 2, 2), 2, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 2, -2), naMakePos(-2, 2), 2, 0));
    karoSetSymbolDataInvertBlack(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'x');
    break;
  case KARO_DOC_ASSET_BOX_SMALL_WITH_DOT:
    karoSetSymbolDataName(symbolData, "Small Box with Dot");
    KARO_ADD_SYMB_PRIM_RECT  (naMakeBorder2D(-4.5, 4.5, -4.5, 4.5), 1, 0, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(0, 0), 2.5, 0., 0., 0, KARO_COLOR_TRANSPARENT, 0));
    karoSetSymbolDataInvertBlack(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'o');
    break;
  case KARO_DOC_ASSET_CIRCLE_BIG:
    karoSetSymbolDataName(symbolData, "Big Circle");
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(0, 0), 9, 0., 0., 1, 0, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataInvertBlack(symbolData, NA_TRUE);
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'O');
    break;
  case KARO_DOC_ASSET_CIRCLE_SMALL:
    karoSetSymbolDataName(symbolData, "Small Circle");
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(0, 0), 4.5, 0., 0., 1, 0, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataInvertBlack(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'o');
    break;
  case KARO_DOC_ASSET_CIRCLE_SMALL_WITH_DOT:
    karoSetSymbolDataName(symbolData, "Small Circle with Dot");
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 0,  0), 4.5, 0., 0., 1, 0, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(0, 0), 2, 0., 0., 1, 0, 0));
    karoSetSymbolDataInvertBlack(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'o');
    break;
  case KARO_DOC_ASSET_CIRCLE_SMALL_WITH_DOT_INVERTED:
    karoSetSymbolDataName(symbolData, "Inverted Small Circle with Dot");
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 0,  0), 5, 0., 0, 0, KARO_COLOR_TRANSPARENT, 0));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(0, 0), 2.5, 0., 0., 0, 0, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataInvertBlack(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'o');
    break;
  case KARO_DOC_ASSET_CIRCLE_TINY:
    karoSetSymbolDataName(symbolData, "Tiny Circle");
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(0, 0), 2, 0., 0., 1, 0, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataInvertBlack(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, '.');
    break;
  case KARO_DOC_ASSET_DOT_BIG:
    karoSetSymbolDataName(symbolData, "Big Dot");
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(0, 0), 9, 0., 0., 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'O');
    break;
  case KARO_DOC_ASSET_DOT_SMALL:
    karoSetSymbolDataName(symbolData, "Small Dot");
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(0, 0), 4.5, 0., 0., 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'o');
    break;
  case KARO_DOC_ASSET_DOT_TINY:
    karoSetSymbolDataName(symbolData, "Tiny Dot");
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(0, 0), 2, 0., 0., 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, '.');
    break;
  case KARO_DOC_ASSET_FACE_1_SMILING:
    karoSetSymbolDataName(symbolData, "Smiling Face");
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 0, 0), 9,    0.,   0., 1, 0, 14));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-4, 3), 2,    0.,   0., 0, KARO_COLOR_TRANSPARENT, 0));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 4, 3), 2,    0.,   0., 0, KARO_COLOR_TRANSPARENT, 0));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 0, 0), 5, -160., -20., 2, 0, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, '5');
    break;
  case KARO_DOC_ASSET_FACE_2_HAPPY:
    karoSetSymbolDataName(symbolData, "Happy face");
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 0, 0),  9,    0.,   0., 1, 0, 13));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-4, 3),  2,    0.,   0., 0, KARO_COLOR_TRANSPARENT, 0));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 4, 3),  2,    0.,   0., 0, KARO_COLOR_TRANSPARENT, 0));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 0, 6), 10, -120., -60., 2, 0, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, '4');
    break;
  case KARO_DOC_ASSET_FACE_3_NEUTRAL:
    karoSetSymbolDataName(symbolData, "Neutral Face");
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 0,  0), 9, 0., 0., 1, 0, 12));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-4,  3), 2, 0., 0., 0, KARO_COLOR_TRANSPARENT, 0));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 4,  3), 2, 0., 0., 0, KARO_COLOR_TRANSPARENT, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-5, -2), naMakePos(5, -2), 2, 0));
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, '3');
    break;
  case KARO_DOC_ASSET_FACE_4_UNHAPPY:
    karoSetSymbolDataName(symbolData, "Unhappy face");
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 0,   0),  9,  0.,   0., 1, 0, 11));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-4,   3),  2,  0.,   0., 0, KARO_COLOR_TRANSPARENT, 0));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 4,   3),  2,  0.,   0., 0, KARO_COLOR_TRANSPARENT, 0));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 0, -12), 10, 60., 120., 2, 0, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, '2');
    break;
  case KARO_DOC_ASSET_FACE_5_FROWNING:
    karoSetSymbolDataName(symbolData, "Frowning face");
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 0,  0), 9,  0.,   0., 1, 0, 10));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-4,  3), 2,  0.,   0., 0, KARO_COLOR_TRANSPARENT, 0));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 4,  3), 2,  0.,   0., 0, KARO_COLOR_TRANSPARENT, 0));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos( 0, -6), 5, 20., 160., 2, 0, KARO_COLOR_TRANSPARENT));
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, '1');
    break;
  case KARO_DOC_ASSET_MARK_CHECK:
    karoSetSymbolDataName(symbolData, "Check");
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-4.5, 0), naMakePos( -1, -4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1, -4.5), naMakePos(4.5, 4.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'V');
    break;
  case KARO_DOC_ASSET_MARK_CHEVRON:
    karoSetSymbolDataName(symbolData, "Chevron");
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-4.5, 2), naMakePos( 0, -2), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(0, -2), naMakePos(4.5, 2), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'V');
    break;
  case KARO_DOC_ASSET_MARK_CROSS:
    karoSetSymbolDataName(symbolData, "Cross");
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-4.5, -4.5), naMakePos( 4.5, 4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos( 4.5, -4.5), naMakePos(-4.5, 4.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'X');
    break;
  case KARO_DOC_ASSET_MARK_MENU:
    karoSetSymbolDataName(symbolData, "Menu");
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-4.5, 4.5), naMakePos( 4.5, 4.5), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-4.5, 0), naMakePos( 4.5, 0), 2, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-4.5, -4.5), naMakePos( 4.5, -4.5), 2, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'M');
    break;
  case KARO_DOC_ASSET_MARK_RESET:
    karoSetSymbolDataName(symbolData, "Reset");
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos(0, 0), 5, -180, 90, 2, KARO_COLOR_FOREGROUND, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(-3, 5), naMakePos(0, 3), naMakePos(0, 7), 2, KARO_COLOR_FOREGROUND, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    karoSetSymbolDataAscii(symbolData, 'R');
    break;
  case KARO_DOC_ASSET_MESSAGE_ACCEPT:
    karoSetSymbolDataName(symbolData, "Accept");
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos(    0,    0),     8,  0,   0, 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_STRONG_GREEN_BLUE));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-4.5, 0), naMakePos( -1.5, -4), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-1.5, -4), naMakePos(3.5, 3.5), 2, KARO_COLOR_WHITE));
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'V');
    break;
  case KARO_DOC_ASSET_MESSAGE_CRITICAL:
    karoSetSymbolDataName(symbolData, "Critical");
    KARO_ADD_SYMB_PRIM_RECT  (naMakeBorder2D(-6.5, 6.5, -6.5, 6.5), 2, KARO_COLOR_STRONG_PURPLE, KARO_COLOR_STRONG_PURPLE));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(4, 5), naMakePos(0, 2.5), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(0, 2.5), naMakePos(3, .5), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(3, .5), naMakePos(-4.5, -4.5), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(-4.5, -4.5), naMakePos(-3.113249509436927, -1.171798822648626), naMakePos(-0.894448724536011, -4.5), 2, KARO_COLOR_WHITE, KARO_COLOR_WHITE, NA_FALSE, NA_FALSE, NA_FALSE));
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'C');
    break;
  case KARO_DOC_ASSET_MESSAGE_ERROR:
    karoSetSymbolDataName(symbolData, "Error");
    KARO_ADD_SYMB_PRIM_RECT  (naMakeBorder2D(-2.5, 2.5, -6.5, 6.5), 2, KARO_COLOR_STRONG_RED, KARO_COLOR_STRONG_RED));
    KARO_ADD_SYMB_PRIM_RECT  (naMakeBorder2D(-6.5, 6.5, -2.5, 2.5), 2, KARO_COLOR_STRONG_RED, KARO_COLOR_STRONG_RED));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(-6.5, -2.5), naMakePos(-2.5, -6.5), naMakePos(0, 0), 2, KARO_COLOR_STRONG_RED, KARO_COLOR_STRONG_RED, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(-6.5, 2.5), naMakePos(-2.5, 6.5), naMakePos(0, 0), 2, KARO_COLOR_STRONG_RED, KARO_COLOR_STRONG_RED, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(6.5, -2.5), naMakePos(2.5, -6.5), naMakePos(0, 0), 2, KARO_COLOR_STRONG_RED, KARO_COLOR_STRONG_RED, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(6.5, 2.5), naMakePos(2.5, 6.5), naMakePos(0, 0), 2, KARO_COLOR_STRONG_RED, KARO_COLOR_STRONG_RED, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-3, -3), naMakePos(3, 3), 2, KARO_COLOR_WHITE));
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'X');
    break;
  case KARO_DOC_ASSET_MESSAGE_INFO:
    karoSetSymbolDataName(symbolData, "Info");
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos(    0,    0),     8,  0,   0, 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_STRONG_CYAN));
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos(    0,    2),   2.5, 90, 150, 2, KARO_COLOR_WHITE, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos(    0,  2.5),     2,  0,  90, 2, KARO_COLOR_WHITE, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos( .375,  2.5), 1.625, -67.380180482061888,   0, 2, KARO_COLOR_WHITE, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos(1.625,  -.5), 1.625, 112.619819517938112, 180, 2, KARO_COLOR_WHITE, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos(    0, -4.5),     1,  0,   0, 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_WHITE));
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, '?');
    break;
  case KARO_DOC_ASSET_MESSAGE_WARNING:
    karoSetSymbolDataName(symbolData, "Warning");
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(-7., -6), naMakePos(7., -6), naMakePos(0, 7), 2, KARO_COLOR_STRONG_ORANGE, KARO_COLOR_STRONG_ORANGE, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(0, 4), naMakePos(0, -.5), 2, KARO_COLOR_WHITE));
    KARO_ADD_SYMB_PRIM_CIRCLE  (naMakePos(0, -4.5), 1, 0, 0, 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_WHITE));
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, '!');
    break;
  case KARO_DOC_ASSET_RECTANGLE_BIG_LANDSCAPE:
    karoSetSymbolDataName(symbolData, "Big Landscape Rectangle");
    KARO_ADD_SYMB_PRIM_RECT  (naMakeBorder2D(-hakaSizel.width, hakaSizel.width, -hakaSizel.height, hakaSizel.height), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'X');
    break;
  case KARO_DOC_ASSET_RECTANGLE_BIG_PORTRAIT:
    karoSetSymbolDataName(symbolData, "Big Portrait Rectangle");
    KARO_ADD_SYMB_PRIM_RECT  (naMakeBorder2D(-hakaSizep.width, hakaSizep.width, -hakaSizep.height, hakaSizep.height), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'X');
    break;
  case KARO_DOC_ASSET_RECTANGLE_BIG_SQUARE:
    karoSetSymbolDataName(symbolData, "Big Square");
    KARO_ADD_SYMB_PRIM_RECT  (naMakeBorder2D(-hakaSizes.width, hakaSizes.width, -hakaSizes.height, hakaSizes.height), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'X');
    break;
  case KARO_DOC_ASSET_RECTANGLE_SMALL_LANDSCAPE:
    karoSetSymbolDataName(symbolData, "Small Landscape Rectangle");
    KARO_ADD_SYMB_PRIM_RECT  (naMakeBorder2D(-.5 * hakaSizel.width, .5 * hakaSizel.width, -.5 * hakaSizel.height, .5 * hakaSizel.height), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'x');
    break;
  case KARO_DOC_ASSET_RECTANGLE_SMALL_PORTRAIT:
    karoSetSymbolDataName(symbolData, "Small Portrait Rectangle");
    KARO_ADD_SYMB_PRIM_RECT  (naMakeBorder2D(-.5 * hakaSizep.width, .5 * hakaSizep.width, -.5 * hakaSizep.height, .5 * hakaSizep.height), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'x');
    break;
  case KARO_DOC_ASSET_RECTANGLE_SMALL_SQUARE:
    karoSetSymbolDataName(symbolData, "Small Square");
    KARO_ADD_SYMB_PRIM_RECT  (naMakeBorder2D(-.5 * hakaSizes.width, .5 * hakaSizes.width, -.5 * hakaSizes.height, .5 * hakaSizes.height), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    karoSetSymbolDataAscii(symbolData, 'x');
    break;
  case KARO_DOC_ASSET_SHAPE_ARROW:
    karoSetSymbolDataName(symbolData, "Arrow");
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(-7, 7), naMakePos(-2, -6), naMakePos(1, 0), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(-7, 7), naMakePos(6, 2), naMakePos(0, -1), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(-2, 0), naMakePos(5, -7), naMakePos(2, 0), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(0, 2), naMakePos(7, -5), naMakePos(0, -2), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(5, -7), naMakePos(7, -5), naMakePos(0, 0), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-7, 7), naMakePos(-2, -6), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-7, 7), naMakePos(6, 2), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-2, -6), naMakePos(0, -2), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(6, 2), naMakePos(2, 0), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(0, -2), naMakePos(5, -7), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(2, 0), naMakePos(7, -5), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(5, -7), naMakePos(7, -5), 1, 0));
    karoSetSymbolDataInvertBlack(symbolData, NA_TRUE);
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'A');
    break;
  case KARO_DOC_ASSET_SHAPE_DIAMOND:
    karoSetSymbolDataName(symbolData, "Diamond");
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(-8, 0), naMakePos(0, -8), naMakePos(1, 1), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(0, -8), naMakePos(8, 0), naMakePos(-1, 1), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(-8, 0), naMakePos(0, 8), naMakePos(1, -1), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(0, 8), naMakePos(8, 0), naMakePos(-1, -1), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-8, 0), naMakePos(0, -8), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(0, -8), naMakePos(8, 0), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(8, 0), naMakePos(0, 8), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(0, 8), naMakePos(-8, 0), 1, 0));
    karoSetSymbolDataInvertBlack(symbolData, NA_TRUE);
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'D');
    break;
  case KARO_DOC_ASSET_SHAPE_HEART:
    karoSetSymbolDataName(symbolData, "Heart");
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-3.67157287525381, 1.82842712474619), 4, 0., 0., 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(3.67157287525381, 1.82842712474619), 4, 0., 0., 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(0, -7.5), naMakePos(-6.5, -1), naMakePos(6.5, -1), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(-3, -2.5), naMakePos(3, -2.5), naMakePos(0, 1.5), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(-3.67157287525381, 1.82842712474619), 4, 23.379997360805856, 225, 1, 0, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_CIRCLE(naMakePos(3.67157287525381, 1.82842712474619), 4, -45, 156.620002639194144, 1, 0, KARO_COLOR_TRANSPARENT));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(0, -7.5), naMakePos(-6.5, -1), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(0, -7.5), naMakePos(6.5, -1), 1, 0));
    karoSetSymbolDataInvertBlack(symbolData, NA_TRUE);
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'H');
    break;
  case KARO_DOC_ASSET_SHAPE_HEXAGON:
    karoSetSymbolDataName(symbolData, "Hexagon");
    KARO_ADD_SYMB_PRIM_RECT  (naMakeBorder2D( -4, 4, -6.928203230275509, 6.928203230275509), 0, 0, KARO_COLOR_FOREGROUND));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(-8, 0), naMakePos(-4, 6.928203), naMakePos(1, -1), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(-4, 6.928203), naMakePos(4, 6.928203), naMakePos(0, -1), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(4, 6.928203), naMakePos(8, 0), naMakePos(-1, -1), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(-8, 0), naMakePos(-4, -6.928203), naMakePos(1, 1), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(-4, -6.928203), naMakePos(4, -6.928203), naMakePos(0, 1), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(4, -6.928203), naMakePos(8, 0), naMakePos(-1, 1), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-8, 0), naMakePos(-4, 6.928203230275509), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-4, 6.928203230275509), naMakePos(4, 6.928203230275509), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(4, 6.928203230275509), naMakePos(8, 0), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(8, 0), naMakePos(4, -6.928203230275509), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(4, -6.928203230275509), naMakePos(-4, -6.928203230275509), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-4, -6.928203230275509), naMakePos(-8, 0), 1, 0));
    karoSetSymbolDataInvertBlack(symbolData, NA_TRUE);
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, 'X');
    break;
  case KARO_DOC_ASSET_SHAPE_STAR:
    karoSetSymbolDataName(symbolData, "Star");
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(0, 8), naMakePos(-3.82792863758418, 0.243769410125094), naMakePos(3.82792863758418, 0.243769410125094), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(8.559508646656382, 1.781152949374527), naMakePos(0, 3.024922359499622), naMakePos(2.365790004536102, -4.256230589874906), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(5.290067270632258, -8.281152949374527), naMakePos(3.82792863758418, 0.243769410125094), naMakePos(-2.365790004536102, -4.256230589874906), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(-5.290067270632258, -8.281152949374527), naMakePos(2.365790004536102, -4.256230589874906), naMakePos(-3.82792863758418, 0.243769410125094), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(-8.559508646656382, 1.781152949374527), naMakePos(-2.365790004536102, -4.256230589874906), naMakePos(0, 3.0249223594), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_TRIANGLE  (naMakePos(-3, -4), naMakePos(3, -4), naMakePos(0, 4), 0, KARO_COLOR_TRANSPARENT, KARO_COLOR_FOREGROUND, NA_FALSE, NA_FALSE, NA_FALSE));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(0, 8), naMakePos(2.645033635316129, 2.640576474687263), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(2.645033635316129, 2.640576474687263), naMakePos(8.559508646656382, 1.781152949374527), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(8.559508646656382, 1.781152949374527), naMakePos(4.279754323328191, -2.390576474687263), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(4.279754323328191, -2.390576474687263), naMakePos(5.290067270632258, -8.281152949374527), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(5.290067270632258, -8.281152949374527), naMakePos(0, -5.5), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(0, -5.5), naMakePos(-5.290067270632258, -8.281152949374527), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-5.290067270632258, -8.281152949374527), naMakePos(-4.279754323328191, -2.390576474687263), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-4.279754323328191, -2.390576474687263), naMakePos(-8.559508646656382, 1.781152949374527), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-8.559508646656382, 1.7811529493745270), naMakePos(-2.645033635316129, 2.640576474687263), 1, 0));
    KARO_ADD_SYMB_PRIM_LINE  (naMakePos(-2.645033635316129, 2.640576474687263), naMakePos(0, 8), 1, 0));
    karoSetSymbolDataInvertBlack(symbolData, NA_TRUE);
    karoSetSymbolDataLarge(symbolData, NA_TRUE);
    karoSetSymbolDataAscii(symbolData, '*');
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
