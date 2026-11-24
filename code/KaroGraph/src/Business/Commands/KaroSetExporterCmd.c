
#include "NAApp/NAPreferences.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroCommand.h"
#include "../../Application/KaroPreferences.h"
#include "../../Application/KaroTranslator.h"
#include "../../Presentation/KaroUIManager.h"
#include "../KaroDocument.h"
#include "../KaroExporter.h"



typedef struct KaroSetExporterCmd KaroSetExporterCmd;
struct KaroSetExporterCmd{
  KaroCommand command;
  KaroDocument* doc;
  KaroExporter* exporter;
};
void karo_DestructSetExporterCmd(KaroSetExporterCmd* cmd);
void karoExecuteSetExporterCmd(KaroCommand* command, CommandRun run);
NA_RUNTIME_TYPE(KaroSetExporterCmd, karo_DestructSetExporterCmd, NA_FALSE);



KaroCommand* karoNewSetExporterCmd(KaroDocument* doc, KaroExporter* exporter) {
  KaroSetExporterCmd* cmd = naNew(KaroSetExporterCmd);
  karoInitCommand(&cmd->command, karoExecuteSetExporterCmd, KaroExportTitle);
  
  cmd->doc = doc;
  cmd->exporter = exporter;
  return &cmd->command;
}



void karo_DestructSetExporterCmd(KaroSetExporterCmd* cmd) {
  if(cmd->exporter) {naDelete(cmd->exporter);}
  karoClearCommand(&cmd->command);
}



void karoExecuteSetExporterCmd(KaroCommand* command, CommandRun run) {
  NA_UNUSED(run);
  KaroSetExporterCmd* cmd = (KaroSetExporterCmd*)command;
  
  // The old exporter are returned.
  cmd->exporter = karoReplaceDocumentExporter(cmd->doc, cmd->exporter);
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
