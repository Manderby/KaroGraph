
#include "NAApp/NAApp.h"
#include "NAUtility/NAFile.h"

#include "KaroApplication.h"




#if NA_OS == NA_OS_WINDOWS

int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nShowCmd){
  NA_UNUSED(hInstance);
  NA_UNUSED(hPrevInstance);
  NA_UNUSED(lpCmdLine);
  NA_UNUSED(nShowCmd);

#else

int main(int argc, char *argv[]) {
  NA_UNUSED(argc);
  NA_UNUSED(argv);

#endif

  #if NA_OS == NA_OS_MAC_OS_X
    naInstanciateNSApplication(KaroNSApplication);
  #endif

  naOpenConsoleWindow();

//  NAUTF8Char* cwdBuf = naAllocCwd(NA_NULL, 0);
//  printf("Working Directory:\n%s\n", cwdBuf);
//  naFree(cwdBuf);

  naStartApplication(
    karoPreStartupApplication,
    karoPostStartupApplication,
    karoShutdownApplication,
    NA_NULL);

  return 0;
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
