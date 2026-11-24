
#ifndef KARO_WINDOW_CONTROLLER_INCLUDED
#define KARO_WINDOW_CONTROLLER_INCLUDED

#include "../Application/KaroCommon.h"

KARO_PROTOTYPE(KaroZone);
KARO_PROTOTYPE(NAScreen);



typedef struct KaroWindowController KaroWindowController;



KARO_API KaroWindowController* karoAllocWindowController(
  KaroZone* zone,
  const NAUTF8Char* baseName,
  NARect rect);
KARO_API void karoDeallocWindowController(KaroWindowController* con);

KARO_API void karoUpdateWindowController(KaroWindowController* con);

KARO_API NARect karoGetWindowControllerRect(KaroWindowController* con);
KARO_API double karoGetWindowControllerResolutionScale(KaroWindowController* con);

// Puts the window topmost and activates it as a key window.
KARO_API void karoAscendWindowControllerWindow(const KaroWindowController* con);

KARO_API void karoSetWindowControllerRect(KaroWindowController* con, NARect rect);

KARO_API void karoMarkWindowControllerChanged(
  KaroWindowController* con,
  NABool changed);
  
  

#endif // KARO_WINDOW_CONTROLLER_INCLUDED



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
