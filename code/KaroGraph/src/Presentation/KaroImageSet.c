
#include "KaroImageSet.h"

#include "NAApp/NAApp.h"
#include "NAVisual/NAColor.h"
#include "NAVisual/NAImage.h"

#include "../Application/KaroPreferences.h"
#include "../Data/Assets/KaroAsset.h"
#include "KaroColor.h"
#include "KaroUIMetrics.h"



KARO_DEF NAImageSet* karoCreateImageSetWithUnhoveredButtonImage(const NAImage* image, KaroToolsSize toolsSize) {
  NASizes size1x = karoGetUIMetricButtonSize(toolsSize);
  
  NABool toolsDark = NA_TRUE;
  KaroToolsAppearance toolsAppearance = karoGetPrefsToolsAppearance();  
  if(toolsAppearance == KARO_TOOLS_APPEARANCE_LIGHT) {toolsDark = NA_FALSE;}
  if(toolsAppearance == KARO_TOOLS_APPEARANCE_SYSTEM) {toolsDark = naGetCurrentSkin() == NA_SKIN_DARK;}
  
  NAColor iconColor;
  naFillColorWithSkinTextColor(&iconColor, toolsDark ? NA_SKIN_DARK : NA_SKIN_LIGHT);
  iconColor.alpha = 1.;

  NAImage* coloredImage = naCreateImageWithTint(image, &iconColor, NA_BLEND_REPLACE, 1.f);

  NAImageSet* buttonImageSet = naCreateImageSet(
    coloredImage,
    size1x,
    NA_BLEND_ZERO);
  
  naRelease(coloredImage);

  return buttonImageSet;
}



KARO_DEF NAImageSet* karoCreateImageSetWithButtonImage(const NAImage* image, KaroToolsSize toolsSize) {
  NASizes size1x = karoGetUIMetricButtonSize(toolsSize);
  const NAImage* mask = karoGetMiscImage(KARO_MISC_ASSET_MASK, toolsSize);
  
  NABool toolsDark = NA_TRUE;
  KaroToolsAppearance toolsAppearance = karoGetPrefsToolsAppearance();  
  if(toolsAppearance == KARO_TOOLS_APPEARANCE_LIGHT) {toolsDark = NA_FALSE;}
  if(toolsAppearance == KARO_TOOLS_APPEARANCE_SYSTEM) {toolsDark = naGetCurrentSkin() == NA_SKIN_DARK;}
  
  NAColor iconColor;
  naFillColorWithSkinTextColor(&iconColor, toolsDark ? NA_SKIN_DARK : NA_SKIN_LIGHT);
  iconColor.alpha = 1.f;

  NAColor backingColor;
  naFillColorWithSRGBv(&backingColor, karoGetColorRGBA(toolsDark ? KARO_COLOR_WHITE : KARO_COLOR_BLACK));
  backingColor.alpha = .15f;
  
  NAImage* coloredImage = naCreateImageWithTint(image, &iconColor, NA_BLEND_REPLACE, 1.f);

  NAImage* backingImage = naCreateImageWithTint(mask, &backingColor, NA_BLEND_REPLACE, 1.f);
  NAImage* hoverImage = naCreateImageWithBlend(backingImage, coloredImage, NA_BLEND_OVERLAY, 1.f, naMakePosi32Zero());

  NAImageSet* buttonImageSet = naCreateImageSet(
    coloredImage,
    size1x,
    NA_BLEND_ZERO);
  
  naSetImageSetSubImage(
    buttonImageSet,
    hoverImage,
    NA_SKIN_SYSTEM,
    NA_IMAGE_SET_INTERACTION_HOVER);

  naRelease(hoverImage);
  naRelease(backingImage);
  naRelease(coloredImage);

  return buttonImageSet;
}



