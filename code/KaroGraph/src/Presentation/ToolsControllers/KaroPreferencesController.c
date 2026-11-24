
#include "KaroPreferencesController.h"

#include "NAApp/NAApp.h"
#include "NAApp/NAPreferences.h"
#include "NAUtility/NANotifier.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroPreferences.h"
#include "../../Application/KaroTranslator.h"
#include "../../Business/Zone/KaroZone.h"
#include "../../Business/KaroToolStatus.h"
#include "../KaroUIManager.h"
#include "../KaroUIMetrics.h"
#include "KaroToolsController.h"



struct KaroPreferencesController{
  NASpace* space;
  
  NASpace* headerSpace;
  NASpace* backgroundSpace1;
  NASpace* backgroundSpace2;
  NASpace* backgroundSpace3;
  NASpace* backgroundSpace4;
  NASpace* backgroundSpace5;
  NASpace* backgroundSpace6;
  NASpace* footerSpace;
  
  NALabel* titleLabel;
  
  NALabel* languageLabel;
  NASelect* languageSelect;
  NAMenuItem* languageSystem;
  NAMenuItem* languageDanish;
  NAMenuItem* languageGerman;
  NAMenuItem* languageEnglish;
  NAMenuItem* languageSpanish;
  NAMenuItem* languageFrench;
  NAMenuItem* languageHindi;
  NAMenuItem* languageJapanese;
  NAMenuItem* languageChinese;
  NAMenuItem* languageReport;

  NALabel* toolsLabel;
  NARadio* lightToolsAppearanceRadio;
  NARadio* darkToolsAppearanceRadio;
  NARadio* systemToolsAppearanceRadio;
  NARadio* smallToolsRadio;
  NARadio* mediumToolsRadio;
  NARadio* largeToolsRadio;
  NACheckBox* autoCloseToolsCheckBox;
  NACheckBox* showToolTipsCheckBox;
  NACheckBox* showColorValuesCheckBox;
  NARadio* showRGBColorsRadio;
  NARadio* showCMYKColorsRadio;

  NALabel* flipScrollingLabel;
  NACheckBox* flipScrollNavCheckBox;
  NACheckBox* flipScrollZoomCheckBox;

  NALabel* scrollSpeedLabel;
  NASlider* scrollSpeedSlider;
 
  NALabel* rulerSizeLabel;
  NASlider* rulerSizeSlider;
  NABool rulerWasVisible;
 
  NALabel* tabWhitespacesLabel;
  NATextField* tabWhitespacesTextField;
  NALabel* whitespacesLabel;
 
  NALabel* gridOpacityLabel;
  NASlider* gridOpacitySlider;

  NALabel* graphicsEngineLabel;
  NARadio* graphicsEngineMetalRadio;
  NARadio* graphicsEngineOpenGLRadio;

  NAButton* doneButton;
};



KARO_HDEF void karo_ReportBadLocalization(NAReaction reaction) {
  NA_UNUSED(reaction);
  naPresentAlertBox(
    NA_ALERT_BOX_INFO,
    karoTranslate(KaroPreferencesLanguageBadTranslationTitle),
    karoTranslate(KaroPreferencesLanguageBadTranslationText));
}



KARO_HDEF void karo_ChangePreferencesLanguage(NAReaction reaction) {
  KaroPreferencesController* con = reaction.controller;

  if(reaction.uiElement == con->languageSystem) {
    karoSetPrefsPreferredLanguage((NALanguageCode3)0);
  }else if(reaction.uiElement == con->languageDanish) {
    karoSetPrefsPreferredLanguage(NA_LANG_DAN);
  }else if(reaction.uiElement == con->languageGerman) {
    karoSetPrefsPreferredLanguage(NA_LANG_DEU);
  }else if(reaction.uiElement == con->languageEnglish) {
    karoSetPrefsPreferredLanguage(NA_LANG_ENG);
  }else if(reaction.uiElement == con->languageSpanish) {
    karoSetPrefsPreferredLanguage(NA_LANG_SPA);
  }else if(reaction.uiElement == con->languageFrench) {
    karoSetPrefsPreferredLanguage(NA_LANG_FRA);
  }else if(reaction.uiElement == con->languageHindi) {
    karoSetPrefsPreferredLanguage(NA_LANG_HIN);
  }else if(reaction.uiElement == con->languageJapanese) {
    karoSetPrefsPreferredLanguage(NA_LANG_JPN);
  }else if(reaction.uiElement == con->languageChinese) {
    karoSetPrefsPreferredLanguage(NA_LANG_ZHO);
  }
}



