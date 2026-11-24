
#include "KaroQuickToolsController.h"

#include "NAApp/NAApp.h"
#include "NAUtility/NADateTime.h"
#include "NAUtility/NANotifier.h"
#include "NAApp/NAPreferences.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroModalInfo.h"
#include "../../Application/KaroPreferences.h"
#include "../../Application/KaroTranslator.h"
#include "../../Business/Zone/KaroTextCursor.h"
#include "../../Business/Zone/KaroZone.h"
#include "../../Business/KaroCanvas.h"
#include "../../Business/KaroDocument.h"
#include "../../Business/KaroSymbolData.h"
#include "../../Business/KaroToolStatus.h"
#include "../../Business/KaroWork.h"
#include "../../Data/Assets/KaroAsset.h"
#include "../KaroColor.h"
#include "../KaroUIManager.h"
#include "../KaroUIMetrics.h"
#include "KaroToolsController.h"



#define KARO_TOOLTIP_TIMEOUT .5



struct KaroQuickToolsController{
  NADateTime clearTimeout;

  KaroZone* zone;

  NASpace* space;
  
  NALabel* text1Label;
  NALabel* text2Label;

  NAButton* expandButton;

  NAButton* quick1Button;
  NAButton* quick2Button;
  NAButton* quick3Button;
  NAButton* quick4Button;
  NAButton* quick5Button;
  NALabel* toolLabel;
  
  NAButton* quick6Button;
  NAButton* quick7Button;
  NAButton* quick8Button;
  NAButton* quick9Button;
  NAButton* quick0Button;
};



KARO_HDEF void karo_UpdateQuickToolsControllerWithMessage(NAMessage message) {
  karoUpdateQuickToolsController(message.reciever);
}



void karo_SetExpandTip(NAReaction reaction) {
  KaroQuickToolsController* con = reaction.controller;
  
  if(!con->zone)
    return;
  if(!karoGetPrefsToolTipsVisible())
    return;

  const KaroModalInfo* modalInfo = karoGetZoneModalInfo(con->zone);
  const NAUTF8Char* text = NA_NULL;

  if(reaction.uiElement == con->expandButton) {
    if(karoGetModalInfoInteractionStatus(modalInfo) == KARO_INTERACTION_STATUS_CONDENSED) {
      text = karoTranslate(KaroButtonExpandToolTip);
    }else{
      text = karoTranslate(KaroButtonCompactToolTip);
    }
  }
    
  if(text) {
    karoSetStatusStrings(text, NA_NULL);
  }
}

void karo_UnsetExpandTip(NAReaction reaction) {
  NA_UNUSED(reaction);
  karoClearStatusStrings();
}


void karo_SetToolTip(NAReaction reaction) {
  KaroQuickToolsController* con = reaction.controller;
  
  if(!con->zone) 
    return;
  if(!karoGetPrefsToolTipsVisible())
    return;

  KaroTool tool = karoGetZoneTool(con->zone);
  KaroToolStatus* toolStatus = karoGetZoneToolStatus(con->zone);
  NAUTF8Char* toolTipString = NA_NULL;
  const KaroWork* work = karoGetZoneWorkConst(con->zone);
  const KaroDocument* doc = karoGetWorkDocumentConst(work);

  const NAUTF8Char* plainToolTip = "%s";
  const NAUTF8Char* quickButtonToolTip1 = karoTranslate(KaroQuickButtonToolTip1);
  const NAUTF8Char* quickButtonToolTip2 = karoTranslate(KaroQuickButtonToolTip2);
  const NAUTF8Char* quickButtonToolTip3 = karoTranslate(KaroQuickButtonToolTip3);
  const NAUTF8Char* quickButtonToolTip4 = karoTranslate(KaroQuickButtonToolTip4);
  const NAUTF8Char* quickButtonToolTip5 = karoTranslate(KaroQuickButtonToolTip5);

  switch(tool) {
  case KARO_TOOL_ARROW:
    if(reaction.uiElement == con->quick1Button) {
      toolTipString = naAllocSprintf(NA_TRUE, plainToolTip, karoTranslate(KaroArrowHead1ToolTip));
    }else if(reaction.uiElement == con->quick2Button) {
      toolTipString = naAllocSprintf(NA_TRUE, plainToolTip, karoTranslate(KaroArrowHead2ToolTip));
    }else if(reaction.uiElement == con->quick3Button) {
      toolTipString = naAllocSprintf(NA_TRUE, plainToolTip, karoTranslate(KaroArrowHead3ToolTip));
    }else if(reaction.uiElement == con->quick4Button) {
      toolTipString = naAllocSprintf(NA_TRUE, plainToolTip, karoTranslate(KaroArrowHead4ToolTip));
    }else if(reaction.uiElement == con->quick5Button) {
      toolTipString = naAllocSprintf(NA_TRUE, plainToolTip, karoTranslate(KaroArrowHead5ToolTip));
    }
    break;

  case KARO_TOOL_DIAMOND:
  case KARO_TOOL_HEXAGON:
  case KARO_TOOL_LINE:
  case KARO_TOOL_PAINT:
  case KARO_TOOL_RECTANGLE:

    if(reaction.uiElement == con->quick1Button) {
      toolTipString = naAllocSprintf(NA_TRUE, quickButtonToolTip1, karoTranslate(KaroLineDottedToolTip));
    }else if(reaction.uiElement == con->quick2Button) {
      toolTipString = naAllocSprintf(NA_TRUE, quickButtonToolTip2, karoTranslate(KaroLineDashedToolTip));
    }else if(reaction.uiElement == con->quick3Button) {
      toolTipString = naAllocSprintf(NA_TRUE, quickButtonToolTip3, karoTranslate(KaroLineWidth1ToolTip));
    }else if(reaction.uiElement == con->quick4Button) {
      toolTipString = naAllocSprintf(NA_TRUE, quickButtonToolTip4, karoTranslate(KaroLineWidth3ToolTip));
    }else if(reaction.uiElement == con->quick5Button) {
      toolTipString = naAllocSprintf(NA_TRUE, quickButtonToolTip5, karoTranslate(KaroLineWidth5ToolTip));
    }
    break;
  
  default:

    if(reaction.uiElement == con->quick1Button) {
      toolTipString = naAllocSprintf(
        NA_TRUE,
        quickButtonToolTip1,
        karoGetSymbolDataName(karoGetDocumentSymbolDataConst(doc, karoGetToolStatusQuickSymbolId(toolStatus, 0))));
    }else if(reaction.uiElement == con->quick2Button) {
      toolTipString = naAllocSprintf(
        NA_TRUE,
        quickButtonToolTip2,
        karoGetSymbolDataName(karoGetDocumentSymbolDataConst(doc, karoGetToolStatusQuickSymbolId(toolStatus, 1))));
    }else if(reaction.uiElement == con->quick3Button) {
      toolTipString = naAllocSprintf(
        NA_TRUE,
        quickButtonToolTip3,
        karoGetSymbolDataName(karoGetDocumentSymbolDataConst(doc, karoGetToolStatusQuickSymbolId(toolStatus, 2))));
    }else if(reaction.uiElement == con->quick4Button) {
      toolTipString = naAllocSprintf(
        NA_TRUE,
        quickButtonToolTip4,
        karoGetSymbolDataName(karoGetDocumentSymbolDataConst(doc, karoGetToolStatusQuickSymbolId(toolStatus, 3))));
    }else if(reaction.uiElement == con->quick5Button) {
      toolTipString = naAllocSprintf(
        NA_TRUE,
        quickButtonToolTip5,
        karoGetSymbolDataName(karoGetDocumentSymbolDataConst(doc, karoGetToolStatusQuickSymbolId(toolStatus, 4))));
    }
    break;
  }
  
  if(toolTipString) {
    karoSetStatusStrings(toolTipString, NA_NULL);
  }
}



