
#include "KaroCommand.h"



typedef struct KaroMacroCmd KaroMacroCmd;
struct KaroMacroCmd{
  KaroCommand command;
};
void karo_DestructMacroCmd(KaroMacroCmd* cmd);
void karoExecuteSubCommands(KaroCommand* command, CommandRun run);
NA_RUNTIME_TYPE(KaroMacroCmd, karo_DestructMacroCmd, NA_FALSE);



KaroCommand* karoNewMacroCmd() {
  KaroMacroCmd* cmd = naNew(KaroMacroCmd);
  karoInitCommand(&cmd->command, karoExecuteSubCommands, KaroTranslationIDNull);

  return &cmd->command;
}



void karo_DestructMacroCmd(KaroMacroCmd* cmd) {
  karoClearCommand(&cmd->command);
}



void karoExecuteSubCommands(KaroCommand* command, CommandRun run) {
  KaroMacroCmd* cmd = (KaroMacroCmd*)command;

  NAListIterator iter = naMakeListMutator(&cmd->command.subCommands);

  if(run != CommandUndo) {
    // Iterate forward through the list of subcommands.
    while(naIterateList(&iter)) {
      KaroCommand* subCommand = naGetListCurMutable(&iter);
      subCommand->executeCallback(subCommand, run);
    }
  }else{
    // Iterate backwards through the list of subcommands.
    while(naIterateListBack(&iter)) {
      KaroCommand* subCommand = naGetListCurMutable(&iter);
      subCommand->executeCallback(subCommand, run);
    }
  }

  naClearListIterator(&iter);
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