KARO_HDEF void karo_ChangeToolsAppearance(NAReaction reaction) {
  KaroPreferencesController* con = reaction.controller;
  if(reaction.uiElement == con->lightToolsAppearanceRadio) {
    karoSetPrefsToolsAppearance(KARO_TOOLS_APPEARANCE_LIGHT);
  }else if(reaction.uiElement == con->darkToolsAppearanceRadio) {
    karoSetPrefsToolsAppearance(KARO_TOOLS_APPEARANCE_DARK);
  }else if(reaction.uiElement == con->systemToolsAppearanceRadio) {
    karoSetPrefsToolsAppearance(KARO_TOOLS_APPEARANCE_SYSTEM);
  }else if(reaction.uiElement == con->smallToolsRadio) {
    karoSetPrefsToolsSize(KARO_TOOLS_SIZE_SMALL);
  }else if(reaction.uiElement == con->mediumToolsRadio) {
    karoSetPrefsToolsSize(KARO_TOOLS_SIZE_MEDIUM);
  }else if(reaction.uiElement == con->largeToolsRadio) {
    karoSetPrefsToolsSize(KARO_TOOLS_SIZE_LARGE);
  }
  karoUpdatePreferencesController(con);
}



KARO_HDEF void karo_PressPreferencesCheckbox(NAReaction reaction) {
  KaroPreferencesController* con = reaction.controller;
  
  if(reaction.uiElement == con->autoCloseToolsCheckBox) {
    karoTogglePrefsAutoCloseTools();
  }else if(reaction.uiElement == con->showToolTipsCheckBox) {
    karoTogglePrefsToolTipsVisible();
  }else if(reaction.uiElement == con->showColorValuesCheckBox) {
    karoTogglePrefsColorValuesVisible();
  }else if(reaction.uiElement == con->flipScrollNavCheckBox) {
    karoTogglePrefsFlipScrollNavigation();
  }else if(reaction.uiElement == con->flipScrollZoomCheckBox) {
    karoTogglePrefsFlipScrollZoom();
  }
  
  karoUpdatePreferencesController(con);
}



KARO_HDEF void karo_ChangeColorValuesDisplay(NAReaction reaction) {
  KaroPreferencesController* con = reaction.controller;
  NABool useCmyk = reaction.uiElement == con->showCMYKColorsRadio;
  karoSetPrefsColorValuesInCMYK(useCmyk);
  karoUpdatePreferencesController(con);
}



KARO_HDEF void karo_ChangeTabSpacesConversion(NAReaction reaction) {
  KaroPreferencesController* con = reaction.controller;
  int64 value = (int64)naRound(naGetTextFieldDouble(con->tabWhitespacesTextField));
  if(value < 0) { value = 0; }
  if(value > 32) { value = 32; }
  karoSetPrefsTabToSpacesCount((size_t)value);
  karoUpdatePreferencesController(con);
}



KARO_HDEF void karo_ChangeGraphicsEngine(NAReaction reaction) {
  KaroPreferencesController* con = reaction.controller;
  
//  naPresentAlertBox(NA_ALERT_BOX_WARNING, "Changing graphc engine", "Changing the graphic engine should only be performed if something is not displaying correctly. If you experience an empty window when starting up the application, delete the user preferences in /Users/myUser/Library/Containers/ch.manderim.hueslipapier to reset all settings.");
  
  if(reaction.uiElement == con->graphicsEngineOpenGLRadio) {
    if(isOpenGLAPIAvailable()) {
      karoSetPrefsGraphicsEngine(KARO_GRAPHICS_ENGINE_OPENGL);
      karoSetOffscreenRendererUsesMetal(NA_FALSE);
    }else{
      karoSetPrefsGraphicsEngine(KARO_GRAPHICS_ENGINE_METAL);
      karoSetOffscreenRendererUsesMetal(NA_TRUE);
    }
  }else if(reaction.uiElement == con->graphicsEngineMetalRadio) {
    if(isMetalAPIAvailable()) {
      karoSetPrefsGraphicsEngine(KARO_GRAPHICS_ENGINE_METAL);
      karoSetOffscreenRendererUsesMetal(NA_TRUE);
    }else{
      karoSetPrefsGraphicsEngine(KARO_GRAPHICS_ENGINE_OPENGL);
      karoSetOffscreenRendererUsesMetal(NA_FALSE);
    }
  }
  
  karoUpdatePreferencesController(con);
}



KARO_HDEF void karo_RulerSizePressed(NAReaction reaction) {
  KaroPreferencesController* con = reaction.controller;
  const KaroZone* zone = karoGetActiveZoneConst();
  if(!zone) {return;}
  KaroToolStatus* toolStatus = karoGetZoneToolStatus(zone);

  con->rulerWasVisible = karoGetToolStatusRulerVisible(toolStatus);
  if(!con->rulerWasVisible) {
    karoToggleToolStatusRulerVisible(toolStatus);

    naPublish(
      karoGetApplicationUIManager(),
      karoGetUIManagerTopic(),
      visualRepresentationChanged,
      NA_NULL);
  }
}



KARO_HDEF void karo_ChangeRulerSize(NAReaction reaction) {
  const NASlider* slider = reaction.uiElement;
  double value = naGetSliderValue(slider);
  karoSetPrefsRulerSize(value);
  
  // The slider does not trigger the main loop. Therefore, the notifier must
  // The slider does not trigger the main loop. Therefore, the notifier must
  // run manually.
  naRunNotifier();
}