void karo_UnsetToolTip(NAReaction reaction) {
  NA_UNUSED(reaction);
  karoClearStatusStrings();
}



void karo_SetColorTip(NAReaction reaction) {
  KaroQuickToolsController* con = reaction.controller;

  if(!con->zone)
    return;
  if(!karoGetPrefsToolTipsVisible())
    return;

  KaroToolStatus* toolStatus = karoGetZoneToolStatus(con->zone);
  const NAUTF8Char* text = NA_NULL;
  NAUTF8Char* toolTipString = NA_NULL;

  const NAUTF8Char* quickButtonToolTip6 = karoTranslate(KaroQuickButtonToolTip6);
  const NAUTF8Char* quickButtonToolTip7 = karoTranslate(KaroQuickButtonToolTip7);
  const NAUTF8Char* quickButtonToolTip8 = karoTranslate(KaroQuickButtonToolTip8);
  const NAUTF8Char* quickButtonToolTip9 = karoTranslate(KaroQuickButtonToolTip9);
  const NAUTF8Char* quickButtonToolTip0 = karoTranslate(KaroQuickButtonToolTip0);

  if(reaction.uiElement == con->quick6Button) {
    text = karoGetColorName(karoGetToolStatusQuickColorId(toolStatus, 0));
    toolTipString = naAllocSprintf(NA_TRUE, quickButtonToolTip6, text);
  }else if(reaction.uiElement == con->quick7Button) {
    text = karoGetColorName(karoGetToolStatusQuickColorId(toolStatus, 1));
    toolTipString = naAllocSprintf(NA_TRUE, quickButtonToolTip7, text);
  }else if(reaction.uiElement == con->quick8Button) {
    text = karoGetColorName(karoGetToolStatusQuickColorId(toolStatus, 2));
    toolTipString = naAllocSprintf(NA_TRUE, quickButtonToolTip8, text);
  }else if(reaction.uiElement == con->quick9Button) {
    text = karoGetColorName(karoGetToolStatusQuickColorId(toolStatus, 3));
    toolTipString = naAllocSprintf(NA_TRUE, quickButtonToolTip9, text);
  }else if(reaction.uiElement == con->quick0Button) {
    text = karoGetColorName(karoGetToolStatusQuickColorId(toolStatus, 4));
    toolTipString = naAllocSprintf(NA_TRUE, quickButtonToolTip0, text);
  }
  
  if(toolTipString) {
    karoSetStatusStrings(toolTipString, NA_NULL);
  }
}



void karo_UnsetColorTip(NAReaction reaction) {
  NA_UNUSED(reaction);
  karoClearStatusStrings();
}


void karo_PressExpand(NAReaction reaction) {
  KaroQuickToolsController* con = reaction.controller;
  if(!con->zone) {return;}

  const KaroModalInfo* modalInfo = karoGetZoneModalInfo(con->zone);
  
  if(con->zone) {
    if(karoGetModalInfoInteractionStatus(modalInfo) == KARO_INTERACTION_STATUS_CONDENSED) {
      karoSetZoneInteractionStatus(con->zone, KARO_INTERACTION_STATUS_EXPANDED);
    }else{
      karoSetZoneInteractionStatus(con->zone, KARO_INTERACTION_STATUS_CONDENSED);
    }
  }
}