KARO_DEF NAImageSet* karoCreateImageSetWithSelectedButtonImage(const NAImage* image, KaroToolsSize toolsSize) {
  NASizes size1x = karoGetUIMetricButtonSize(toolsSize);
  const NAImage* mask = karoGetMiscImage(KARO_MISC_ASSET_MASK, toolsSize);
  const NAImage* border = karoGetMiscImage(KARO_MISC_ASSET_THIN_BORDER, toolsSize);

  NABool toolsDark = NA_TRUE;
  KaroToolsAppearance toolsAppearance = karoGetPrefsToolsAppearance();  
  if(toolsAppearance == KARO_TOOLS_APPEARANCE_LIGHT) {toolsDark = NA_FALSE;}
  if(toolsAppearance == KARO_TOOLS_APPEARANCE_SYSTEM) {toolsDark = naGetCurrentSkin() == NA_SKIN_DARK;}

  NAColor iconColor;
  naFillColorWithSkinTextColor(&iconColor, toolsDark ? NA_SKIN_DARK : NA_SKIN_LIGHT);
  iconColor.alpha = 1.;

  NAColor borderColor;
  naFillColorWithSkinTextColor(&borderColor, toolsDark ? NA_SKIN_DARK : NA_SKIN_LIGHT);
  borderColor.alpha = .25;

  NAColor backingColor1;
  naFillColorWithSRGBv(&backingColor1, karoGetColorRGBA(toolsDark ? KARO_COLOR_BLACK : KARO_COLOR_WHITE));
  backingColor1.alpha = toolsDark ? 1.f: .65f;

  NAColor backingColor2;
  naFillColorWithSRGBv(&backingColor2, karoGetColorRGBA(toolsDark ? KARO_COLOR_WHITE : KARO_COLOR_BLACK));
  backingColor2.alpha = .10f;

  NAImage* invertedImage = naCreateImageWithTint(image, &iconColor, NA_BLEND_REPLACE, 1.f);
  NAImage* coloredBorder = naCreateImageWithTint(border, &borderColor, NA_BLEND_REPLACE, 1.f);

  NAImage* backingImage1 = naCreateImageWithTint(mask, &backingColor1, NA_BLEND_REPLACE, 1.f);
  NAImage* filledImage1 = naCreateImageWithBlend(backingImage1, coloredBorder, NA_BLEND_OVERLAY, 1.f, naMakePosi32Zero());
  NAImage* altImage = naCreateImageWithBlend(filledImage1, invertedImage, NA_BLEND_OVERLAY, 1.f, naMakePosi32Zero());

  NAImage* backingImage2 = naCreateImageWithTint(mask, &backingColor2, NA_BLEND_REPLACE, 1.f);
  NAImage* filledImage2 = naCreateImageWithBlend(backingImage2, coloredBorder, NA_BLEND_OVERLAY, 1.f, naMakePosi32Zero());
  NAImage* hoverImage = naCreateImageWithBlend(filledImage2, invertedImage, NA_BLEND_OVERLAY, 1.f, naMakePosi32Zero());

  NAImageSet* buttonImageSet = naCreateImageSet(
    altImage,
    size1x,
    NA_BLEND_ZERO);

  naSetImageSetSubImage(
    buttonImageSet,
    hoverImage,
    NA_SKIN_SYSTEM,
    NA_IMAGE_SET_INTERACTION_HOVER);
    
  naRelease(hoverImage);
  naRelease(filledImage2);
  naRelease(backingImage2);
  naRelease(altImage);
  naRelease(filledImage1);
  naRelease(backingImage1);
  naRelease(coloredBorder);
  naRelease(invertedImage);

  return buttonImageSet;
}



KARO_DEF NAImageSet* karoCreateImageSetWithSymbolImage(const NAImage* image, KaroToolsSize toolsSize) {
  NASizes size1x = karoGetUIMetricButtonSize(toolsSize);
  const NAImage* mask = karoGetMiscImage(KARO_MISC_ASSET_MASK, toolsSize);
  
  NABool toolsDark = NA_TRUE;
  KaroToolsAppearance toolsAppearance = karoGetPrefsToolsAppearance();  
  if(toolsAppearance == KARO_TOOLS_APPEARANCE_LIGHT) {toolsDark = NA_FALSE;}
  if(toolsAppearance == KARO_TOOLS_APPEARANCE_SYSTEM) {toolsDark = naGetCurrentSkin() == NA_SKIN_DARK;}

  NAColor backingColor1;
  naFillColorWithSRGBv(&backingColor1, karoGetColorRGBA(toolsDark ? KARO_COLOR_WHITE : KARO_COLOR_BLACK));
  backingColor1.alpha = toolsDark ? .75f : .20f;

  NAColor backingColor2;
  naFillColorWithSRGBv(&backingColor2, karoGetColorRGBA(toolsDark ? KARO_COLOR_WHITE : KARO_COLOR_BLACK));
  backingColor2.alpha = toolsDark ? .95f : .40f;

  NAImage* backingImage1 = naCreateImageWithTint(mask, &backingColor1, NA_BLEND_REPLACE, 1.f);
  NAImage* filledImage = naCreateImageWithBlend(backingImage1, image, NA_BLEND_OVERLAY, 1.f, naMakePosi32Zero());
  
  NAImage* backingImage2 = naCreateImageWithTint(mask, &backingColor2, NA_BLEND_REPLACE, 1.f);
  NAImage* hoverImage = naCreateImageWithBlend(backingImage2, image, NA_BLEND_OVERLAY, 1.f, naMakePosi32Zero());

  NAImageSet* buttonImageSet = naCreateImageSet(
    filledImage,
    size1x,
    NA_BLEND_ZERO);

  naSetImageSetSubImage(
    buttonImageSet,
    hoverImage,
    NA_SKIN_SYSTEM,
    NA_IMAGE_SET_INTERACTION_HOVER);

  naRelease(hoverImage);
  naRelease(backingImage2);
  naRelease(filledImage);
  naRelease(backingImage1);

  return buttonImageSet;
}