KARO_HDEF void karo_ChangeRulerSizeFinished(NAReaction reaction) {
  KaroPreferencesController* con = reaction.controller;
  const KaroZone* zone = karoGetActiveZoneConst();
  if(!zone) {return;}
  KaroToolStatus* toolStatus = karoGetZoneToolStatus(zone);

  if(!con->rulerWasVisible) {
    karoToggleToolStatusRulerVisible(toolStatus);

    naPublish(
      karoGetApplicationUIManager(),
      karoGetUIManagerTopic(),
      visualRepresentationChanged,
      NA_NULL);
  }
}



KARO_HDEF void karo_ChangeGridOpacity(NAReaction reaction) {
  const NASlider* slider = reaction.uiElement;
  double value = naGetSliderValue(slider);
  karoSetPrefsGridOpacity(value);
  
  // The slider does not trigger the main loop. Therefore, the notifier must
  // run manually.
  naRunNotifier();
}



KARO_HDEF void karo_ChangeScrollSpeed(NAReaction reaction) {
  const NASlider* slider = reaction.uiElement;
  double value = naGetSliderValue(slider);
  karoSetPrefsScrollSpeed(value);
}



KARO_HDEF void karo_PressPreferencesDoneButton(NAReaction reaction) {
  KaroPreferencesController* con = reaction.controller;

  if (reaction.uiElement == con->doneButton) {
    karoPressToolsDoneButton();
  }
}



KARO_HDEF void karo_updatePreferencesWithMessage(NAMessage message) {
  karoUpdatePreferencesController(message.reciever);
}



