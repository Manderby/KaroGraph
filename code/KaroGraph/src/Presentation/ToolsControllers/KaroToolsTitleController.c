
#include "KaroToolsTitleController.h"

#include "NAApp/NAApp.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroPreferences.h"
#include "../../Business/Zone/KaroZone.h"
#include "../../Data/Assets/KaroAsset.h"
#include "../KaroUIManager.h"
#include "../KaroUIMetrics.h"



struct KaroToolsTitleController{
  NASpace* space;
  
  NAString* title;
  
  NALabel* titleLabel;
  NAButton* backButton;
};



void karo_PressToolsTitleButton(NAReaction reaction) {
  KaroToolsTitleController* con = reaction.controller;
  KaroZone* zone = karoGetActiveZoneMutable();
  if(!zone) {return;}

  if (reaction.uiElement == con->backButton) {
    karoSetZoneInteractionStatus(zone, KARO_INTERACTION_STATUS_EXPANDED);
  }
}



KARO_DEF KaroToolsTitleController* karoAllocToolsTitleController() {
  KaroToolsTitleController* con = naAlloc(KaroToolsTitleController);

  KaroUIMetrics uiMetrics = karoGetUIMetrics(karoGetPrefsToolsSize());

  con->space = naNewSpace();
  naSetUIElementRect(con->space, naMakeRectS(0., 0., (double)uiMetrics.toolsWidth, (double)uiMetrics.barHeight));
  naSetSpaceAlternateBackground(con->space, NA_TRUE);

  con->title = naNewString();
  con->titleLabel = naNewLabel(NA_NULL);
  NAFont* titleFont = naCreateFontWithPreset(NA_FONT_KIND_TITLE, NA_FONT_SIZE_DEFAULT);
  naSetLabelFont(con->titleLabel, titleFont);
  naRelease(titleFont);
  naSetLabelTextAlignment(con->titleLabel, NA_ALIGNMENT_CENTER);
  naSetLabelSelectable(con->titleLabel, NA_FALSE);

  con->backButton = naNewImagePushButton(
    NA_NULL);
  naAddSpaceChildWithSize(
    con->space,
    con->backButton,
    naMakePos(5, 5),
    uiMetrics.buttonSize);
  naAddUIReaction(con->backButton, NA_UI_COMMAND_PRESSED, karo_PressToolsTitleButton, con);

  naAddSpaceChildWithSize(
    con->space,
    con->titleLabel,
    naMakePos((double)(uiMetrics.toolsWidth / 2 - 100), 12),
    naMakeInlineSize(200.));

  return con;
}



KARO_DEF void karoDeallocToolsTitleController(KaroToolsTitleController* con) {
  naDelete(con->title);
  naDelete(con->space);
  naFree(con);
}



KARO_DEF void karoUpdateToolsTitleController(KaroToolsTitleController* con, const NAUTF8Char* title) {
  NA_UNUSED(con);
  if(title) {
    naDelete(con->title);
    con->title = naNewStringWithFormat("%s", title);
  }
  naSetLabelText(con->titleLabel, naGetStringUTF8Pointer(con->title));
}



KARO_DEF void karoRebuildToolsTitleControllerAppearance(KaroToolsTitleController* con) {
  naSetButtonImage(con->backButton, karoGetToolImageSet(KARO_TOOL_ASSET_BACK, NA_FALSE));
}



KARO_DEF NASpace* karoGetToolsTitleControllerSpace(KaroToolsTitleController* con) {
  return con->space;
}
