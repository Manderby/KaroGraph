
#ifndef KARO_CELL_INCLUDED
#define KARO_CELL_INCLUDED

#include "NAMath/NACoord.h"

#include "../../Application/KaroCommon.h"

KARO_PROTOTYPE(KaroCellData);
KARO_PROTOTYPE(KaroOutputContext);



typedef struct KaroCell KaroCell;

KARO_API KaroCell* karoCreateCell(NAPos pos, KaroCellData data);

KARO_API NAPos karoGetCellAnchorPos(const KaroCell* cell);

KARO_API void karoDrawCell(const KaroCell* cell, KaroOutputContext* context);
KARO_API void karoDrawCellSurrounding(const KaroCell* cell, KaroOutputContext* context);

KARO_API KaroSymbolId karoGetCellSymbolId(const KaroCell* cell);



#endif // KARO_CELL_INCLUDED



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
