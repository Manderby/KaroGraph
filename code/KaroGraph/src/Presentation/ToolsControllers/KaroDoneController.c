
#include "KaroDoneController.h"

#include "NAApp/NAApp.h"
#include "NAUtility/NAMemory.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroTranslator.h"
#include "../../Business/Zone/KaroZone.h"
#include "../KaroUIManager.h"
#include "../KaroUIMetrics.h"
#include "KaroToolsController.h"



struct KaroDoneController{
  NASpace* space;
  
  NAButton* doneButton;
};


void karo_PressDoneButton(NAReaction reaction) {
  NA_UNUSED(reaction);
  karoPressToolsDoneButton();
}



KARO_DEF KaroDoneController* karoAllocDoneController() {
  KaroDoneController* con = naAlloc(KaroDoneController);

  KaroUIMetrics uiMetrics = karoGetUIMetrics();

  con->space = naNewSpace(naMakeSize((double)uiMetrics.toolsWidth, (double)uiMetrics.barHeight));
  
  con->doneButton = naNewTextPushButton(karoTranslate(KaroButtonDone), 100);

  naAddSpaceChild(con->space, con->doneButton, naMakePos(214, 6));
  naAddUIReaction(con->doneButton, NA_UI_COMMAND_PRESSED, karo_PressDoneButton, con);

  return con;
}



KARO_DEF void karoDeallocDoneController(KaroDoneController* con) {
  naDelete(con->space);
  naFree(con);
}



KARO_DEF void karoUpdateDoneController(KaroDoneController* con) {
  NA_UNUSED(con);
  naSetButtonAbort(con->doneButton, karo_PressDoneButton, con);
}



KARO_DEF NASpace* karoGetDoneControllerSpace(KaroDoneController* con) {
  return con->space;
}
