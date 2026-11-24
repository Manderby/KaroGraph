
#include "KaroCell.h"

#include "NAUtility/NAMemory.h"

#include "../Chunk/KaroCellData.h"
#include "../../Presentation/OutputContexts/KaroOutputContext.h"
#include "KaroElement.h"
#include "KaroObject.h"



struct KaroCell{
  KaroObject object;
  NAPos pos;
  KaroCellData data;
};

NA_RUNTIME_TYPE(KaroCell, NA_NULL, NA_TRUE);



KARO_DEF KaroCell* karoCreateCell(NAPos pos, KaroCellData data) {
  KaroCell* cell = naCreate(KaroCell);
  karoInitElement(&cell->object, KARO_ELEMENT_CELL);
  cell->pos = pos;
  cell->data = data;
  return cell;
}



KARO_DEF NAPos karoGetCellAnchorPos(const KaroCell* cell) {
  return cell->pos;
}



KARO_DEF void karoDrawCell(const KaroCell* cell, KaroOutputContext* context) {
  NA_UNUSED(cell);
  NA_UNUSED(context);
}



KARO_DEF void karoDrawCellSurrounding(const KaroCell* cell, KaroOutputContext* context) {
  karoSetOutputContextLineWidth(context, 0.);
  karoDrawHakaRect(context, naMakeBorder2D(
    cell->pos.x - .5,
    cell->pos.x + .5,
    cell->pos.y - .5,
    cell->pos.y + .5));
}



KARO_DEF KaroSymbolId karoGetCellSymbolId(const KaroCell* cell) {
  return cell->data.symbolId;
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