void karo_PressTool(NAReaction reaction) {
  KaroQuickToolsController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroTool tool = karoGetZoneTool(con->zone);
  KaroToolStatus* toolStatus = karoGetZoneToolStatus(con->zone);

  switch(tool) {
  case KARO_TOOL_ARROW:

    // These tools change the arrow head
    if      (reaction.uiElement == con->quick1Button)
      {karoSetToolStatusArrowHead(toolStatus, KARO_ARROW_HEAD_FILLED_STUMP);}
    else if (reaction.uiElement == con->quick2Button)
      {karoSetToolStatusArrowHead(toolStatus, KARO_ARROW_HEAD_FILLED_POINTY);}
    else if (reaction.uiElement == con->quick3Button)
      {karoSetToolStatusArrowHead(toolStatus, KARO_ARROW_HEAD_FILLED_SPEAR);}
    else if (reaction.uiElement == con->quick4Button)
      {karoSetToolStatusArrowHead(toolStatus, KARO_ARROW_HEAD_LINE_POINTY);}
    else if (reaction.uiElement == con->quick5Button)
      {karoSetToolStatusArrowHead(toolStatus, KARO_ARROW_HEAD_LINE_STUMP);}
    break;

  case KARO_TOOL_DIAMOND:
  case KARO_TOOL_HEXAGON:
  case KARO_TOOL_LINE:
  case KARO_TOOL_PAINT:
  case KARO_TOOL_RECTANGLE:

    // These tools change the line thickness
    if      (reaction.uiElement == con->quick1Button)
      {karoSetToolStatusLineThickness(toolStatus, KARO_LINE_THICKNESS_DOTTED);}
    else if (reaction.uiElement == con->quick2Button)
      {karoSetToolStatusLineThickness(toolStatus, KARO_LINE_THICKNESS_DASHED);}
    else if (reaction.uiElement == con->quick3Button)
      {karoSetToolStatusLineThickness(toolStatus, KARO_LINE_THICKNESS_1);}
    else if (reaction.uiElement == con->quick4Button)
      {karoSetToolStatusLineThickness(toolStatus, KARO_LINE_THICKNESS_3);}
    else if (reaction.uiElement == con->quick5Button)
      {karoSetToolStatusLineThickness(toolStatus, KARO_LINE_THICKNESS_5);}
    break;

  default:
    if      (reaction.uiElement == con->quick1Button)
      {karoSetToolStatusQuickSymbolIndex(toolStatus, 0);}
    else if (reaction.uiElement == con->quick2Button)
      {karoSetToolStatusQuickSymbolIndex(toolStatus, 1);}
    else if (reaction.uiElement == con->quick3Button)
      {karoSetToolStatusQuickSymbolIndex(toolStatus, 2);}
    else if (reaction.uiElement == con->quick4Button)
      {karoSetToolStatusQuickSymbolIndex(toolStatus, 3);}
    else if (reaction.uiElement == con->quick5Button)
      {karoSetToolStatusQuickSymbolIndex(toolStatus, 4);}
    karoSetToolStatusTool(toolStatus, KARO_TOOL_DRAW);
    break;
  }
}



void karo_PressColor(NAReaction reaction) {
  KaroQuickToolsController* con = reaction.controller;
  if(!con->zone) {return;}

  KaroToolStatus* toolStatus = karoGetZoneToolStatus(con->zone);

  if      (reaction.uiElement == con->quick6Button)  {karoSetToolStatusQuickColorIndex(toolStatus, 0);}
  else if (reaction.uiElement == con->quick7Button)  {karoSetToolStatusQuickColorIndex(toolStatus, 1);}
  else if (reaction.uiElement == con->quick8Button)  {karoSetToolStatusQuickColorIndex(toolStatus, 2);}
  else if (reaction.uiElement == con->quick9Button)  {karoSetToolStatusQuickColorIndex(toolStatus, 3);}
  else if (reaction.uiElement == con->quick0Button)  {karoSetToolStatusQuickColorIndex(toolStatus, 4);}
}



KARO_DEF void karo_AddQuickButton(KaroQuickToolsController* con, NAButton* button, NAReactionCallback pressCallback, NAReactionCallback setToolTipCallback, NAReactionCallback unsetToolTipCallback) {
  naAddSpaceChild(
    con->space,
    button,
    naMakePos(0, 0),
    naMakeUnchangedSize());
  naAddUIReaction(button, NA_UI_COMMAND_PRESSED, pressCallback, con);
  naAddUIReaction(button, NA_UI_COMMAND_MOUSE_ENTERED, setToolTipCallback, con);
  naAddUIReaction(button, NA_UI_COMMAND_MOUSE_EXITED, unsetToolTipCallback, con);
}