static KARO_HDEF void karo_ReshapePreferencesController(
  KaroPreferencesController* con)
{
  double leftColumnWidth = 220.;
  double lineHeight = karoGetUIMetricLineHeightCondensed();
  double interMargin = karoGetUIMetricInterMargin();
  double indentation = karoGetUIMetricIndentation();
  double interElemMargin = karoGetUIMetricInterElemMargin();
  NABorder2D titlePadding = karoGetUIMetricTitlePadding();
  NABorder2D sectionPadding = karoGetUIMetricSectionPadding();
  NABorder2D zeroPadding = karoGetUIMetricZeroPadding();
  double buttonWidth = karoGetUIMetricDefaultButtonWidth();
  double radioWidth = karoGetUIMetricColumnWidth(5);
  double selectWidth = karoGetUIMetricColumnWidth(10);
  double sliderWidth = karoGetUIMetricColumnWidth(8);
  double textFieldWidth = karoGetUIMetricColumnWidth(2);

//  naDebugUIElementLayout(con->space);

  naBeginLayout(con->space, zeroPadding);
  
    naAddLayoutSection(KARO_TOOLS_BUTTON_BASE, titlePadding);
      naSetLayoutSectionSpace(con->headerSpace);
      naAddLayoutElement(con->titleLabel, 0., NA_LAYOUT_GROW);
      
    naAddLayoutSection(lineHeight, sectionPadding);
      naSetLayoutSectionSpace(con->backgroundSpace1);
      naAddLayoutElement(con->languageLabel, 0., leftColumnWidth);
      naAddLayoutElement(con->languageSelect, interMargin, selectWidth);
      
    naAddLayoutSection(NA_LAYOUT_MIN, sectionPadding);
      naSetLayoutSectionSpace(con->backgroundSpace2);
      naAddLayoutElement(con->toolsLabel, 0., leftColumnWidth);
      naBeginSubLayout(NA_NULL, zeroPadding, interMargin, NA_LAYOUT_GROW);
        naAddLayoutSection(lineHeight, zeroPadding);
          naAddLayoutElement(con->lightToolsAppearanceRadio, 0., radioWidth);
          naAddLayoutElement(con->darkToolsAppearanceRadio, interElemMargin, radioWidth);
          naAddLayoutElement(con->systemToolsAppearanceRadio, interElemMargin, radioWidth);
        naAddLayoutSection(lineHeight, zeroPadding);
          naAddLayoutElement(con->smallToolsRadio, 0., radioWidth);
          naAddLayoutElement(con->mediumToolsRadio, interElemMargin, radioWidth);
          naAddLayoutElement(con->largeToolsRadio, interElemMargin, radioWidth);
        naAddLayoutSection(lineHeight, zeroPadding);
          naAddLayoutElement(con->autoCloseToolsCheckBox, 0., NA_LAYOUT_GROW);
        naAddLayoutSection(lineHeight, zeroPadding);
          naAddLayoutElement(con->showToolTipsCheckBox, 0., NA_LAYOUT_GROW);
        naAddLayoutSection(lineHeight, zeroPadding);
          naAddLayoutElement(con->showColorValuesCheckBox, indentation, NA_LAYOUT_GROW);
        naAddLayoutSection(lineHeight, zeroPadding);
          naAddLayoutElement(con->showRGBColorsRadio, indentation, radioWidth);
          naAddLayoutElement(con->showCMYKColorsRadio, interElemMargin, radioWidth);
      naEndLayout();
      
    naAddLayoutSection(NA_LAYOUT_MIN, sectionPadding);
      naSetLayoutSectionSpace(con->backgroundSpace3);
      naBeginSubLayout(NA_NULL, zeroPadding, 0., NA_LAYOUT_GROW);
        naAddLayoutSection(lineHeight, zeroPadding);
          naAddLayoutElement(con->rulerSizeLabel, 0., leftColumnWidth);
          naAddLayoutElement(con->rulerSizeSlider, interMargin, sliderWidth);
        naAddLayoutSection(lineHeight, zeroPadding);
          naAddLayoutElement(con->gridOpacityLabel, 0., leftColumnWidth);
          naAddLayoutElement(con->gridOpacitySlider, interMargin, sliderWidth);
      naEndLayout();
      
    naAddLayoutSection(NA_LAYOUT_MIN, sectionPadding);
      naSetLayoutSectionSpace(con->backgroundSpace4);
      naBeginSubLayout(NA_NULL, zeroPadding, 0, NA_LAYOUT_GROW);
        naAddLayoutSection(lineHeight, zeroPadding);
          naAddLayoutElement(con->scrollSpeedLabel, 0., leftColumnWidth);
          naAddLayoutElement(con->scrollSpeedSlider, interMargin, sliderWidth);
        naAddLayoutSection(NA_LAYOUT_MIN, zeroPadding);
          naAddLayoutElement(con->flipScrollingLabel, 0., leftColumnWidth);
          naSetLayoutElementSecondaryAlignment(NA_ALIGNMENT_BEGIN);
          naBeginSubLayout(NA_NULL, zeroPadding, interMargin, NA_LAYOUT_GROW);
            naAddLayoutSection(lineHeight, zeroPadding);
              naAddLayoutElement(con->flipScrollNavCheckBox, 0., NA_LAYOUT_GROW);
            naAddLayoutSection(lineHeight, zeroPadding);
              naAddLayoutElement(con->flipScrollZoomCheckBox, 0., NA_LAYOUT_GROW);
          naEndLayout();
      naEndLayout();
      
    naAddLayoutSection(lineHeight, sectionPadding);
      naSetLayoutSectionSpace(con->backgroundSpace5);
      naAddLayoutElement(con->graphicsEngineLabel, 0., leftColumnWidth);
      naAddLayoutElement(con->graphicsEngineMetalRadio, interMargin, radioWidth);
      naAddLayoutElement(con->graphicsEngineOpenGLRadio, interElemMargin, radioWidth);
      
    naAddLayoutSection(lineHeight, sectionPadding);
      naSetLayoutSectionSpace(con->backgroundSpace6);
      naAddLayoutElement(con->tabWhitespacesLabel, 0., leftColumnWidth);
      naAddLayoutElement(con->tabWhitespacesTextField, interMargin, textFieldWidth);
      naAddLayoutElement(con->whitespacesLabel, interElemMargin, NA_LAYOUT_GROW);
      
    naAddLayoutSection(NA_LAYOUT_MIN, sectionPadding);
      naAddLayoutElement(con->doneButton, 0., NA_LAYOUT_GROW);
      naSetLayoutElementContentSize(buttonWidth, NA_LAYOUT_MIN);
  naEndLayout();
}



