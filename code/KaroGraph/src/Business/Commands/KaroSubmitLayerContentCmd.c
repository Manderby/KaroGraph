
#include "NAUtility/NANotifier.h"

#include "../../Application/KaroCommand.h"
#include "../../Application/KaroTranslator.h"
#include "../KaroLayer.h"
#include "../KaroSubLayer.h"
#include "../KaroWork.h"



typedef struct KaroSubmitLayerContentCmd KaroSubmitLayerContentCmd;
struct KaroSubmitLayerContentCmd{
  KaroCommand command;
  KaroWork* work;
  KaroLayer* layer;
  KaroSubLayer* minus;
  KaroSubLayer* plus;
};
void karo_DestructSubmitLayerContentCmd(KaroSubmitLayerContentCmd* cmd);
void karoExecuteSubmitLayerContentCmd(KaroCommand* command, CommandRun run);
NA_RUNTIME_TYPE(KaroSubmitLayerContentCmd, karo_DestructSubmitLayerContentCmd, NA_FALSE);



KaroCommand* karoNewSubmitLayerContentCmd(KaroWork* work, KaroLayer* layer) {
  KaroSubmitLayerContentCmd* cmd = naNew(KaroSubmitLayerContentCmd);
  karoInitCommand(&cmd->command, karoExecuteSubmitLayerContentCmd, KaroTranslationIDNull);

  cmd->work = work;
  cmd->layer = naRetain(layer);
  cmd->minus = NA_NULL;
  cmd->plus = NA_NULL;
  return &cmd->command;
}



void karo_DestructSubmitLayerContentCmd(KaroSubmitLayerContentCmd* cmd) {
  naRelease(cmd->layer);
  if(cmd->minus) {naRelease(cmd->minus);}
  if(cmd->plus) {naRelease(cmd->plus);}
  karoClearCommand(&cmd->command);
}



void karoExecuteSubmitLayerContentCmd(KaroCommand* command, CommandRun run) {
  KaroSubmitLayerContentCmd* cmd = (KaroSubmitLayerContentCmd*)command;

  if(run == CommandDo) {
    cmd->minus = naRetain(karoGetLayerMinus(cmd->layer));
    cmd->plus = naRetain(karoGetLayerPlus(cmd->layer));
  }else{
    karoSetLayerMinus(cmd->layer, cmd->minus);
    karoSetLayerPlus(cmd->layer, cmd->plus, naMakePos(0., 0.));
  }

  karoCommitLayerChanges(cmd->layer);
  
  naPublish(
    cmd->work,
    karoGetWorkTopic(),
    contentChanged,
    NA_NULL);
  
  KaroSubLayer* swap;
  swap = cmd->minus;
  cmd->minus = cmd->plus;
  cmd->plus = swap;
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
