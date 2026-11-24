
#include "NAUtility/NANotifier.h"

#include "../../Application/KaroCommand.h"
#include "../../Application/KaroTranslator.h"
#include "../KaroDocument.h"
#include "../KaroSymbolData.h"
#include "../KaroWork.h"



typedef struct KaroSetSymbolDataCmd KaroSetSymbolDataCmd;
struct KaroSetSymbolDataCmd{
  KaroCommand command;
  KaroWork* work;
  KaroSymbolId symbolId;
  KaroSymbolData* symbolData;
};
void karo_DestructSetSymbolDataCmd(KaroSetSymbolDataCmd* cmd);
void karoExecuteSetSymbolDataCmd(KaroCommand* command, CommandRun run);
NA_RUNTIME_TYPE(KaroSetSymbolDataCmd, karo_DestructSetSymbolDataCmd, NA_FALSE);



KaroCommand* karoNewSetSymbolDataCmd(KaroWork* work, KaroSymbolId symbolId, KaroSymbolData* symbolData) {
  KaroSetSymbolDataCmd* cmd = naNew(KaroSetSymbolDataCmd);
  karoInitCommand(&cmd->command, karoExecuteSetSymbolDataCmd, KaroButtonSymbolEditorToolTip);
  
  cmd->work = work;
  cmd->symbolId = symbolId;
  cmd->symbolData = symbolData;
  return &cmd->command;
}



void karo_DestructSetSymbolDataCmd(KaroSetSymbolDataCmd* cmd) {
  if(cmd->symbolData) {naDelete(cmd->symbolData);}
  karoClearCommand(&cmd->command);
}



void karoExecuteSetSymbolDataCmd(KaroCommand* command, CommandRun run) {
  NA_UNUSED(run);
  KaroSetSymbolDataCmd* cmd = (KaroSetSymbolDataCmd*)command;

  KaroDocument* doc = karoGetWorkDocumentMutable(cmd->work);

  cmd->symbolData = karoReplaceDocumentSymbolData(
    doc,
    cmd->symbolId,
    cmd->symbolData);
    
  karoUpdateWorkSymbolImage(cmd->work, cmd->symbolId);

  naPublish(doc, karoGetDocumentTopic(), symbolChanged, NA_NULL);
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
