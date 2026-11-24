
#include "NAVisual/NAColor.h"
#include "NAUtility/NAString.h"

#include "../Application/KaroTranslator.h"
#include "KaroColor.h"



uint8 karo_ColorsRGBAUInt8[KARO_COLOR_COUNT][4] = {
  [KARO_COLOR_BLACK] =                     {0x11, 0x11, 0x11, 0xff},
  [KARO_COLOR_GREY_85] =                   {0x44, 0x44, 0x44, 0xff},
  [KARO_COLOR_GREY_75] =                   {0x66, 0x66, 0x66, 0xff},
  [KARO_COLOR_GREY_65] =                   {0x77, 0x77, 0x77, 0xff},
  [KARO_COLOR_GREY_50] =                   {0x99, 0x99, 0x99, 0xff},
  [KARO_COLOR_GREY_35] =                   {0xbb, 0xbb, 0xbb, 0xff},
  [KARO_COLOR_GREY_25] =                   {0xcc, 0xcc, 0xcc, 0xff},
  [KARO_COLOR_GREY_15] =                   {0xdd, 0xdd, 0xdd, 0xff},
  [KARO_COLOR_WHITE] =                     {0xff, 0xff, 0xff, 0xff},
  [KARO_COLOR_BLACK_BRILLIANT] =           {0x00, 0x00, 0x22, 0xff},

  [KARO_COLOR_LIGHT_RED] =                 {0xff, 0xaa, 0x99, 0xff},
  [KARO_COLOR_LIGHT_ORANGE] =              {0xff, 0xcc, 0x88, 0xff},
  [KARO_COLOR_LIGHT_YELLOW] =              {0xff, 0xff, 0x99, 0xff},
  [KARO_COLOR_LIGHT_GREEN] =               {0xdd, 0xee, 0x99, 0xff},
  [KARO_COLOR_LIGHT_GREEN_BLUE] =          {0xbb, 0xdd, 0xbb, 0xff},
  [KARO_COLOR_LIGHT_CYAN] =                {0x88, 0xcc, 0xff, 0xff},
  [KARO_COLOR_LIGHT_BLUE] =                {0x88, 0xaa, 0xdd, 0xff},
  [KARO_COLOR_LIGHT_VIOLETT] =             {0x99, 0x99, 0xcc, 0xff},
  [KARO_COLOR_LIGHT_PURPLE] =              {0xcc, 0x88, 0xcc, 0xff},
  [KARO_COLOR_LIGHT_PINK] =                {0xff, 0x99, 0xcc, 0xff},

  [KARO_COLOR_STRONG_RED] =                {0xee, 0x33, 0x33, 0xff},
  [KARO_COLOR_STRONG_ORANGE] =             {0xff, 0x99, 0x00, 0xff},
  [KARO_COLOR_STRONG_YELLOW] =             {0xff, 0xee, 0x00, 0xff},
  [KARO_COLOR_STRONG_GREEN] =              {0xaa, 0xcc, 0x11, 0xff},
  [KARO_COLOR_STRONG_GREEN_BLUE] =         {0x44, 0xaa, 0x77, 0xff},
  [KARO_COLOR_STRONG_CYAN] =               {0x00, 0x99, 0xee, 0xff},
  [KARO_COLOR_STRONG_BLUE] =               {0x00, 0x66, 0xbb, 0xff},
  [KARO_COLOR_STRONG_VIOLETT] =            {0x44, 0x33, 0x88, 0xff},
  [KARO_COLOR_STRONG_PURPLE] =             {0x99, 0x22, 0x88, 0xff},
  [KARO_COLOR_STRONG_PINK] =               {0xee, 0x00, 0x77, 0xff},

  [KARO_COLOR_DARK_RED] =                  {0x88, 0x22, 0x22, 0xff},
  [KARO_COLOR_DARK_ORANGE] =               {0x99, 0x55, 0x00, 0xff},
  [KARO_COLOR_DARK_YELLOW] =               {0x99, 0x88, 0x00, 0xff},
  [KARO_COLOR_DARK_GREEN] =                {0x66, 0x77, 0x11, 0xff},
  [KARO_COLOR_DARK_GREEN_BLUE] =           {0x33, 0x66, 0x44, 0xff},
  [KARO_COLOR_DARK_CYAN] =                 {0x00, 0x66, 0x88, 0xff},
  [KARO_COLOR_DARK_BLUE] =                 {0x00, 0x44, 0x77, 0xff},
  [KARO_COLOR_DARK_VIOLETT] =              {0x33, 0x22, 0x55, 0xff},
  [KARO_COLOR_DARK_PURPLE] =               {0x55, 0x11, 0x44, 0xff},
  [KARO_COLOR_DARK_PINK] =                 {0x88, 0x00, 0x44, 0xff},

  [KARO_COLOR_WOOD] =                      {0x44, 0x22, 0x11, 0xff},
  [KARO_COLOR_CARAMEL] =                   {0x77, 0x44, 0x00, 0xff},
  [KARO_COLOR_MANGO] =                     {0xff, 0xcc, 0x00, 0xff},
  [KARO_COLOR_GRASS] =                     {0x77, 0xbb, 0x33, 0xff},
  [KARO_COLOR_FOREST] =                    {0x00, 0x44, 0x11, 0xff},
  [KARO_COLOR_OLIVE] =                     {0x77, 0x99, 0x66, 0xff},
  [KARO_COLOR_OCEAN] =                     {0x00, 0x44, 0x99, 0xff},
  [KARO_COLOR_BLUEBERRY] =                 {0x55, 0x44, 0x66, 0xff},
  [KARO_COLOR_LIPSTICK] =                  {0xaa, 0x00, 0x33, 0xff},
  [KARO_COLOR_PIG] =                       {0xff, 0x88, 0x88, 0xff},

  [KARO_COLOR_PALETTE_COUNT] =             {0xff, 0xff, 0x00, 0x00},

  [KARO_COLOR_TRANSPARENT] =               {0xff, 0xff, 0x00, 0x00},
  [KARO_COLOR_FOREGROUND] =                {0x00, 0xff, 0xff, 0xff},
  
  [KARO_COLOR_TEST] =                      {0x80, 0x80, 0x80, 0x80},
  [KARO_COLOR_TOOLS_BACKGROUND_LIGHT] =    {0xe8, 0xe8, 0xe8, 0xff},
  [KARO_COLOR_TOOLS_BACKGROUND_DARK] =     {0x38, 0x38, 0x38, 0xff},
  [KARO_COLOR_SELECT_STROKE] =             {0xff, 0x00, 0xff, 0x55},
  [KARO_COLOR_SELECT_FILL] =               {0xff, 0x00, 0xff, 0x18},
  [KARO_COLOR_HOVER] =                     {0x00, 0xff, 0xff, 0x66},
  [KARO_COLOR_START] =                     {0x00, 0xff, 0x66, 0x66},
  [KARO_COLOR_CROSSHAIR] =                 {0xff, 0x88, 0x00, 0xff},
  [KARO_COLOR_PAGE_BOUNDARIES] =           {0x00, 0xff, 0xff, 0x80},
  [KARO_COLOR_TEXT_CURSOR] =               {0xcc, 0x22, 0x00, 0x66},
  [KARO_COLOR_ADD_MASK] =                  {0x00, 0x00, 0x00, 0xff},
  [KARO_COLOR_SUB_MASK] =                  {0xff, 0xaa, 0xaa, 0x44},
  [KARO_COLOR_GRID_LIGHT] =                {0x33, 0x33, 0x44, 0x66},
  [KARO_COLOR_GRID_MEDIUM] =               {0x22, 0x22, 0x33, 0xaa},
  [KARO_COLOR_GRID_STRONG] =               {0x00, 0x00, 0x11, 0xcc},
  [KARO_COLOR_RULER_NUMBER] =              {0x00, 0x66, 0xbb, 0xff},
  [KARO_COLOR_SYMBOL_EDIT_INNER_FOCUS] =   {0x00, 0x88, 0x00, 0x22},
  [KARO_COLOR_SYMBOL_EDIT_OUTER_FOCUS] =   {0xff, 0x66, 0x66, 0x22},
  [KARO_COLOR_TRANSPARENCY_CHECKERBOARD] = {0x99, 0x99, 0x66, 0x22},
  [KARO_COLOR_DOCUMENT_BOUNDS] =           {0x77, 0x66, 0x88, 0x11},
  [KARO_COLOR_EXPORT_BOUNDS] =             {0xe0, 0xe0, 0xe0, 0xff},
  [KARO_COLOR_NO_CONTENT] =                {0x00, 0x00, 0x00, 0x30},
  [KARO_COLOR_BUTTON_BG_LIGHT] =           {0x55, 0x55, 0x55, 0xff},
  [KARO_COLOR_BUTTON_BG_DARK] =            {0x44, 0x44, 0x44, 0xff},
  [KARO_COLOR_BUTTON_BG_VERY_DARK] =       {0x22, 0x22, 0x22, 0xff},
  [KARO_COLOR_SYMBOL_BG_LIGHT] =           {0xc0, 0xc0, 0xc0, 0xff},
  [KARO_COLOR_SYMBOL_BG_DARK] =            {0x90, 0x90, 0x90, 0xff},
  [KARO_COLOR_SYMBOL_BG_VERY_DARK] =       {0x70, 0x70, 0x70, 0xff},
};
float karo_ColorsRGBAFloat[KARO_COLOR_COUNT][4];



