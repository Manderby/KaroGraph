
#ifndef KARO_DOCUMENT_ERROR_INCLUDED
#define KARO_DOCUMENT_ERROR_INCLUDED

#include "../Application/KaroCommon.h"

KARO_PROTOTYPE(NAString);



typedef enum{
  // General errors
  KARO_DOCERROR_INVALID_KARO_DOC = 0,
  KARO_DOCERROR_INVALID_ENCODING,
  KARO_DOCERROR_NEWER_VERSION,
  
  // V4
  KARO_DOCERROR_EXPECTED_TOKEN,
  KARO_DOCERROR_UNKNOWN_GROUP,
  KARO_DOCERROR_NO_MORE_DATA,
  KARO_DOCERROR_WRONG_END,
  KARO_DOCERROR_UNEXPECTED_KEY,
  
  // V3 V2
  KARO_DOCERROR_UNREAD_CONTENTS,
  
  // V2 V1
  KARO_DOCERROR_NO_PAGE_TABLE,
  KARO_DOCERROR_NO_PAGES_FOUND,
  KARO_DOCERROR_VERSION_ONLY_1ST_PAGE_READ,
  KARO_DOCERROR_INVALID_PAGE_SIZE,
  KARO_DOCERROR_PAGESIZE_MUST_BE_LESS_127,
  KARO_DOCERROR_INVALID_BLOCK_COUNT,
  KARO_DOCERROR_ONLY_SINGLE_BLOCK_READ,
  KARO_DOCERROR_INVALID_BLOCK_OFFSET,
  KARO_DOCERROR_INVALID_BLOCK_SIZE,
  KARO_DOCERROR_ERASED_INVALID_CONTENTS,
  KARO_DOCERROR_NO_DATA,
  
  KARO_DOCERROR_COUNT
} KaroDocumentErrorMessage;



typedef struct KaroDocumentError KaroDocumentError;

KARO_API KaroDocumentError* karoAllocDocumentError(size_t lineNum, KaroDocumentErrorMessage msg, NAString* arg, NABool fatal);
KARO_API void naDeallocDocumentError(KaroDocumentError* error);

KARO_API size_t karoGetDocumentErrorLineNum(const KaroDocumentError* error);
KARO_API KaroDocumentErrorMessage karoGetDocumentErrorMessage(const KaroDocumentError* error);
KARO_API NAString* karoGetDocumentErrorArgument(const KaroDocumentError* error);
KARO_API NABool karoIsDocumentErrorFatal(const KaroDocumentError* error);



#endif // KARO_DOCUMENT_ERROR_INCLUDED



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