KARO_HDEF void karo_reshapeQuickToolsControllerUIElements(KaroQuickToolsController* con) {
  KaroUIMetrics uiMetrics = karoGetUIMetrics(karoGetPrefsToolsSize());
  NARect rect;
  rect.size = uiMetrics.buttonSize;
  
  naSetUIElementRect(con->space, naMakeRect(
    naMakePos(0, 0),
    naMakeSize((double)uiMetrics.toolsWidth, (double)uiMetrics.barHeight)));

  rect.pos = naMakePos((double)(uiMetrics.largeMargin + 0 * (uiMetrics.buttonVisualWidth + uiMetrics.buttonMargin)), (double)uiMetrics.largeMargin);
  naSetUIElementRect(con->quick1Button, rect);
  rect.pos = naMakePos((double)(uiMetrics.largeMargin + 1 * (uiMetrics.buttonVisualWidth + uiMetrics.buttonMargin)), (double)uiMetrics.largeMargin);
  naSetUIElementRect(con->quick2Button, rect);
  rect.pos = naMakePos((double)(uiMetrics.largeMargin + 2 * (uiMetrics.buttonVisualWidth + uiMetrics.buttonMargin)), (double)uiMetrics.largeMargin);
  naSetUIElementRect(con->quick3Button, rect);
  rect.pos = naMakePos((double)(uiMetrics.largeMargin + 3 * (uiMetrics.buttonVisualWidth + uiMetrics.buttonMargin)), (double)uiMetrics.largeMargin);
  naSetUIElementRect(con->quick4Button, rect);
  rect.pos = naMakePos((double)(uiMetrics.largeMargin + 4 * (uiMetrics.buttonVisualWidth + uiMetrics.buttonMargin)), (double)uiMetrics.largeMargin);
  naSetUIElementRect(con->quick5Button, rect);

  rect.pos = naMakePos(naFloor((uiMetrics.toolsWidth - uiMetrics.buttonVisualWidth) / 2.), (double)uiMetrics.largeMargin);
  naSetUIElementRect(con->expandButton, rect);
  
  NARect labelRect = naGetUIElementRect(con->text1Label);
  labelRect.size.width = (double)uiMetrics.middleWidth;
  labelRect.pos.x = (double)(uiMetrics.toolsWidth - uiMetrics.middleWidth) * .5;
  labelRect.pos.y = (double)(uiMetrics.largeMargin + uiMetrics.textOffsetLowerButton);
  naSetUIElementRect(con->text1Label, labelRect);
  labelRect.pos.y = (double)(uiMetrics.largeMargin + uiMetrics.textOffsetUpperButton);
  naSetUIElementRect(con->text2Label, labelRect);

  rect.pos = naMakePos((double)(uiMetrics.leftWidth + uiMetrics.middleWidth + uiMetrics.largeMargin + 0 * (uiMetrics.buttonVisualWidth + uiMetrics.buttonMargin)), (double)uiMetrics.largeMargin);
  naSetUIElementRect(con->quick6Button, rect);
  rect.pos = naMakePos((double)(uiMetrics.leftWidth + uiMetrics.middleWidth + uiMetrics.largeMargin + 1 * (uiMetrics.buttonVisualWidth + uiMetrics.buttonMargin)), (double)uiMetrics.largeMargin);
  naSetUIElementRect(con->quick7Button, rect);
  rect.pos = naMakePos((double)(uiMetrics.leftWidth + uiMetrics.middleWidth + uiMetrics.largeMargin + 2 * (uiMetrics.buttonVisualWidth + uiMetrics.buttonMargin)), (double)uiMetrics.largeMargin);
  naSetUIElementRect(con->quick8Button, rect);
  rect.pos = naMakePos((double)(uiMetrics.leftWidth + uiMetrics.middleWidth + uiMetrics.largeMargin + 3 * (uiMetrics.buttonVisualWidth + uiMetrics.buttonMargin)), (double)uiMetrics.largeMargin);
  naSetUIElementRect(con->quick9Button, rect);
  rect.pos = naMakePos((double)(uiMetrics.leftWidth + uiMetrics.middleWidth + uiMetrics.largeMargin + 4 * (uiMetrics.buttonVisualWidth + uiMetrics.buttonMargin)), (double)uiMetrics.largeMargin);
  naSetUIElementRect(con->quick0Button, rect);

  NARect toolsLabelRect = naGetUIElementRect(con->toolLabel);
  toolsLabelRect.size.width = (double)(4 * uiMetrics.buttonVisualWidth + 3 * uiMetrics.buttonMargin);
  toolsLabelRect.pos.x = (double)(uiMetrics.largeMargin + 1 * (uiMetrics.buttonVisualWidth + uiMetrics.buttonMargin));
  toolsLabelRect.pos.y = uiMetrics.largeMargin + uiMetrics.textOffsetCenterButton;
  naSetUIElementRect(con->toolLabel, toolsLabelRect);
}