uint8 karo_ColorsCMYKUInt8[KARO_COLOR_COUNT][4] = {
  [KARO_COLOR_BLACK] =                     {  0,   0,   0, 100},
  [KARO_COLOR_GREY_85] =                   {  0,   0,   0,  85},
  [KARO_COLOR_GREY_75] =                   {  0,   0,   0,  75},
  [KARO_COLOR_GREY_65] =                   {  0,   0,   0,  65},
  [KARO_COLOR_GREY_50] =                   {  0,   0,   0,  50},
  [KARO_COLOR_GREY_35] =                   {  0,   0,   0,  35},
  [KARO_COLOR_GREY_25] =                   {  0,   0,   0,  25},
  [KARO_COLOR_GREY_15] =                   {  0,   0,   0,  15},
  [KARO_COLOR_WHITE] =                     {  0,   0,   0,   0},
  [KARO_COLOR_BLACK_BRILLIANT] =           {100,   0,   0, 100},

  [KARO_COLOR_LIGHT_RED] =                 {  0,  45,  40,   0},
  [KARO_COLOR_LIGHT_ORANGE] =              {  0,  25,  50,   0},
  [KARO_COLOR_LIGHT_YELLOW] =              {  0,   0,  50,   0},
  [KARO_COLOR_LIGHT_GREEN] =               { 20,   0,  50,   0},
  [KARO_COLOR_LIGHT_GREEN_BLUE] =          { 35,   0,  35,   0},
  [KARO_COLOR_LIGHT_CYAN] =                { 50,   0,   0,   0},
  [KARO_COLOR_LIGHT_BLUE] =                { 50,  25,   0,   0},
  [KARO_COLOR_LIGHT_VIOLETT] =             { 45,  45,   0,   0},
  [KARO_COLOR_LIGHT_PURPLE] =              { 25,  50,   0,   0},
  [KARO_COLOR_LIGHT_PINK] =                {  0,  50,   0,   0},
  
  [KARO_COLOR_STRONG_RED] =                {  0,  90,  80,   0},
  [KARO_COLOR_STRONG_ORANGE] =             {  0,  50, 100,   0},
  [KARO_COLOR_STRONG_YELLOW] =             {  0,   0, 100,   0},
  [KARO_COLOR_STRONG_GREEN] =              { 40,   0, 100,   0},
  [KARO_COLOR_STRONG_GREEN_BLUE] =         { 70,   0,  70,   0},
  [KARO_COLOR_STRONG_CYAN] =               {100,   0,   0,   0},
  [KARO_COLOR_STRONG_BLUE] =               {100,  50,   0,   0},
  [KARO_COLOR_STRONG_VIOLETT] =            { 90,  90,   0,   0},
  [KARO_COLOR_STRONG_PURPLE] =             { 50, 100,   0,   0},
  [KARO_COLOR_STRONG_PINK] =               {  0, 100,   0,   0},

  [KARO_COLOR_DARK_RED] =                  {  0,  90,  80,  50},
  [KARO_COLOR_DARK_ORANGE] =               {  0,  50, 100,  50},
  [KARO_COLOR_DARK_YELLOW] =               {  0,   0, 100,  50},
  [KARO_COLOR_DARK_GREEN] =                { 40,   0, 100,  50},
  [KARO_COLOR_DARK_GREEN_BLUE] =           { 70,   0,  70,  50},
  [KARO_COLOR_DARK_CYAN] =                 {100,   0,   0,  50},
  [KARO_COLOR_DARK_BLUE] =                 {100,  50,   0,  50},
  [KARO_COLOR_DARK_VIOLETT] =              { 90,  90,   0,  50},
  [KARO_COLOR_DARK_PURPLE] =               { 50, 100,   0,  50},
  [KARO_COLOR_DARK_PINK] =                 {  0, 100,   0,  50},

  [KARO_COLOR_WOOD] =                      { 20,  70,  80,  80},
  [KARO_COLOR_CARAMEL] =                   { 10,  60, 100,  60},
  [KARO_COLOR_MANGO] =                     {  0,  20, 100,   0},
  [KARO_COLOR_GRASS] =                     { 60,   0, 100,   0},
  [KARO_COLOR_FOREST] =                    { 80,   0, 100,  70},
  [KARO_COLOR_OLIVE] =                     { 60,  30,  70,   0},
  [KARO_COLOR_OCEAN] =                     {100,  75,   0,   0},
  [KARO_COLOR_BLUEBERRY] =                 { 60,  60,   0,  50},
  [KARO_COLOR_LIPSTICK] =                  {  0, 100,  50,  30},
  [KARO_COLOR_PIG] =                       {  0,  60,  30,   0},

  [KARO_COLOR_PALETTE_COUNT] =             {0, 0, 0, 0},

  [KARO_COLOR_TRANSPARENT] =               {0, 0, 0, 0},
  [KARO_COLOR_FOREGROUND] =                {0, 0, 0, 0},
  
  [KARO_COLOR_TEST] =                      {0, 0, 0, 0},
  [KARO_COLOR_TOOLS_BACKGROUND_LIGHT] =    {0, 0, 0, 0},
  [KARO_COLOR_TOOLS_BACKGROUND_DARK] =     {0, 0, 0, 0},
  [KARO_COLOR_SELECT_STROKE] =             {0, 0, 0, 0},
  [KARO_COLOR_SELECT_FILL] =               {0, 0, 0, 0},
  [KARO_COLOR_HOVER] =                     {0, 0, 0, 0},
  [KARO_COLOR_START] =                     {0, 0, 0, 0},
  [KARO_COLOR_CROSSHAIR] =                 {0, 0, 0, 0},
  [KARO_COLOR_PAGE_BOUNDARIES] =           {0, 0, 0, 0},
  [KARO_COLOR_TEXT_CURSOR] =               {0, 0, 0, 0},
  [KARO_COLOR_ADD_MASK] =                  {0, 0, 0, 0},
  [KARO_COLOR_SUB_MASK] =                  {0, 0, 0, 0},
  [KARO_COLOR_GRID_LIGHT] =                {0, 0, 0, 15},
  [KARO_COLOR_GRID_MEDIUM] =               {0, 0, 0, 25},
  [KARO_COLOR_GRID_STRONG] =               {0, 0, 0, 40},
  [KARO_COLOR_RULER_NUMBER] =              {0, 0, 0, 0},
  [KARO_COLOR_SYMBOL_EDIT_INNER_FOCUS] =   {0, 0, 0, 0},
  [KARO_COLOR_SYMBOL_EDIT_OUTER_FOCUS] =   {0, 0, 0, 0},
  [KARO_COLOR_TRANSPARENCY_CHECKERBOARD] = {0, 0, 0, 0},
  [KARO_COLOR_DOCUMENT_BOUNDS] =           {0, 0, 0, 0},
  [KARO_COLOR_EXPORT_BOUNDS] =             {0, 0, 0, 0},
  [KARO_COLOR_NO_CONTENT] =                {0, 0, 0, 0},
  [KARO_COLOR_BUTTON_BG_LIGHT] =           {0, 0, 0, 0},
  [KARO_COLOR_BUTTON_BG_DARK] =            {0, 0, 0, 0},
  [KARO_COLOR_BUTTON_BG_VERY_DARK] =       {0, 0, 0, 0},
  [KARO_COLOR_SYMBOL_BG_LIGHT] =           {0, 0, 0, 0},
  [KARO_COLOR_SYMBOL_BG_DARK] =            {0, 0, 0, 0},
  [KARO_COLOR_SYMBOL_BG_VERY_DARK] =       {0, 0, 0, 0},
};
float karo_ColorsCMYKFloat[KARO_COLOR_COUNT][4];