KARO_DEF NAImageSet* karoCreateImageSetWithSelectedSymbolImage(const NAImage* image, KaroToolsSize toolsSize) {
  NASizes size1x = karoGetUIMetricButtonSize(toolsSize);
  const NAImage* mask = karoGetMiscImage(KARO_MISC_ASSET_MASK, toolsSize);
  const NAImage* border = karoGetMiscImage(KARO_MISC_ASSET_OUTER_BORDER, toolsSize);
  
  NABool toolsDark = NA_TRUE;
  KaroToolsAppearance toolsAppearance = karoGetPrefsToolsAppearance();  
  if(toolsAppearance == KARO_TOOLS_APPEARANCE_LIGHT) {toolsDark = NA_FALSE;}
  if(toolsAppearance == KARO_TOOLS_APPEARANCE_SYSTEM) {toolsDark = naGetCurrentSkin() == NA_SKIN_DARK;}

  NAColor borderColor;
  naFillColorWithSRGBv(&borderColor, karoGetColorRGBA(toolsDark ? KARO_COLOR_WHITE : KARO_COLOR_BLACK));
  borderColor.alpha = 1.;

  NAColor backingColor1;
  naFillColorWithSRGBv(&backingColor1, karoGetColorRGBA(toolsDark ? KARO_COLOR_WHITE : KARO_COLOR_BLACK));
  backingColor1.alpha = toolsDark ? .45f : .20f;

  NAColor backingColor2;
  naFillColorWithSRGBv(&backingColor2, karoGetColorRGBA(toolsDark ? KARO_COLOR_WHITE : KARO_COLOR_BLACK));
  backingColor2.alpha = toolsDark ? .65f : .40f;

  NAImage* coloredBorder = naCreateImageWithTint(border, &borderColor, NA_BLEND_REPLACE, 1.f);

  NAImage* backingImage1 = naCreateImageWithTint(mask, &backingColor1, NA_BLEND_REPLACE, 1.f);
  NAImage* filledImage = naCreateImageWithBlend(backingImage1, image, NA_BLEND_OVERLAY, 1.f, naMakePosi32Zero());
  NAImage* altImage = naCreateImageWithBlend(filledImage, coloredBorder, NA_BLEND_OVERLAY, 1.f, naMakePosi32Zero());

  NAImage* backingImage2 = naCreateImageWithTint(mask, &backingColor2, NA_BLEND_REPLACE, 1.f);
  NAImage* filledImage2 = naCreateImageWithBlend(backingImage2, image, NA_BLEND_OVERLAY, 1.f, naMakePosi32Zero());
  NAImage* hoverImage = naCreateImageWithBlend(filledImage2, coloredBorder, NA_BLEND_OVERLAY, 1.f, naMakePosi32Zero());

  NAImageSet* buttonImageSet = naCreateImageSet(
    altImage,
    size1x,
    NA_BLEND_ZERO);

  naSetImageSetSubImage(
    buttonImageSet,
    hoverImage,
    NA_SKIN_SYSTEM,
    NA_IMAGE_SET_INTERACTION_HOVER);

  naRelease(hoverImage);
  naRelease(filledImage2);
  naRelease(backingImage2);
  naRelease(altImage);
  naRelease(filledImage);
  naRelease(backingImage1);
  naRelease(coloredBorder);

  return buttonImageSet;
}



