
#ifndef KARO_UI_IMAGE_INCLUDED
#define KARO_UI_IMAGE_INCLUDED

#include "NAApp/NAApp.h"

#include "../Application/KaroCommon.h"
#include "KaroColorIds.h"

KARO_PROTOTYPE(NAImage);
KARO_PROTOTYPE(NAImageSet);


KARO_API NAImageSet* karoCreateImageSetWithUnhoveredButtonImage(const NAImage* image, KaroToolsSize toolsSize);

KARO_API NAImageSet* karoCreateImageSetWithButtonImage(const NAImage* image, KaroToolsSize toolsSize);
KARO_API NAImageSet* karoCreateImageSetWithSelectedButtonImage(const NAImage* image, KaroToolsSize toolsSize);

KARO_API NAImageSet* karoCreateImageSetWithSymbolImage(const NAImage* buttonImage, KaroToolsSize toolsSize);
KARO_API NAImageSet* karoCreateImageSetWithSelectedSymbolImage(const NAImage* buttonImage, KaroToolsSize toolsSize);

KARO_API NAImageSet* karoCreateImageSetWithColor(KaroColorId color, KaroToolsSize toolsSize);
KARO_API NAImageSet* karoCreateImageSetWithSelectedColor(KaroColorId color, KaroToolsSize toolsSize);



#endif // KARO_UI_IMAGE_INCLUDED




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