KARO_DEF void karoStartupColors() {
  float* outPtr;
  uint8* inPtr;
  
  // Convert all uint8 RGBA values to float
  outPtr = karo_ColorsRGBAFloat[0];
  inPtr  = karo_ColorsRGBAUInt8[0];
  for(size_t i = 0; i < KARO_COLOR_COUNT; ++i) {
    NAColor color;
    naFillColorWithSRGBu8v(&color, inPtr, NA_FALSE);
    naFillSRGBAWithColor(outPtr, &color);
    inPtr += 4;
    outPtr += 4;
  }

  // Convert all uint8 CMYK values to float
  outPtr = karo_ColorsCMYKFloat[0];
  inPtr  = karo_ColorsCMYKUInt8[0];
  for(size_t i = 0; i < KARO_COLOR_COUNT; ++i) {
    outPtr[0] = (float)inPtr[0] * .01f;
    outPtr[1] = (float)inPtr[1] * .01f;
    outPtr[2] = (float)inPtr[2] * .01f;
    outPtr[3] = (float)inPtr[3] * .01f;
    inPtr += 4;
    outPtr += 4;
  }
}



KARO_DEF void karoShutdownColors() {
  // nothing to do.
}



KARO_DEF const uint8* karoGetColorRGBAUInt8(KaroColorId colorId)
{
  #ifndef NDEBUG
    if(colorId >= KARO_COLOR_COUNT)
      karoCrash("colorId out of bounds.");
  #endif
  return karo_ColorsRGBAUInt8[colorId];
}