KARO_DEF KaroPreferencesController* karoAllocPreferencesController() {
  KaroPreferencesController* con = naAlloc(KaroPreferencesController);

  con->space = naNewSpace();
  
  con->headerSpace = naNewSpace();
  naSetSpaceAlternateBackground(con->headerSpace, NA_TRUE);
  con->backgroundSpace1 = naNewSpace();
  naSetSpaceAlternateBackground(con->backgroundSpace1, NA_FALSE);
  con->backgroundSpace2 = naNewSpace();
  naSetSpaceAlternateBackground(con->backgroundSpace2, NA_TRUE);
  con->backgroundSpace3 = naNewSpace();
  naSetSpaceAlternateBackground(con->backgroundSpace3, NA_FALSE);
  con->backgroundSpace4 = naNewSpace();
  naSetSpaceAlternateBackground(con->backgroundSpace4, NA_TRUE);
  con->backgroundSpace5 = naNewSpace();
  naSetSpaceAlternateBackground(con->backgroundSpace5, NA_FALSE);
  con->backgroundSpace6 = naNewSpace();
  naSetSpaceAlternateBackground(con->backgroundSpace6, NA_TRUE);
  con->footerSpace = naNewSpace();
  naSetSpaceAlternateBackground(con->footerSpace, NA_FALSE);

  NAFont* titleFont = naCreateFontWithPreset(NA_FONT_KIND_TITLE, NA_FONT_SIZE_DEFAULT);

  con->titleLabel = naNewLabel(NA_NULL);
  naSetLabelFont(con->titleLabel, titleFont);
  naSetLabelTextAlignment(con->titleLabel, NA_ALIGNMENT_CENTER);
  naSetLabelSelectable(con->titleLabel, NA_FALSE);

  con->languageLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->languageLabel, NA_ALIGNMENT_END);
  
  con->languageSelect = naNewSelect();
  con->languageSystem   = naNewMenuItem(NA_NULL, NA_NULL);
  con->languageDanish   = naNewMenuItem(NA_NULL, NA_NULL);
  con->languageGerman   = naNewMenuItem(NA_NULL, NA_NULL);
  con->languageEnglish  = naNewMenuItem(NA_NULL, NA_NULL);
  con->languageSpanish  = naNewMenuItem(NA_NULL, NA_NULL);
  con->languageFrench   = naNewMenuItem(NA_NULL, NA_NULL);
  con->languageHindi    = naNewMenuItem(NA_NULL, NA_NULL);
  con->languageJapanese = naNewMenuItem(NA_NULL, NA_NULL);
  con->languageChinese  = naNewMenuItem(NA_NULL, NA_NULL);
  con->languageReport   = naNewMenuItem(NA_NULL, NA_NULL);
  naAddSelectMenuItem(con->languageSelect, con->languageSystem,   NA_NULL);
  naAddSelectMenuItem(con->languageSelect, naNewMenuSeparator(),  NA_NULL);
  naAddSelectMenuItem(con->languageSelect, con->languageDanish,   NA_NULL);
  naAddSelectMenuItem(con->languageSelect, con->languageGerman,   NA_NULL);
  naAddSelectMenuItem(con->languageSelect, con->languageEnglish,  NA_NULL);
  naAddSelectMenuItem(con->languageSelect, con->languageSpanish,  NA_NULL);
  naAddSelectMenuItem(con->languageSelect, con->languageFrench,   NA_NULL);
  naAddSelectMenuItem(con->languageSelect, con->languageHindi,    NA_NULL);
  naAddSelectMenuItem(con->languageSelect, con->languageJapanese, NA_NULL);
  naAddSelectMenuItem(con->languageSelect, con->languageChinese,  NA_NULL);
  naAddSelectMenuItem(con->languageSelect, naNewMenuSeparator(),  NA_NULL);
  naAddSelectMenuItem(con->languageSelect, con->languageReport,   NA_NULL);

  con->toolsLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->toolsLabel, NA_ALIGNMENT_END);
  con->lightToolsAppearanceRadio = naNewRadio(NA_NULL);
  con->darkToolsAppearanceRadio = naNewRadio(NA_NULL);
  con->systemToolsAppearanceRadio = naNewRadio(NA_NULL);
  con->smallToolsRadio = naNewRadio(NA_NULL);
  con->mediumToolsRadio = naNewRadio(NA_NULL);
  con->largeToolsRadio = naNewRadio(NA_NULL);
  con->autoCloseToolsCheckBox = naNewCheckBox(NA_NULL);
  con->showToolTipsCheckBox = naNewCheckBox(NA_NULL);
  con->showColorValuesCheckBox = naNewCheckBox(NA_NULL);
  con->showRGBColorsRadio = naNewRadio(NA_NULL);
  con->showCMYKColorsRadio = naNewRadio(NA_NULL);

  con->rulerSizeLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->rulerSizeLabel, NA_ALIGNMENT_END);
  con->rulerSizeSlider = naNewSlider();
  naSetSliderRange(con->rulerSizeSlider, KARO_RULER_SIZE_MIN, KARO_RULER_SIZE_MAX, 11);
  con->gridOpacityLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->gridOpacityLabel, NA_ALIGNMENT_END);
  con->gridOpacitySlider = naNewSlider();
  naSetSliderRange(con->gridOpacitySlider, KARO_RULER_OPACITY_MIN, KARO_RULER_OPACITY_MAX, 15);

  con->flipScrollingLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->flipScrollingLabel, NA_ALIGNMENT_END);
  con->flipScrollNavCheckBox = naNewCheckBox(NA_NULL);
  con->flipScrollZoomCheckBox = naNewCheckBox(NA_NULL);

  con->scrollSpeedLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->scrollSpeedLabel, NA_ALIGNMENT_END);
  con->scrollSpeedSlider = naNewSlider();
  naSetSliderRange(con->scrollSpeedSlider, KARO_SCROLL_SPEED_MIN, KARO_SCROLL_SPEED_MAX, 20);
  
  con->graphicsEngineLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->graphicsEngineLabel, NA_ALIGNMENT_END);
  con->graphicsEngineMetalRadio = naNewRadio(NA_NULL);
  con->graphicsEngineOpenGLRadio = naNewRadio(NA_NULL);

  con->tabWhitespacesLabel = naNewLabel(NA_NULL);
  naSetLabelTextAlignment(con->tabWhitespacesLabel, NA_ALIGNMENT_END);
  con->tabWhitespacesTextField = naNewTextField();
  con->whitespacesLabel = naNewLabel(NA_NULL);
    
  con->doneButton = naNewTextPushButton(NA_NULL);

  naRelease(titleFont);
  
  
    
  naAddUIReaction(con->languageSystem, NA_UI_COMMAND_PRESSED, karo_ChangePreferencesLanguage, con);
  naAddUIReaction(con->languageDanish, NA_UI_COMMAND_PRESSED, karo_ChangePreferencesLanguage, con);
  naAddUIReaction(con->languageGerman, NA_UI_COMMAND_PRESSED, karo_ChangePreferencesLanguage, con);
  naAddUIReaction(con->languageEnglish, NA_UI_COMMAND_PRESSED, karo_ChangePreferencesLanguage, con);
  naAddUIReaction(con->languageSpanish, NA_UI_COMMAND_PRESSED, karo_ChangePreferencesLanguage, con);
  naAddUIReaction(con->languageFrench, NA_UI_COMMAND_PRESSED, karo_ChangePreferencesLanguage, con);
  naAddUIReaction(con->languageHindi, NA_UI_COMMAND_PRESSED, karo_ChangePreferencesLanguage, con);
  naAddUIReaction(con->languageJapanese, NA_UI_COMMAND_PRESSED, karo_ChangePreferencesLanguage, con);
  naAddUIReaction(con->languageChinese, NA_UI_COMMAND_PRESSED, karo_ChangePreferencesLanguage, con);

  naAddUIReaction(con->languageReport, NA_UI_COMMAND_PRESSED, karo_ReportBadLocalization, con);

  naAddUIReaction(con->autoCloseToolsCheckBox, NA_UI_COMMAND_PRESSED, karo_PressPreferencesCheckbox, con);
  naAddUIReaction(con->lightToolsAppearanceRadio, NA_UI_COMMAND_PRESSED, karo_ChangeToolsAppearance, con);
  naAddUIReaction(con->darkToolsAppearanceRadio, NA_UI_COMMAND_PRESSED, karo_ChangeToolsAppearance, con);
  naAddUIReaction(con->systemToolsAppearanceRadio, NA_UI_COMMAND_PRESSED, karo_ChangeToolsAppearance, con);
  naAddUIReaction(con->smallToolsRadio, NA_UI_COMMAND_PRESSED, karo_ChangeToolsAppearance, con);
  naAddUIReaction(con->mediumToolsRadio, NA_UI_COMMAND_PRESSED, karo_ChangeToolsAppearance, con);
  naAddUIReaction(con->largeToolsRadio, NA_UI_COMMAND_PRESSED, karo_ChangeToolsAppearance, con);
  naAddUIReaction(con->showToolTipsCheckBox, NA_UI_COMMAND_PRESSED, karo_PressPreferencesCheckbox, con);
  naAddUIReaction(con->showColorValuesCheckBox, NA_UI_COMMAND_PRESSED, karo_PressPreferencesCheckbox, con);
  naAddUIReaction(con->showRGBColorsRadio, NA_UI_COMMAND_PRESSED, karo_ChangeColorValuesDisplay, con);
  naAddUIReaction(con->showCMYKColorsRadio, NA_UI_COMMAND_PRESSED, karo_ChangeColorValuesDisplay, con);
  naAddUIReaction(con->flipScrollNavCheckBox, NA_UI_COMMAND_PRESSED, karo_PressPreferencesCheckbox, con);
  naAddUIReaction(con->flipScrollZoomCheckBox, NA_UI_COMMAND_PRESSED, karo_PressPreferencesCheckbox, con);
  naAddUIReaction(con->tabWhitespacesTextField, NA_UI_COMMAND_EDIT_FINISHED, karo_ChangeTabSpacesConversion, con);
  naAddUIReaction(con->graphicsEngineOpenGLRadio, NA_UI_COMMAND_PRESSED, karo_ChangeGraphicsEngine, con);
  naAddUIReaction(con->graphicsEngineMetalRadio, NA_UI_COMMAND_PRESSED, karo_ChangeGraphicsEngine, con);

  naAddUIReaction(con->rulerSizeSlider, NA_UI_COMMAND_PRESSED, karo_RulerSizePressed, con);
  naAddUIReaction(con->rulerSizeSlider, NA_UI_COMMAND_EDITED, karo_ChangeRulerSize, con);
  naAddUIReaction(con->rulerSizeSlider, NA_UI_COMMAND_EDIT_FINISHED, karo_ChangeRulerSizeFinished, con);
  naAddUIReaction(con->gridOpacitySlider, NA_UI_COMMAND_EDITED, karo_ChangeGridOpacity, con);
  naAddUIReaction(con->scrollSpeedSlider, NA_UI_COMMAND_EDIT_FINISHED, karo_ChangeScrollSpeed, con);

  naAddUIReaction(con->doneButton, NA_UI_COMMAND_PRESSED, karo_PressPreferencesDoneButton, con);

  naSubscribe(
    karoGetApplicationUIManager(),
    karoGetUIManagerTopic(),
    visualRepresentationChanged,
    con,
    karo_updatePreferencesWithMessage);



  // Initial update of the controller
  karoLocalizePreferencesController(con);
  karoUpdatePreferencesController(con);

  return con;
}



