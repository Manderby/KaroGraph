
#include "NAApp/NAPreferences.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroCommand.h"
#include "../../Application/KaroPreferences.h"
#include "../../Application/KaroTranslator.h"
#include "../../Presentation/KaroUIManager.h"
#include "../KaroCanvas.h"
#include "../KaroDocument.h"



typedef struct KaroSetCanvasCmd KaroSetCanvasCmd;
struct KaroSetCanvasCmd{
  KaroCommand command;
  KaroDocument* doc;
  KaroCanvas* canvas;
};
void karo_DestructSetCanvasCmd(KaroSetCanvasCmd* cmd);
void karoExecuteSetCanvasCmd(KaroCommand* command, CommandRun run);
NA_RUNTIME_TYPE(KaroSetCanvasCmd, karo_DestructSetCanvasCmd, NA_FALSE);



KaroCommand* karoNewSetCanvasCmd(KaroDocument* doc, KaroCanvas* canvas) {
  KaroSetCanvasCmd* cmd = naNew(KaroSetCanvasCmd);
  karoInitCommand(&cmd->command, karoExecuteSetCanvasCmd, KaroButtonCanvasToolTip);
  
  cmd->doc = doc;
  cmd->canvas = canvas;
  return &cmd->command;
}



void karo_DestructSetCanvasCmd(KaroSetCanvasCmd* cmd) {
  if(cmd->canvas) {naDelete(cmd->canvas);}
  karoClearCommand(&cmd->command);
}



void karoExecuteSetCanvasCmd(KaroCommand* command, CommandRun run) {
  NA_UNUSED(run);
  KaroSetCanvasCmd* cmd = (KaroSetCanvasCmd*)command;

  cmd->canvas = karoReplaceDocumentCanvas(cmd->doc, cmd->canvas);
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