KARO_DEF KaroQuickToolsController* karoAllocQuickToolsController() {
  KaroQuickToolsController* con = naAlloc(KaroQuickToolsController);
  
  con->zone = NA_NULL;
  con->space = naNewSpace();
  
  con->text1Label = naNewLabel(NA_NULL);
  con->text2Label = naNewLabel(NA_NULL);
  naSetLabelSelectable(con->text1Label, NA_FALSE);
  naSetLabelSelectable(con->text2Label, NA_FALSE);
  naSetLabelTextAlignment(con->text1Label, NA_ALIGNMENT_CENTER);
  naSetLabelTextAlignment(con->text2Label, NA_ALIGNMENT_CENTER);
  NAFont* smallFont = naCreateFontWithPreset(NA_FONT_KIND_SYSTEM, NA_FONT_SIZE_SMALL);
  naSetLabelFont(con->text1Label, smallFont);
  naSetLabelFont(con->text2Label, smallFont);
  naRelease(smallFont);

  con->quick1Button = naNewImageStateButton(NA_NULL, NA_NULL);
  con->quick2Button = naNewImageStateButton(NA_NULL, NA_NULL);
  con->quick3Button = naNewImageStateButton(NA_NULL, NA_NULL);
  con->quick4Button = naNewImageStateButton(NA_NULL, NA_NULL);
  con->quick5Button = naNewImageStateButton(NA_NULL, NA_NULL);
  
  con->expandButton = naNewImageStateButton(
    karoGetToolImageSet(KARO_TOOL_ASSET_EXPAND, NA_FALSE),
    karoGetToolImageSet(KARO_TOOL_ASSET_COMPACT, NA_FALSE));

  con->toolLabel = naNewLabel(NA_NULL);
  naSetLabelSelectable(con->toolLabel, NA_FALSE);
  
  con->quick6Button = naNewImageStateButton(NA_NULL, NA_NULL);
  con->quick7Button = naNewImageStateButton(NA_NULL, NA_NULL);
  con->quick8Button = naNewImageStateButton(NA_NULL, NA_NULL);
  con->quick9Button = naNewImageStateButton(NA_NULL, NA_NULL);
  con->quick0Button = naNewImageStateButton(NA_NULL, NA_NULL);

  naAddSpaceChild(
    con->space,
    con->text1Label,
    naMakePos(0, 0),
    naMakeUnchangedSize());
  naAddSpaceChild(
    con->space,
    con->text2Label,
    naMakePos(0, 0),
    naMakeUnchangedSize());

  karo_AddQuickButton(con, con->quick1Button, karo_PressTool, karo_SetToolTip, karo_UnsetToolTip);
  karo_AddQuickButton(con, con->quick2Button, karo_PressTool, karo_SetToolTip, karo_UnsetToolTip);
  karo_AddQuickButton(con, con->quick3Button, karo_PressTool, karo_SetToolTip, karo_UnsetToolTip);
  karo_AddQuickButton(con, con->quick4Button, karo_PressTool, karo_SetToolTip, karo_UnsetToolTip);
  karo_AddQuickButton(con, con->quick5Button, karo_PressTool, karo_SetToolTip, karo_UnsetToolTip);
  
  naAddSpaceChild(
    con->space,
    con->toolLabel,
    naMakePos(0, 0),
    naMakeUnchangedSize());
  karo_AddQuickButton(con, con->expandButton, karo_PressExpand, karo_SetExpandTip, karo_UnsetExpandTip);

  karo_AddQuickButton(con, con->quick6Button, karo_PressColor, karo_SetColorTip, karo_UnsetColorTip);
  karo_AddQuickButton(con, con->quick7Button, karo_PressColor, karo_SetColorTip, karo_UnsetColorTip);
  karo_AddQuickButton(con, con->quick8Button, karo_PressColor, karo_SetColorTip, karo_UnsetColorTip);
  karo_AddQuickButton(con, con->quick9Button, karo_PressColor, karo_SetColorTip, karo_UnsetColorTip);
  karo_AddQuickButton(con, con->quick0Button, karo_PressColor, karo_SetColorTip, karo_UnsetColorTip);

  return con;
}



KARO_DEF void karoDeallocQuickToolsController(KaroQuickToolsController* con) {
  naDelete(con->space);
  naFree(con);
}



void karo_removeToolTipCallback(void* arg) {
  KaroQuickToolsController* con = (KaroQuickToolsController*)arg;
  NADateTime now = naMakeDateTimeNow();
  double timeDiff = naGetDateTimeDifference(&now, &con->clearTimeout);
  if(timeDiff > KARO_TOOLTIP_TIMEOUT) {
    naSetButtonVisible(con->expandButton, NA_TRUE);
    naSetLabelVisible(con->text1Label, NA_FALSE);
    naSetLabelVisible(con->text2Label, NA_FALSE);
  }
}

KARO_DEF void karoSetQuickToolsControllerStatusStrings(KaroQuickToolsController* con, const NAUTF8Char* string1, const NAUTF8Char* string2) {
  naSetLabelVisible(con->text1Label, string1 != NA_NULL);
  naSetLabelVisible(con->text2Label, string2 != NA_NULL);
  naSetButtonVisible(con->expandButton, string2 == NA_NULL);

  con->clearTimeout = naMakeDateTimeFuture();

  if(string1) {naSetLabelText(con->text1Label, string1);}
  if(string2) {naSetLabelText(con->text2Label, string2);}
}

KARO_DEF void karoFlashQuickToolsControllerStatusStrings(KaroQuickToolsController* con, const NAUTF8Char* string1, const NAUTF8Char* string2) {
  karoSetQuickToolsControllerStatusStrings(con, string1, string2);
  con->clearTimeout = naMakeDateTimeNow();
  naCallApplicationFunctionInSeconds(karo_removeToolTipCallback, con, KARO_TOOLTIP_TIMEOUT);
}

KARO_DEF void karoClearQuickToolsControllerStatusStrings(KaroQuickToolsController* con) {
  con->clearTimeout = naMakeDateTimeNow();
  naCallApplicationFunctionInSeconds(karo_removeToolTipCallback, con, KARO_TOOLTIP_TIMEOUT);
}



KARO_HDEF void setButtonTwoStateImages(
  NAButton* button,
  KaroToolAssetId id)
{
  naSetButtonImage(button, karoGetToolImageSet(id, NA_FALSE));
  naSetButtonImage2(button, karoGetToolImageSet(id, NA_TRUE));
}



