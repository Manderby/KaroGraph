
#ifndef KARO_COLOR_INCLUDED
#define KARO_COLOR_INCLUDED

#include "../Application/KaroCommon.h"
#include "KaroColorIds.h"

KARO_PROTOTYPE(NAString);



// Color startup and shutdown.
KARO_API void karoStartupColors();
KARO_API void karoShutdownColors(void);

// Simple color getters.
KARO_API const uint8*      karoGetColorRGBAUInt8(KaroColorId colorId);
KARO_API const uint8*      karoGetColorCMYKUInt8(KaroColorId colorId);
KARO_API const float*      karoGetColorRGBA(KaroColorId colorId);
KARO_API const float*      karoGetColorCMYK(KaroColorId colorId);
KARO_API const NAUTF8Char* karoGetColorName(KaroColorId colorId);

// Converts a color value to a string and back. Uses 0-49 or fg for foreground
// or no for transparent.
KARO_API NAUTF8Char* karoNewStringWithColor(KaroColorId colorId);
KARO_API KaroColorId karoParseColor(NAString* token);



#endif // KARO_COLOR_INCLUDED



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
