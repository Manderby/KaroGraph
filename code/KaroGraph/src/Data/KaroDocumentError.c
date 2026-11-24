
#include "NAUtility/NAMemory.h"
#include "KaroDocumentError.h"



struct KaroDocumentError{
  size_t lineNum;
  KaroDocumentErrorMessage msg;
  NAString* arg;
  NABool fatal;
};



KARO_DEF KaroDocumentError* karoAllocDocumentError(size_t lineNum, KaroDocumentErrorMessage msg, NAString* arg, NABool fatal) {
  KaroDocumentError* error = naAlloc(KaroDocumentError);
  error->lineNum = lineNum;
  error->msg = msg;
  error->arg = arg;
  error->fatal = fatal;
  return error;
}



KARO_DEF void naDeallocDocumentError(KaroDocumentError* error) {
  if(error->arg) {
    naDelete(error->arg);
  }
  naFree(error);
}



KARO_DEF size_t karoGetDocumentErrorLineNum(const KaroDocumentError* error) {
  return error->lineNum;
}
KARO_DEF KaroDocumentErrorMessage karoGetDocumentErrorMessage(const KaroDocumentError* error) {
  return error->msg;
}
KARO_DEF NAString* karoGetDocumentErrorArgument(const KaroDocumentError* error) {
  return error->arg;
}
KARO_DEF NABool karoIsDocumentErrorFatal(const KaroDocumentError* error) {
  return error->fatal;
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