KARO_DEF void karoUpdateQuickToolsController(KaroQuickToolsController* con) {
  if(!con->zone || !naGetUIElementParent(con->space))
    return;

  const KaroWork* work = karoGetZoneWorkConst(con->zone);
  KaroTool tool = karoGetZoneTool(con->zone);
  KaroToolStatus* toolStatus = karoGetZoneToolStatus(con->zone);
  const KaroModalInfo* modalInfo = karoGetZoneModalInfo(con->zone);

  naSetButtonState(con->expandButton, karoGetModalInfoInteractionStatus(modalInfo) != KARO_INTERACTION_STATUS_CONDENSED);

  switch(tool) {
    
  case KARO_TOOL_ARROW:
    setButtonTwoStateImages(con->quick1Button, KARO_TOOL_ASSET_ARROW_FILLED_STUMP);
    setButtonTwoStateImages(con->quick2Button, KARO_TOOL_ASSET_ARROW_FILLED_POINTY);
    setButtonTwoStateImages(con->quick3Button, KARO_TOOL_ASSET_ARROW_FILLED_SPEAR);
    setButtonTwoStateImages(con->quick4Button, KARO_TOOL_ASSET_ARROW_LINE_POINTY);
    setButtonTwoStateImages(con->quick5Button, KARO_TOOL_ASSET_ARROW_LINE_STUMP);
    naSetLabelVisible(con->toolLabel, NA_FALSE);
    break;

  case KARO_TOOL_DIAMOND:
    setButtonTwoStateImages(con->quick1Button, KARO_TOOL_ASSET_DIAMOND_DOTTED);
    setButtonTwoStateImages(con->quick2Button, KARO_TOOL_ASSET_DIAMOND_DASHED);
    setButtonTwoStateImages(con->quick3Button, KARO_TOOL_ASSET_DIAMOND_1);
    setButtonTwoStateImages(con->quick4Button, KARO_TOOL_ASSET_DIAMOND_3);
    setButtonTwoStateImages(con->quick5Button, KARO_TOOL_ASSET_DIAMOND_5);
    naSetLabelVisible(con->toolLabel, NA_FALSE);
    break;

  case KARO_TOOL_DRAW:
    naSetButtonImage(con->quick1Button, karoGetWorkSymbolImageSetConst(work, karoGetToolStatusQuickSymbolId(toolStatus, 0)));
    naSetButtonImage2(con->quick1Button, karoGetWorkSymbolImageSetSelectedConst(work, karoGetToolStatusQuickSymbolId(toolStatus, 0)));

    naSetButtonImage(con->quick2Button, karoGetWorkSymbolImageSetConst(work, karoGetToolStatusQuickSymbolId(toolStatus, 1)));
    naSetButtonImage2(con->quick2Button, karoGetWorkSymbolImageSetSelectedConst(work, karoGetToolStatusQuickSymbolId(toolStatus, 1)));

    naSetButtonImage(con->quick3Button, karoGetWorkSymbolImageSetConst(work, karoGetToolStatusQuickSymbolId(toolStatus, 2)));
    naSetButtonImage2(con->quick3Button, karoGetWorkSymbolImageSetSelectedConst(work, karoGetToolStatusQuickSymbolId(toolStatus, 2)));

    naSetButtonImage(con->quick4Button, karoGetWorkSymbolImageSetConst(work, karoGetToolStatusQuickSymbolId(toolStatus, 3)));
    naSetButtonImage2(con->quick4Button, karoGetWorkSymbolImageSetSelectedConst(work, karoGetToolStatusQuickSymbolId(toolStatus, 3)));

    naSetButtonImage(con->quick5Button, karoGetWorkSymbolImageSetConst(work, karoGetToolStatusQuickSymbolId(toolStatus, 4)));
    naSetButtonImage2(con->quick5Button, karoGetWorkSymbolImageSetSelectedConst(work, karoGetToolStatusQuickSymbolId(toolStatus, 4)));

    naSetLabelVisible(con->toolLabel, NA_FALSE);
    break;

  case KARO_TOOL_ERASER:
    naSetButtonImage(con->quick1Button, karoGetToolImageSet(KARO_TOOL_ASSET_ERASER, NA_FALSE));
    naSetButtonImage(con->quick2Button, NA_NULL);
    naSetButtonImage(con->quick3Button, NA_NULL);
    naSetButtonImage(con->quick4Button, NA_NULL);
    naSetButtonImage(con->quick5Button, NA_NULL);
    naSetLabelVisible(con->toolLabel, NA_TRUE);
    naSetLabelText(con->toolLabel, karoTranslate(KaroButtonEraseToolTip));
    break;

  case KARO_TOOL_HAND:
    naSetButtonImage(con->quick1Button, karoGetToolImageSet(KARO_TOOL_ASSET_HAND, NA_FALSE));
    naSetButtonImage(con->quick2Button, NA_NULL);
    naSetButtonImage(con->quick3Button, NA_NULL);
    naSetButtonImage(con->quick4Button, NA_NULL);
    naSetButtonImage(con->quick5Button, NA_NULL);
    naSetLabelVisible(con->toolLabel, NA_TRUE);
    naSetLabelText(con->toolLabel, karoTranslate(KaroButtonHandToolTip));
    break;

  case KARO_TOOL_HEXAGON:
    setButtonTwoStateImages(con->quick1Button, KARO_TOOL_ASSET_HEXAGON_DOTTED);
    setButtonTwoStateImages(con->quick2Button, KARO_TOOL_ASSET_HEXAGON_DASHED);
    setButtonTwoStateImages(con->quick3Button, KARO_TOOL_ASSET_HEXAGON_1);
    setButtonTwoStateImages(con->quick4Button, KARO_TOOL_ASSET_HEXAGON_3);
    setButtonTwoStateImages(con->quick5Button, KARO_TOOL_ASSET_HEXAGON_5);
    naSetLabelVisible(con->toolLabel, NA_FALSE);
    break;

  case KARO_TOOL_LINE:
    setButtonTwoStateImages(con->quick1Button, KARO_TOOL_ASSET_LINE_DOTTED);
    setButtonTwoStateImages(con->quick2Button, KARO_TOOL_ASSET_LINE_DASHED);
    setButtonTwoStateImages(con->quick3Button, KARO_TOOL_ASSET_LINE_1);
    setButtonTwoStateImages(con->quick4Button, KARO_TOOL_ASSET_LINE_3);
    setButtonTwoStateImages(con->quick5Button, KARO_TOOL_ASSET_LINE_5);
    naSetLabelVisible(con->toolLabel, NA_FALSE);
    break;

  case KARO_TOOL_PAINT:
    setButtonTwoStateImages(con->quick1Button, KARO_TOOL_ASSET_LINE_DOTTED);
    setButtonTwoStateImages(con->quick2Button, KARO_TOOL_ASSET_LINE_DASHED);
    setButtonTwoStateImages(con->quick3Button, KARO_TOOL_ASSET_LINE_1);
    setButtonTwoStateImages(con->quick4Button, KARO_TOOL_ASSET_LINE_3);
    setButtonTwoStateImages(con->quick5Button, KARO_TOOL_ASSET_LINE_5);
    naSetLabelVisible(con->toolLabel, NA_FALSE);
    break;

  case KARO_TOOL_RECTANGLE:
    setButtonTwoStateImages(con->quick1Button, KARO_TOOL_ASSET_RECTANGLE_DOTTED);
    setButtonTwoStateImages(con->quick2Button, KARO_TOOL_ASSET_RECTANGLE_DASHED);
    setButtonTwoStateImages(con->quick3Button, KARO_TOOL_ASSET_RECTANGLE_1);
    setButtonTwoStateImages(con->quick4Button, KARO_TOOL_ASSET_RECTANGLE_3);
    setButtonTwoStateImages(con->quick5Button, KARO_TOOL_ASSET_RECTANGLE_5);
    naSetLabelVisible(con->toolLabel, NA_FALSE);
    break;

  case KARO_TOOL_SELECTION:
    naSetButtonImage(con->quick1Button, karoGetToolImageSet(KARO_TOOL_ASSET_SELECT_DRAG, NA_FALSE));
    naSetButtonImage(con->quick2Button, NA_NULL);
    naSetButtonImage(con->quick3Button, NA_NULL);
    naSetButtonImage(con->quick4Button, NA_NULL);
    naSetButtonImage(con->quick5Button, NA_NULL);
    naSetLabelVisible(con->toolLabel, NA_TRUE);
    naSetLabelText(con->toolLabel, karoTranslate(KaroButtonSelectToolTip));
    break;

  case KARO_TOOL_TEXT:
    naSetButtonImage(con->quick1Button, karoGetToolImageSet(KARO_TOOL_ASSET_TEXT, NA_FALSE));
    naSetButtonImage(con->quick2Button, NA_NULL);
    naSetButtonImage(con->quick3Button, NA_NULL);
    naSetButtonImage(con->quick4Button, NA_NULL);
    naSetButtonImage(con->quick5Button, NA_NULL);
    naSetLabelVisible(con->toolLabel, NA_TRUE);
    naSetLabelText(con->toolLabel, karoTranslate(KaroButtonTextToolTip));
    break;

  default:
    naSetButtonImage(con->quick1Button, NA_NULL);
    naSetButtonImage(con->quick2Button, NA_NULL);
    naSetButtonImage(con->quick3Button, NA_NULL);
    naSetButtonImage(con->quick4Button, NA_NULL);
    naSetButtonImage(con->quick5Button, NA_NULL);
    naSetLabelVisible(con->toolLabel, NA_FALSE);
    break;
  }

  naSetButtonImage(con->quick6Button, karoGetColorImageSet(karoGetToolStatusQuickColorId(toolStatus, 0), NA_FALSE));
  naSetButtonImage2(con->quick6Button, karoGetColorImageSet(karoGetToolStatusQuickColorId(toolStatus, 0), NA_TRUE));
  
  naSetButtonImage(con->quick7Button, karoGetColorImageSet(karoGetToolStatusQuickColorId(toolStatus, 1), NA_FALSE));
  naSetButtonImage2(con->quick7Button, karoGetColorImageSet(karoGetToolStatusQuickColorId(toolStatus, 1), NA_TRUE));

  naSetButtonImage(con->quick8Button, karoGetColorImageSet(karoGetToolStatusQuickColorId(toolStatus, 2), NA_FALSE));
  naSetButtonImage2(con->quick8Button, karoGetColorImageSet(karoGetToolStatusQuickColorId(toolStatus, 2), NA_TRUE));

  naSetButtonImage(con->quick9Button, karoGetColorImageSet(karoGetToolStatusQuickColorId(toolStatus, 3), NA_FALSE));
  naSetButtonImage2(con->quick9Button, karoGetColorImageSet(karoGetToolStatusQuickColorId(toolStatus, 3), NA_TRUE));

  naSetButtonImage(con->quick0Button, karoGetColorImageSet(karoGetToolStatusQuickColorId(toolStatus, 4), NA_FALSE));
  naSetButtonImage2(con->quick0Button, karoGetColorImageSet(karoGetToolStatusQuickColorId(toolStatus, 4), NA_TRUE));

  KaroLineThickness lineThickness;
  KaroArrowHead arrowHead;
  
  switch(tool) {
  case KARO_TOOL_ARROW:

    arrowHead = karoGetToolStatusArrowHead(toolStatus);
  
    naSetButtonState(con->quick1Button, arrowHead == KARO_ARROW_HEAD_FILLED_STUMP);
    naSetButtonState(con->quick2Button, arrowHead == KARO_ARROW_HEAD_FILLED_POINTY);
    naSetButtonState(con->quick3Button, arrowHead == KARO_ARROW_HEAD_FILLED_SPEAR);
    naSetButtonState(con->quick4Button, arrowHead == KARO_ARROW_HEAD_LINE_POINTY);
    naSetButtonState(con->quick5Button, arrowHead == KARO_ARROW_HEAD_LINE_STUMP);

    break;

  case KARO_TOOL_DIAMOND:
  case KARO_TOOL_HEXAGON:
  case KARO_TOOL_LINE:
  case KARO_TOOL_PAINT:
  case KARO_TOOL_RECTANGLE:
  
    lineThickness = karoGetToolStatusLineThickness(toolStatus);
  
    naSetButtonState(con->quick1Button, lineThickness == KARO_LINE_THICKNESS_DOTTED);
    naSetButtonState(con->quick2Button, lineThickness == KARO_LINE_THICKNESS_DASHED);
    naSetButtonState(con->quick3Button, lineThickness == KARO_LINE_THICKNESS_1);
    naSetButtonState(con->quick4Button, lineThickness == KARO_LINE_THICKNESS_3);
    naSetButtonState(con->quick5Button, lineThickness == KARO_LINE_THICKNESS_5);

    break;

  case KARO_TOOL_DRAW:

    naSetButtonState(con->quick1Button, karoGetToolStatusQuickSymbolIndex(toolStatus) == 0);
    naSetButtonState(con->quick2Button, karoGetToolStatusQuickSymbolIndex(toolStatus) == 1);
    naSetButtonState(con->quick3Button, karoGetToolStatusQuickSymbolIndex(toolStatus) == 2);
    naSetButtonState(con->quick4Button, karoGetToolStatusQuickSymbolIndex(toolStatus) == 3);
    naSetButtonState(con->quick5Button, karoGetToolStatusQuickSymbolIndex(toolStatus) == 4);
    break;

  default:

    naSetButtonState(con->quick1Button, NA_FALSE);
    naSetButtonState(con->quick2Button, NA_FALSE);
    naSetButtonState(con->quick3Button, NA_FALSE);
    naSetButtonState(con->quick4Button, NA_FALSE);
    naSetButtonState(con->quick5Button, NA_FALSE);

    break;
  }

  naSetButtonState(con->quick6Button, (karoGetToolStatusQuickColorIndex(toolStatus) == 0));
  naSetButtonState(con->quick7Button, (karoGetToolStatusQuickColorIndex(toolStatus) == 1));
  naSetButtonState(con->quick8Button, (karoGetToolStatusQuickColorIndex(toolStatus) == 2));
  naSetButtonState(con->quick9Button, (karoGetToolStatusQuickColorIndex(toolStatus) == 3));
  naSetButtonState(con->quick0Button, (karoGetToolStatusQuickColorIndex(toolStatus) == 4));

  karoUpdateZoneStatusStrings(con->zone);
}



