
#ifndef KARO_COMMAND_INCLUDED
#define KARO_COMMAND_INCLUDED

#include "KaroCommon.h"

#include "KaroTranslator.h"

#include "NAStruct/NAList.h"
#include "NAUtility/NAMemory.h"

KARO_PROTOTYPE(KaroCanvas);
KARO_PROTOTYPE(KaroDocument);
KARO_PROTOTYPE(KaroExporter);
KARO_PROTOTYPE(KaroLayer);
KARO_PROTOTYPE(KaroSymbol);
KARO_PROTOTYPE(KaroSymbolData);
KARO_PROTOTYPE(KaroWork);



typedef enum{
  CommandDo,
  CommandUndo,
  CommandRedo
} CommandRun;



typedef struct KaroCommand KaroCommand;
typedef void (*karoCommandExecuteCallback)(KaroCommand* command, CommandRun run);
struct KaroCommand{
  karoCommandExecuteCallback executeCallback;
  KaroTranslationID translationID;
  NAList subCommands;
};


void karoInitCommand(KaroCommand* command, karoCommandExecuteCallback executeCallback, KaroTranslationID translationID);
void karoClearCommand(KaroCommand* command);
void karoAddSubCommand(KaroCommand* command, KaroCommand* subCommand);

KaroCommand* karoNewMacroCmd(void);

KaroCommand* karoNewSetCanvasCmd(KaroDocument* doc, KaroCanvas* canvas);
KaroCommand* karoNewSetExporterCmd(KaroDocument* doc, KaroExporter* exporter);
KaroCommand* karoNewSetSymbolDataCmd(KaroWork* work, KaroSymbolId symbolId, KaroSymbolData* symbolData);
KaroCommand* karoNewSubmitLayerContentCmd(KaroWork* work, KaroLayer* layer);

#endif // KARO_COMMAND_INCLUDED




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
