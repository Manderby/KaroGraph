
#include "../../Application/KaroCommon.h"

#include "NAMath/NACoord.h"

KARO_PROTOTYPE(KaroElement);
KARO_PROTOTYPE(KaroModalInfo);
KARO_PROTOTYPE(KaroToolStatus);
KARO_PROTOTYPE(KaroWindowController);
KARO_PROTOTYPE(KaroWork);



struct KaroZone{
  KaroWork* work;

  KaroToolStatus* toolStatus;
  KaroModalInfo* modalInfo;

  NAPos center;          // In Haka coordinates
  NAPos cursorMouse;     // In Haka coordinates
  NAPos mouseDelta;
  NAPos cursorText;      // In Haka coordinates
  NARect cursorCover;
  KaroElement* hoverElem;
  KaroElement* firstElem;

  NAPos firstPos;      // the first action pos
  NAPos prevPos;       // the previously used potentially altered action pos.
  NAPos curPos;        // the unaltered action pos.
  NAPos lastPos;       // the potentially altered action pos.
  
  double zoom;
  double uiScale;
  uint32 flags;

  KaroWindowController* con;
};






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
