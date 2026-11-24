
#include "KaroAboutController.h"

#include "NAApp/NAApp.h"
#include "NAVisual/NAImage.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroPreferences.h"
#include "../../Application/KaroTranslator.h"
#include "../KaroUIMetrics.h"
#include "KaroToolsController.h"



struct KaroAboutController{
  NASpace* space;
  
  NASpace* headerSpace;
  NASpace* backgroundSpace1;
  NASpace* backgroundSpace2;
  NASpace* footerSpace;

  NALabel* titleLabel;

  NAImageSpace* iconSpace;
  NALabel* appName;
  NALabel* appVersion;
  NALabel* appDesc;
  NALabel* email;
  NAButton* helpButton;

  NAButton* doneButton;
};


void karo_PressAboutButton(NAReaction reaction) {
  KaroAboutController* con = reaction.controller;

  if (reaction.uiElement == con->helpButton) {
    karoPerformApplicationOnlineHelp(reaction);
  } else if (reaction.uiElement == con->doneButton) {
    karoPressToolsDoneButton();
  }
}



KARO_HDEF void karo_ReshapeAboutController(KaroAboutController* con) {
  KaroUIMetrics uiMetrics = karoGetUIMetrics(karoGetPrefsToolsSize());

  double contentWidth = 400.;
  double iconWidth = 128.;
  double lineHeight = (double)(uiMetrics.lineHeight);
  NABorder2D titlePadding = karoGetUIMetricTitlePadding();
  NABorder2D sectionPadding = karoGetUIMetricSectionPadding();
  NABorder2D zeroPadding = karoGetUIMetricZeroPadding();
  NABorder2D iconPadding = naMakeBorder2D(0., 0., 6., 12.);
  double buttonWidth = karoGetUIMetricDefaultButtonWidth();
  double helpButtonWidth = karoGetUIMetricColumnWidth(7);

//  naDebugUIElementLayout(con->space);

  naBeginLayout(con->space, zeroPadding);
  
    naAddLayoutSection(KARO_TOOLS_BUTTON_BASE, titlePadding);
    naSetLayoutSectionSpace(con->headerSpace);
      naAddLayoutElement(con->titleLabel, 0, contentWidth);

    naAddLayoutSection(NA_LAYOUT_MIN, sectionPadding);
    naSetLayoutSectionSpace(con->backgroundSpace1);
      naBeginSubLayout(NA_NULL, zeroPadding, 0, NA_LAYOUT_GROW);
        naAddLayoutSection(NA_LAYOUT_MIN, iconPadding);
          naAddLayoutElement(con->iconSpace, 0, NA_LAYOUT_GROW);
          naSetLayoutElementContentSize(iconWidth, iconWidth);
        naAddLayoutSection(NA_LAYOUT_MIN, zeroPadding);
          naAddLayoutElement(con->appName, 0, NA_LAYOUT_GROW);
        naAddLayoutSection(NA_LAYOUT_MIN, zeroPadding);
          naAddLayoutElement(con->appVersion, 0, NA_LAYOUT_GROW);
      naEndLayout();
      
    naAddLayoutSection(NA_LAYOUT_MIN, sectionPadding);
    naSetLayoutSectionSpace(con->backgroundSpace2);
      naBeginSubLayout(NA_NULL, zeroPadding, 0, NA_LAYOUT_GROW);
        naAddLayoutSection(lineHeight, zeroPadding);
          naAddLayoutElement(con->helpButton, 0, NA_LAYOUT_GROW);
          naSetLayoutElementContentSize(helpButtonWidth, NA_LAYOUT_MIN);
        naAddLayoutSection(lineHeight, zeroPadding);
          naAddLayoutElement(con->email, 0, NA_LAYOUT_GROW);
      naEndLayout();

    naAddLayoutSection(NA_LAYOUT_MIN, sectionPadding);
      naSetLayoutSectionSpace(con->footerSpace);
      naAddLayoutElement(con->doneButton, 0, NA_LAYOUT_GROW);
      naSetLayoutElementContentSize(buttonWidth, NA_LAYOUT_MIN);
  naEndLayout();
}



