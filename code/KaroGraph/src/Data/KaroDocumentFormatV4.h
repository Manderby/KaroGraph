
#ifndef KARO_DOCUMENT_FORMAT_V4_INCLUDED
#define KARO_DOCUMENT_FORMAT_V4_INCLUDED



KARO_PROTOTYPE(NABufferIterator);
KARO_PROTOTYPE(KaroDocument);
KARO_PROTOTYPE(KaroSubLayer);

KARO_API void karoReadDocV4FromBuffer(KaroDocument* doc, NABufferIterator* iter, int64 docFormatVersion, NAList* errorList);
KARO_API void karoCreateSerializedDocument_v4(const KaroDocument* doc, NABufferIterator* iter);

KARO_API void karoSerializeSubLayer(const KaroSubLayer* subLayer, NABufferIterator* iter);
KARO_API void karoDeserializeSubLayer(KaroSubLayer* subLayer, NABufferIterator* iter, int64 dataChunkSize, NABool rightHandedCoordSys, int64 docFormatVersion, NAList* errorList);



#endif // KARO_DOCUMENT_FORMAT_V4_INCLUDED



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