KARO_DEF NAImageSet* karoCreateImageSetWithColor(KaroColorId color, KaroToolsSize toolsSize) {
  NASizes size1x = karoGetUIMetricButtonSize(toolsSize);
  const NAImage* mask = karoGetMiscImage(KARO_MISC_ASSET_MASK, toolsSize);
  const NAImage* border = karoGetMiscImage(KARO_MISC_ASSET_OUTER_BORDER, toolsSize);

  NABool toolsDark = NA_TRUE;
  KaroToolsAppearance toolsAppearance = karoGetPrefsToolsAppearance();  
  if(toolsAppearance == KARO_TOOLS_APPEARANCE_LIGHT) {toolsDark = NA_FALSE;}
  if(toolsAppearance == KARO_TOOLS_APPEARANCE_SYSTEM) {toolsDark = naGetCurrentSkin() == NA_SKIN_DARK;}

  NAColor borderColor;
  naFillColorWithSRGBv(&borderColor, karoGetColorRGBA(toolsDark ? KARO_COLOR_WHITE : KARO_COLOR_BLACK));
  borderColor.alpha = 1.;

  NAColor tintColor;
  naFillColorWithSRGBv(&tintColor, karoGetColorRGBA(color));

  NAImage* coloredBorder = naCreateImageWithTint(border, &borderColor, NA_BLEND_REPLACE, 1.f);

  NAImage* image = naCreateImageWithTint(mask, &tintColor, NA_BLEND_REPLACE, 1.f);
  NAImage* hoverImage = naCreateImageWithBlend(image, coloredBorder, NA_BLEND_OVERLAY, 1.f, naMakePosi32Zero());

  NAImageSet* buttonImageSet = naCreateImageSet(
    image,
    size1x,
    NA_BLEND_ZERO);

  naSetImageSetSubImage(
    buttonImageSet,
    hoverImage,
    NA_SKIN_SYSTEM,
    NA_IMAGE_SET_INTERACTION_HOVER);

  naRelease(hoverImage);
  naRelease(image);
  naRelease(coloredBorder);

  return buttonImageSet;
}



KARO_DEF NAImageSet* karoCreateImageSetWithSelectedColor(KaroColorId color, KaroToolsSize toolsSize) {
  NASizes size1x = karoGetUIMetricButtonSize(toolsSize);
  const NAImage* mask = karoGetMiscImage(KARO_MISC_ASSET_MASK, toolsSize);
  const NAImage* border1 = karoGetMiscImage(KARO_MISC_ASSET_INNER_BORDER, toolsSize);
  const NAImage* border2 = karoGetMiscImage(KARO_MISC_ASSET_OUTER_BORDER, toolsSize);

  NABool toolsDark = NA_TRUE;
  KaroToolsAppearance toolsAppearance = karoGetPrefsToolsAppearance();  
  if(toolsAppearance == KARO_TOOLS_APPEARANCE_LIGHT) {toolsDark = NA_FALSE;}
  if(toolsAppearance == KARO_TOOLS_APPEARANCE_SYSTEM) {toolsDark = naGetCurrentSkin() == NA_SKIN_DARK;}

  NAColor borderColor1;
  naFillColorWithSRGBv(&borderColor1, karoGetColorRGBA(toolsDark ? KARO_COLOR_BLACK : KARO_COLOR_WHITE));
  borderColor1.alpha = 1.;

  NAColor borderColor2;
  naFillColorWithSRGBv(&borderColor2, karoGetColorRGBA(toolsDark ? KARO_COLOR_WHITE : KARO_COLOR_BLACK));
  borderColor2.alpha = 1.;

  NAColor tintColor;
  naFillColorWithSRGBv(&tintColor, karoGetColorRGBA(color));

  NAImage* coloredBorder1 = naCreateImageWithTint(border1, &borderColor1, NA_BLEND_REPLACE, 1.f);
  NAImage* coloredBorder2 = naCreateImageWithTint(border2, &borderColor2, NA_BLEND_REPLACE, 1.f);

  NAImage* image = naCreateImageWithTint(mask, &tintColor, NA_BLEND_REPLACE, 1.f);
  NAImage* altImage1 = naCreateImageWithBlend(image, coloredBorder1, NA_BLEND_OVERLAY, 1.f, naMakePosi32Zero());
  NAImage* altImage2 = naCreateImageWithBlend(altImage1, coloredBorder2, NA_BLEND_OVERLAY, 1.f, naMakePosi32Zero());
  NAImage* hoverImage1 = naCreateImageWithBlend(image, coloredBorder2, NA_BLEND_OVERLAY, 1.f, naMakePosi32Zero());
  NAImage* hoverImage2 = naCreateImageWithBlend(hoverImage1, coloredBorder1, NA_BLEND_OVERLAY, 1.f, naMakePosi32Zero());

  NAImageSet* buttonImageSet = naCreateImageSet(
    altImage2,
    size1x,
    NA_BLEND_ZERO);

  naSetImageSetSubImage(
    buttonImageSet,
    hoverImage2,
    NA_SKIN_SYSTEM,
    NA_IMAGE_SET_INTERACTION_HOVER);

  naRelease(hoverImage2);
  naRelease(hoverImage1);
  naRelease(altImage1);
  naRelease(altImage2);
  naRelease(image);
  naRelease(coloredBorder1);
  naRelease(coloredBorder2);

  return buttonImageSet;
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