KARO_DEF void karoDeallocPreferencesController(KaroPreferencesController* con) {
  naDelete(con->space);
  naFree(con);
}



KARO_DEF void karoLocalizePreferencesController(KaroPreferencesController* con) {
  naSetLabelText(con->titleLabel, karoTranslate(KaroButtonPreferencesToolTip));

  naSetLabelText(con->languageLabel, karoTranslate(KaroPreferencesLanguage));
  naSetMenuItemText(con->languageSystem, karoTranslate(KaroPreferencesLanguageSameAsSystem ));
  naSetMenuItemText(con->languageDanish, karoTranslate(KaroPreferencesLanguageDanish));
  naSetMenuItemText(con->languageGerman, karoTranslate(KaroPreferencesLanguageGerman));
  naSetMenuItemText(con->languageEnglish, karoTranslate(KaroPreferencesLanguageEnglish));
  naSetMenuItemText(con->languageSpanish, karoTranslate(KaroPreferencesLanguageSpanish));
  naSetMenuItemText(con->languageFrench, karoTranslate(KaroPreferencesLanguageFrench));
  naSetMenuItemText(con->languageHindi, karoTranslate(KaroPreferencesLanguageHindi));
  naSetMenuItemText(con->languageJapanese, karoTranslate(KaroPreferencesLanguageJapanese));
  naSetMenuItemText(con->languageChinese, karoTranslate(KaroPreferencesLanguageChinese));
  naSetMenuItemText(con->languageReport, karoTranslate(KaroPreferencesLanguageReport));

  naSetLabelText(con->toolsLabel, karoTranslate(KaroPreferencesToolsPalette));
  naSetRadioText(con->lightToolsAppearanceRadio, karoTranslate(KaroPreferencesAppearanceLight));
  naSetRadioText(con->darkToolsAppearanceRadio, karoTranslate(KaroPreferencesAppearanceDark));
  naSetRadioText(con->systemToolsAppearanceRadio, karoTranslate(KaroPreferencesAppearanceSystem));
  naSetRadioText(con->smallToolsRadio, karoTranslate(KaroPreferencesSmall));
  naSetRadioText(con->mediumToolsRadio, karoTranslate(KaroPreferencesMedium));
  naSetRadioText(con->largeToolsRadio, karoTranslate(KaroPreferencesLarge));
  naSetCheckBoxText(con->autoCloseToolsCheckBox, karoTranslate(KaroPreferencesAutoCloseTools));
  naSetCheckBoxText(con->showToolTipsCheckBox, karoTranslate(KaroPreferencesToolTipsVisible));
  naSetCheckBoxText(con->showColorValuesCheckBox, karoTranslate(KaroPreferencesColorValuesVisible));
  naSetRadioText(con->showRGBColorsRadio, karoTranslate(KaroColorspaceRGB));
  naSetRadioText(con->showCMYKColorsRadio, karoTranslate(KaroColorspaceCMYK));

  naSetLabelText(con->rulerSizeLabel, karoTranslate(KaroPreferencesRulerSizeLabel));
  naSetLabelText(con->gridOpacityLabel, karoTranslate(KaroPreferencesGridOpacityLabel));
  naSetLabelText(con->scrollSpeedLabel, karoTranslate(KaroPreferencesScrollSpeedLabel));
  naSetLabelText(con->flipScrollingLabel, karoTranslate(KaroPreferencesScrolling));
  naSetCheckBoxText(con->flipScrollNavCheckBox, karoTranslate(KaroPreferencesScrollWheelFlipNav));
  naSetCheckBoxText(con->flipScrollZoomCheckBox, karoTranslate(KaroPreferencesScrollWheelFlipZoom));

  naSetLabelText(con->tabWhitespacesLabel, karoTranslate(KaroPreferencesTabWhitespaces));
  naSetLabelText(con->whitespacesLabel, karoTranslate(KaroPreferencesWhitespaces));

  naSetLabelText(con->graphicsEngineLabel, karoTranslate(KaroPreferencesGraphicsEngine));
  naSetRadioText(con->graphicsEngineMetalRadio, karoTranslate(KaroPreferencesGraphicsEngineMetal));
  naSetRadioText(con->graphicsEngineOpenGLRadio, karoTranslate(KaroPreferencesGraphicsEngineOpenGL));
  
  naSetButtonText(con->doneButton, karoTranslate(KaroButtonDone));
}



