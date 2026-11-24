
#ifndef KARO_DOCUMENT_FORMAT_V3_INCLUDED
#define KARO_DOCUMENT_FORMAT_V3_INCLUDED

#include "NAMath/NACoord.h"



KARO_PROTOTYPE(NABufferIterator);
KARO_PROTOTYPE(NAList);
KARO_PROTOTYPE(NAPtr);
KARO_PROTOTYPE(NATree);
KARO_PROTOTYPE(NATreeIterator);
KARO_PROTOTYPE(KaroDocument);



#define KARO_DOCV3_CHUNKEXPONENT 4
#define KARO_DOCV3_CHUNKSIZE (1 << KARO_DOCV3_CHUNKEXPONENT)

#define KARO_DOCV3_LINE_N 0x01
#define KARO_DOCV3_LINE_T 0x02
#define KARO_DOCV3_LINE_E 0x04
#define KARO_DOCV3_LINE_R 0x08
#define KARO_DOCV3_LINE_A 0x10
#define KARO_DOCV3_LINE_B 0x20
#define KARO_DOCV3_LINE_S 0x40
#define KARO_DOCV3_LINE_L 0x80

#define KARO_DOCV3_SYMBOL_NULL            0x00
#define KARO_DOCV3_SYMBOL_SMALL_DOT       0x01
#define KARO_DOCV3_SYMBOL_BLACK_DOT       0x02
#define KARO_DOCV3_SYMBOL_WHITE_DOT       0x03
#define KARO_DOCV3_SYMBOL_SMALL_PIXEL     0x04
#define KARO_DOCV3_SYMBOL_LARGE_PIXEL     0x05
#define KARO_DOCV3_SYMBOL_STRAIGHT_JUMP   0x06
#define KARO_DOCV3_SYMBOL_DIAGONAL_JUMP   0x07

// TRBL stands for Top, Right, Bottom, Left
// NEAS stands for Northamerica, Europe, Africa, Southamerica. Looking at the
// center of the atlantic ocean, these continents denote the direction in
// which the diagonal directions point.

#define KARO_DOCV3_SYMBOL_CURVE_NE   0x08
#define KARO_DOCV3_SYMBOL_CURVE_TR   0x09
#define KARO_DOCV3_SYMBOL_CURVE_EA   0x0a
#define KARO_DOCV3_SYMBOL_CURVE_RB   0x0b
#define KARO_DOCV3_SYMBOL_CURVE_AS   0x0c
#define KARO_DOCV3_SYMBOL_CURVE_BL   0x0d
#define KARO_DOCV3_SYMBOL_CURVE_SN   0x0e
#define KARO_DOCV3_SYMBOL_CURVE_LT   0x0f

// Hint: In and Out need to be interpreted symbol-riented: Shall the arrow
// point towards the middle of the symbol (in) or away from it (ouy)

#define KARO_DOCV3_SYMBOL_ARROW_IN_N      0x10
#define KARO_DOCV3_SYMBOL_ARROW_IN_T      0x11
#define KARO_DOCV3_SYMBOL_ARROW_IN_E      0x12
#define KARO_DOCV3_SYMBOL_ARROW_IN_R      0x13
#define KARO_DOCV3_SYMBOL_ARROW_IN_A      0x14
#define KARO_DOCV3_SYMBOL_ARROW_IN_B      0x15
#define KARO_DOCV3_SYMBOL_ARROW_IN_S      0x16
#define KARO_DOCV3_SYMBOL_ARROW_IN_L      0x17

#define KARO_DOCV3_SYMBOL_ARROW_OUT_N     0x18
#define KARO_DOCV3_SYMBOL_ARROW_OUT_T     0x19
#define KARO_DOCV3_SYMBOL_ARROW_OUT_E     0x1a
#define KARO_DOCV3_SYMBOL_ARROW_OUT_R     0x1b
#define KARO_DOCV3_SYMBOL_ARROW_OUT_A     0x1c
#define KARO_DOCV3_SYMBOL_ARROW_OUT_B     0x1d
#define KARO_DOCV3_SYMBOL_ARROW_OUT_S     0x1e
#define KARO_DOCV3_SYMBOL_ARROW_OUT_L     0x1f

typedef enum{
  KARO_DOCV3_RASTER_SQUARE_RECTANGLES,
  KARO_DOCV3_RASTER_SQUARE_DIAMONDS,
  KARO_DOCV3_RASTER_PORTRAIT_RECTANGLES,
  KARO_DOCV3_RASTER_PORTRAIT_COMBS,
  KARO_DOCV3_RASTER_PORTRAIT_TRIANGLES,
  KARO_DOCV3_RASTER_PORTRAIT_DOTS,
  KARO_DOCV3_RASTER_LANDSCAPE_RECTANGLES,
  KARO_DOCV3_RASTER_LANDSCAPE_COMBS,
  KARO_DOCV3_RASTER_LANDSCAPE_TRIANGLES,
  KARO_DOCV3_RASTER_LANDSCAPE_DOTS
} HuepDocV3RasterType;

typedef struct KaroDocV3ChunkData KaroDocV3ChunkData;
struct KaroDocV3ChunkData{
  NAByte* data;
};

typedef struct KaroDocV3FileData KaroDocV3FileData;

KARO_API NATree* karoGetDocV3FileDataSymbols(KaroDocV3FileData* fileData);
KARO_API NATree* karoGetDocV3FileDataLines(KaroDocV3FileData* fileData);
KARO_API void karoSetDocV3FileRaster(KaroDocV3FileData* fileData, HuepDocV3RasterType raster);

KARO_API void karoNandDocV3Line(NATreeIterator* lineIter, NAPosi64 pos, NAByte value);

KARO_API KaroDocV3FileData* karoAllocDocV3FileData(void);
KARO_API void karoDeallocDocV3FileData(KaroDocV3FileData* fileData);

KARO_API void karoReadDocV3FromBuffer  (KaroDocument* doc, NABufferIterator* iter, NAList* errorList);
KARO_API void karoReadDocV3FromFileData(KaroDocument* doc, KaroDocV3FileData* fileData);



#endif // KARO_DOCUMENT_FORMAT_V3_INCLUDED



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