KARO_DEF KaroAboutController* karoAllocAboutController() {
  KaroAboutController* con = naAlloc(KaroAboutController);

  KaroUIMetrics uiMetrics = karoGetUIMetrics(karoGetPrefsToolsSize());

  con->space = naNewSpace();
  naSetUIElementRect(con->space, naMakeRectS(0., 0., (double)(uiMetrics.detailHeight + uiMetrics.toolsWidth), (double)uiMetrics.barHeight));

  // Header
  
  con->headerSpace = naNewSpace();
  naSetSpaceAlternateBackground(con->headerSpace, NA_TRUE);
  con->titleLabel = naNewLabel(NA_NULL);
  NAFont* titleFont = naCreateFontWithPreset(NA_FONT_KIND_TITLE, NA_FONT_SIZE_DEFAULT);
  naSetLabelFont(con->titleLabel, titleFont);
  naRelease(titleFont);
  naSetLabelTextAlignment(con->titleLabel, NA_ALIGNMENT_CENTER);
  naSetLabelSelectable(con->titleLabel, NA_FALSE);

  // Background 1

  con->backgroundSpace1 = naNewSpace();
  naSetSpaceAlternateBackground(con->backgroundSpace1, NA_FALSE);

  NAString* iconUrl = naNewApplicationIconUrl();
  NAImage* iconImage = naCreateImageWithFileUrl(naGetStringUTF8Pointer(iconUrl));
  NAImageSet* iconImageSet = naCreateImageSet(
    iconImage,
    naMakeSizes(128, 128),
    NA_BLEND_ZERO);
  naRelease(iconImage);
  naDelete(iconUrl);
  con->iconSpace = naNewImageSpace(iconImageSet);
  naRelease(iconImageSet);

  NAString* bundleApplicationName = naNewApplicationName();
  con->appName = naNewLabel(naGetStringUTF8Pointer(bundleApplicationName));
  naDelete(bundleApplicationName);
  naSetLabelHeight(con->appName, 30);
  NAFont* boldFont = naCreateFontWithPreset(NA_FONT_KIND_TITLE, NA_FONT_SIZE_BIG);
  naSetLabelFont(con->appName, boldFont);
  naRelease(boldFont);
  naSetLabelTextAlignment(con->appName, NA_ALIGNMENT_CENTER);

  con->appVersion = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->appVersion, NA_ALIGNMENT_CENTER);

  // Background 2

  con->backgroundSpace2 = naNewSpace();
  naSetSpaceAlternateBackground(con->backgroundSpace2, NA_TRUE);

  con->helpButton = naNewTextPushButton(NA_NULL);

  con->email = naNewLabel("karograph@manderc.com");
  naSetLabelTextAlignment(con->email, NA_ALIGNMENT_CENTER);
  naSetLabelLink(con->email, "mailto:karograph@manderc.com");

  // Footer
  
  con->footerSpace = naNewSpace();
  naSetSpaceAlternateBackground(con->footerSpace, NA_FALSE);
  con->doneButton = naNewTextPushButton(NA_NULL);



  naAddUIReaction(con->helpButton, NA_UI_COMMAND_PRESSED, karo_PressAboutButton, con);
  naAddUIReaction(con->doneButton, NA_UI_COMMAND_PRESSED, karo_PressAboutButton, con);



  karoLocalizeAboutController(con);
  karoUpdateAboutController(con);

  return con;
}



KARO_DEF void karoDeallocAboutController(KaroAboutController* con) {
  naDelete(con->space);
  naFree(con);
}



KARO_DEF void karoLocalizeAboutController(KaroAboutController* con) {

  naSetLabelText(con->titleLabel, karoTranslate(KaroButtonHelpToolTip));

  NAString* bundleVersionString = naNewApplicationVersionString();
  NAString* bundleBuildString = naNewApplicationBuildString();
  const NAUTF8Char* aboutVersionFormatString = karoTranslate(KaroVersionBuild);
  NAString* aboutVersionString = naNewStringWithFormat(aboutVersionFormatString, naGetStringUTF8Pointer(bundleVersionString), naGetStringUTF8Pointer(bundleBuildString));
  naSetLabelText(con->appVersion, naGetStringUTF8Pointer(aboutVersionString));
  naDelete(aboutVersionString);
  naDelete(bundleVersionString);
  naDelete(bundleBuildString);

  naSetButtonText(con->helpButton, karoTranslate(KaroHelpWeb));
  
  naSetButtonText(con->doneButton, karoTranslate(KaroButtonDone));
}



KARO_DEF void karoRebuildAboutControllerAppearance(KaroAboutController* con) {
  karo_ReshapeAboutController(con);
}



KARO_DEF void karoUpdateAboutController(KaroAboutController* con) {
  NA_UNUSED(con);
}



KARO_DEF NASpace* karoGetAboutControllerSpace(KaroAboutController* con) {
  return con->space;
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