KARO_DEF void karoRebuildPreferencesControllerAppearance(
  KaroPreferencesController* con)
{
  karo_ReshapePreferencesController(con);
}



KARO_DEF void karoUpdatePreferencesController(KaroPreferencesController* con) {
  NALanguageCode3 languageCode = karoGetPrefsPreferredLanguage();
  KaroToolsAppearance toolsAppearance = karoGetPrefsToolsAppearance();
  KaroToolsSize toolsSize = karoGetPrefsToolsSize();
  NABool autoCloseTools = karoGetPrefsAutoCloseTools();
  NABool showToolTips = karoGetPrefsToolTipsVisible();
  NABool showColorValues = karoGetPrefsColorValuesVisible();
  NABool showColorValuesInCMYK = karoGetPrefsColorValuesInCMYK();
  NABool flipScrollNavigation = karoGetPrefsFlipScrollNavigation();
  NABool flipScrollZoom = karoGetPrefsFlipScrollZoom();
  size_t tabWhitespaces = karoGetPrefsTabToSpacesCount();
  KaroGraphicsEngine graphicsEngine = karoGetPrefsGraphicsEngine();
  double rulerSize = karoGetPrefsRulerSize();
  double gridOpacity = karoGetPrefsGridOpacity();
  double scrollSpeed = karoGetPrefsScrollSpeed();

  switch(languageCode) {
  case NA_LANG_DAN: naSetSelectItemSelected(con->languageSelect, con->languageDanish); break;
  case NA_LANG_DEU: naSetSelectItemSelected(con->languageSelect, con->languageGerman); break;
  case NA_LANG_ENG: naSetSelectItemSelected(con->languageSelect, con->languageEnglish); break;
  case NA_LANG_SPA: naSetSelectItemSelected(con->languageSelect, con->languageSpanish); break;
  case NA_LANG_FRA: naSetSelectItemSelected(con->languageSelect, con->languageFrench); break;
  case NA_LANG_HIN: naSetSelectItemSelected(con->languageSelect, con->languageHindi); break;
  case NA_LANG_JPN: naSetSelectItemSelected(con->languageSelect, con->languageJapanese); break;
  case NA_LANG_ZHO: naSetSelectItemSelected(con->languageSelect, con->languageChinese); break;
  default: naSetSelectItemSelected(con->languageSelect, con->languageSystem); break;
  }

  naSetRadioState(con->lightToolsAppearanceRadio, toolsAppearance == KARO_TOOLS_APPEARANCE_LIGHT);
  naSetRadioState(con->darkToolsAppearanceRadio, toolsAppearance == KARO_TOOLS_APPEARANCE_DARK);
  naSetRadioState(con->systemToolsAppearanceRadio, toolsAppearance == KARO_TOOLS_APPEARANCE_SYSTEM);
  naSetRadioState(con->smallToolsRadio, toolsSize == KARO_TOOLS_SIZE_SMALL);
  naSetRadioState(con->mediumToolsRadio, toolsSize == KARO_TOOLS_SIZE_MEDIUM);
  naSetRadioState(con->largeToolsRadio, toolsSize == KARO_TOOLS_SIZE_LARGE);
  naSetCheckBoxState(con->autoCloseToolsCheckBox, autoCloseTools);
  naSetCheckBoxState(con->showToolTipsCheckBox, showToolTips);
  naSetCheckBoxEnabled(con->showColorValuesCheckBox, showToolTips);
  naSetCheckBoxState(con->showColorValuesCheckBox, showColorValues);
  naSetRadioEnabled(con->showRGBColorsRadio, showToolTips && showColorValues);
  naSetRadioEnabled(con->showCMYKColorsRadio, showToolTips && showColorValues);
  naSetRadioState(con->showRGBColorsRadio, !showColorValuesInCMYK);
  naSetRadioState(con->showCMYKColorsRadio, showColorValuesInCMYK);
  naSetCheckBoxState(con->flipScrollNavCheckBox, flipScrollNavigation);
  naSetCheckBoxState(con->flipScrollZoomCheckBox, flipScrollZoom);
  naSetTextFieldText(con->tabWhitespacesTextField, naAllocSprintf(NA_TRUE, "%d", (int)tabWhitespaces));
  naSetRadioState(con->graphicsEngineOpenGLRadio, (graphicsEngine == KARO_GRAPHICS_ENGINE_OPENGL));
  naSetRadioState(con->graphicsEngineMetalRadio, (graphicsEngine == KARO_GRAPHICS_ENGINE_METAL));
  naSetSliderValue(con->rulerSizeSlider, rulerSize);
  naSetSliderValue(con->gridOpacitySlider, gridOpacity);
  naSetSliderValue(con->scrollSpeedSlider, scrollSpeed);

  if(!isMetalAPIAvailable()) {
    naSetRadioEnabled(con->graphicsEngineMetalRadio, NA_FALSE);
  }
  if(!isOpenGLAPIAvailable()) {
    naSetRadioEnabled(con->graphicsEngineOpenGLRadio, NA_FALSE);
  }
}



KARO_DEF NASpace* karoGetPreferencesControllerSpace(KaroPreferencesController* con) {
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