KARO_DEF void karoRebuildQuickToolsControllerAppearance(KaroQuickToolsController* con) {
  karo_reshapeQuickToolsControllerUIElements(con);

  naSetButtonImage(con->expandButton, karoGetToolImageSet(KARO_TOOL_ASSET_EXPAND, NA_FALSE));
  naSetButtonImage2(con->expandButton, karoGetToolImageSet(KARO_TOOL_ASSET_COMPACT, NA_FALSE));
  karoUpdateQuickToolsController(con);
}



KARO_DEF NASpace* karoGetQuickToolsControllerSpace(KaroQuickToolsController* con) {
  return con->space;
}



KARO_DEF void karoSetQuickToolsControllerZone(KaroQuickToolsController* con, KaroZone* zone) {
  if(con->zone != zone) {
    con->zone = zone;
    
    naUnsubscribeAllOfReceyver(con);
    
    if(con->zone) {
      naSubscribe(
        karoGetZoneToolStatus(con->zone),
        karoGetToolStatusTopic(),
        colorSelectionChanged,
        con,
        karo_UpdateQuickToolsControllerWithMessage);
      naSubscribe(
        karoGetZoneToolStatus(con->zone),
        karoGetToolStatusTopic(),
        toolSelectionChanged,
        con,
        karo_UpdateQuickToolsControllerWithMessage);
      naSubscribe(
        karoGetZoneToolStatus(con->zone),
        karoGetToolStatusTopic(),
        symbolSelectionChanged,
        con,
        karo_UpdateQuickToolsControllerWithMessage);
      naSubscribe(
        karoGetWorkDocumentConst(karoGetZoneWorkConst(con->zone)),
        karoGetDocumentTopic(),
        symbolChanged,
        con,
        karo_UpdateQuickToolsControllerWithMessage);
    }

    karoUpdateQuickToolsController(con);
  }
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