KARO_DEF const uint8* karoGetColorCMYKUInt8(KaroColorId colorId)
{
  #ifndef NDEBUG
    if(colorId >= KARO_COLOR_COUNT)
      karoCrash("colorId out of bounds.");
  #endif
  return karo_ColorsCMYKUInt8[colorId];
}




KARO_DEF const float* karoGetColorRGBA(KaroColorId colorId) {
  #ifndef NDEBUG
    if(colorId >= KARO_COLOR_COUNT)
      karoCrash("colorId out of bounds.");
  #endif
  return karo_ColorsRGBAFloat[colorId];
}



KARO_DEF const float* karoGetColorCMYK(KaroColorId colorId) {
  #ifndef NDEBUG
    if(colorId >= KARO_COLOR_COUNT)
      karoCrash("colorId out of bounds.");
  #endif
  return karo_ColorsCMYKFloat[colorId];
}



KARO_DEF const NAUTF8Char* karoGetColorName(KaroColorId colorId) {
  #ifndef NDEBUG
    if(colorId >= KARO_COLOR_PALETTE_COUNT)
      karoCrash("colorId out of bounds.");
  #endif
  return karoTranslate(KaroColorName00 + (uint32)colorId);
}



KARO_DEF NAUTF8Char* karoNewStringWithColor(KaroColorId colorId) {
  NAUTF8Char* string;
  if(colorId < 50) {string = naAllocSprintf(NA_TRUE, "%d", (int)colorId);}
  else if(colorId == KARO_COLOR_TRANSPARENT) {string = naAllocSprintf(NA_TRUE, "no");}
  else if(colorId == KARO_COLOR_FOREGROUND) {string = naAllocSprintf(NA_TRUE, "fg");}
  else{
    string = naAllocSprintf(NA_TRUE, "%d", (int)colorId);
    #ifndef NDEBUG
      karoError("Invalid color");
    #endif
  }
  return string;
}



KARO_DEF KaroColorId karoParseColor(NAString* token) {
  KaroColorId colorId = 0;
  if(naIsStringEmpty(token)) {
    colorId = 20;
  }else if(naEqualStringToUTF8CString(token, "fg", NA_TRUE)) {
    colorId = KARO_COLOR_FOREGROUND;
  }else if(naEqualStringToUTF8CString(token, "no", NA_TRUE)) {
    colorId = KARO_COLOR_TRANSPARENT;
  }else{
    colorId = (KaroColorId)naParseStringu64(token);
    if(colorId >= KARO_COLOR_PALETTE_COUNT) {colorId = 20;}
  }
  return colorId;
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
