
#include "KaroTXTContext.h"

#include "NAMath/NACoord.h"
#include "NAMath/NAVectorAlgebra.h"
#include "NAStruct/NAArray.h"
#include "NAStruct/NAStack.h"
#include "NAUtility/NAFile.h"

#include "KaroOutputContext.h"



struct KaroTXTContextData{
  NARect canvasRect;
  NAUTF8Char* data;
  NARecti64 documentRect;
  NAStack stack;
  int64 charWidth;
  int64 prefixLength;
  size_t fullsize;
};



void* karoAllocTXTContextData(void* systemContext) {
  NA_UNUSED(systemContext);
  KaroTXTContextData* txtContextData = naAlloc(KaroTXTContextData);
  
  txtContextData->data = NA_NULL;
  naInitStack(&txtContextData->stack, sizeof(NAMat33d), 0, 0);
  double* newmat = naPushStack(&txtContextData->stack);
  naFillM33dRowFirst(newmat, 1., 0, 0, 0, 1., 0, 0, 0, 1.);
  
  return txtContextData; 
}



void karoDeallocTXTContextData(void* contextData) {
  KaroTXTContextData* txtContextData = (KaroTXTContextData*)contextData;
  if(txtContextData->data) {naFree(txtContextData->data);}
  naClearStack(&txtContextData->stack);
}



void karoActivateTXT(KaroOutputContext* context, NARect canvasRect) {
  KaroTXTContextData* txtContextData = karoGetTXTContextData(context);
  txtContextData->canvasRect = canvasRect;
}



void karoDeactivateTXT(KaroOutputContext* context) {
  NA_UNUSED(context);
}



void karoStartTXTPage(const KaroOutputContext* context, NARect projectionRect, float* backingColor) {
  NA_UNUSED(projectionRect);
  NA_UNUSED(backingColor);
  KaroTXTContextData* txtContextData = karoGetTXTContextData(context);
  int64 lineHeight = karoGetOutputContextLineHeight(context);
  NASize hakaSize = karoGetOutputContextHakaSize(context);

  double hcompress = hakaSize.width;
  double vcompress;
  if(karoGetOutputContextCompressHeight(context)) {
    vcompress = hakaSize.height * lineHeight;
  }else{
    vcompress = hakaSize.height;
  }
  
  txtContextData->documentRect = naMakeRecti64Combination(
    naMakePosi64(
      (int64)naFloor(txtContextData->canvasRect.pos.x / hcompress),
      (int64)naFloor(txtContextData->canvasRect.pos.y / vcompress)),
    naMakePosi64(
      (int64)naCeil(naGetRectEndX(txtContextData->canvasRect) / hcompress),
      (int64)naCeil(naGetRectEndY(txtContextData->canvasRect) / vcompress)));

  txtContextData->charWidth = txtContextData->documentRect.size.width + 1;
  KaroCommentType commentType = karoGetOutputContextComments(context);
  txtContextData->prefixLength = 0;
  int64 trailingChars = 0;
  switch(commentType) {
  case KARO_COMMENT_TYPE_NONE:
    txtContextData->prefixLength = 0;
    break;
  case KARO_COMMENT_TYPE_DOUBLE_SLASH:
    txtContextData->prefixLength = 3;
    break;
  case KARO_COMMENT_TYPE_TRIPLE_SLASH:
    txtContextData->prefixLength = 4;
    break;
  case KARO_COMMENT_TYPE_SLASH_STAR:
    txtContextData->prefixLength = 3;
    trailingChars = 4;
    break;
  case KARO_COMMENT_TYPE_SLASH_DOUBLE_STAR:
    txtContextData->prefixLength = 4;
    trailingChars = 4;
    break;
  case KARO_COMMENT_TYPE_SLASH_STAR_EXCLAMATION:
    txtContextData->prefixLength = 4;
    trailingChars = 4;
    break;
  case KARO_COMMENT_TYPE_HASH:
    txtContextData->prefixLength = 2;
    break;
  case KARO_COMMENT_TYPE_PERCENT:
    txtContextData->prefixLength = 2;
    break;
  case KARO_COMMENT_TYPE_EXCLAMATION:
    txtContextData->prefixLength = 2;
    break;
  case KARO_COMMENT_TYPE_REM:
    txtContextData->prefixLength = 4;
    break;
  case KARO_COMMENT_TYPE_APOSTROPH:
    txtContextData->prefixLength = 2;
    break;
  default:
    break;
  }
  
  txtContextData->charWidth += txtContextData->prefixLength;
  txtContextData->fullsize = (size_t)(txtContextData->charWidth * txtContextData->documentRect.size.height * (int64)sizeof(NAUTF8Char) + trailingChars);

  txtContextData->data = naMalloc(txtContextData->fullsize);
  naSetn(txtContextData->data, (size_t)txtContextData->charWidth * (size_t)txtContextData->documentRect.size.height * sizeof(NAUTF8Char), ' ');
  for(int64 y = 0; y < txtContextData->documentRect.size.height; ++y) {
    switch(commentType) {
    case KARO_COMMENT_TYPE_NONE:
      break;
    case KARO_COMMENT_TYPE_DOUBLE_SLASH:
        txtContextData->data[y * txtContextData->charWidth + 0] = '/';
        txtContextData->data[y * txtContextData->charWidth + 1] = '/';
      break;
    case KARO_COMMENT_TYPE_TRIPLE_SLASH:
        txtContextData->data[y * txtContextData->charWidth + 0] = '/';
        txtContextData->data[y * txtContextData->charWidth + 1] = '/';
        txtContextData->data[y * txtContextData->charWidth + 2] = '/';
      break;
    case KARO_COMMENT_TYPE_SLASH_STAR:
        if(y == 0) {txtContextData->data[y * txtContextData->charWidth + 0] = '/';}
        txtContextData->data[y * txtContextData->charWidth + 1] = '*';
      break;
    case KARO_COMMENT_TYPE_SLASH_DOUBLE_STAR:
        if(y == 0) {txtContextData->data[y * txtContextData->charWidth + 0] = '/';}
        txtContextData->data[y * txtContextData->charWidth + 1] = '*';
        if(y == 0) {txtContextData->data[y * txtContextData->charWidth + 2] = '*';}
      break;
    case KARO_COMMENT_TYPE_SLASH_STAR_EXCLAMATION:
        if(y == 0) {txtContextData->data[y * txtContextData->charWidth + 0] = '/';}
        txtContextData->data[y * txtContextData->charWidth + 1] = '*';
        if(y == 0) {txtContextData->data[y * txtContextData->charWidth + 2] = '!';}
      break;
    case KARO_COMMENT_TYPE_HASH:
        txtContextData->data[y * txtContextData->charWidth + 0] = '#';
      break;
    case KARO_COMMENT_TYPE_PERCENT:
        txtContextData->data[y * txtContextData->charWidth + 0] = '%';
      break;
    case KARO_COMMENT_TYPE_EXCLAMATION:
        txtContextData->data[y * txtContextData->charWidth + 0] = '!';
      break;
    case KARO_COMMENT_TYPE_REM:
        txtContextData->data[y * txtContextData->charWidth + 0] = 'R';
        txtContextData->data[y * txtContextData->charWidth + 1] = 'E';
        txtContextData->data[y * txtContextData->charWidth + 2] = 'M';
      break;
    case KARO_COMMENT_TYPE_APOSTROPH:
        txtContextData->data[y * txtContextData->charWidth + 0] = '`';
      break;
    default:
      break;
    }
    txtContextData->data[y * txtContextData->charWidth + txtContextData->charWidth - 1] = '\n';
  }
  if(commentType == KARO_COMMENT_TYPE_SLASH_STAR
    || commentType == KARO_COMMENT_TYPE_SLASH_DOUBLE_STAR
    || commentType == KARO_COMMENT_TYPE_SLASH_STAR_EXCLAMATION)
  {
    txtContextData->data[txtContextData->documentRect.size.height * txtContextData->charWidth + 0] = ' ';
    txtContextData->data[txtContextData->documentRect.size.height * txtContextData->charWidth + 1] = '*';
    txtContextData->data[txtContextData->documentRect.size.height * txtContextData->charWidth + 2] = '/';
    txtContextData->data[txtContextData->documentRect.size.height * txtContextData->charWidth + 3] = '\n';
  }

  karoStartTXTGroup(
    context,
    naMakePos(-(txtContextData->canvasRect.pos.x) * naInv(hcompress), (naGetRectEndY(txtContextData->canvasRect)) * naInv(vcompress)),
    0.,
    naMakeSizeE(naInv(hcompress), -naInv(vcompress)));
}



void karoEndTXTPage(const KaroOutputContext* context) {
  karoEndTXTGroup(context);
}



void karoEmitTXTToFile(const KaroOutputContext* context, NAFile* file) {
  KaroTXTContextData* txtContextData = karoGetTXTContextData(context);
  naWriteFileBytes(file, txtContextData->data, (fsize_t)txtContextData->fullsize);
}



void karoEmitTXTToBuffer(const KaroOutputContext* context, NABuffer* buffer) {
  KaroTXTContextData* txtContextData = karoGetTXTContextData(context);
  NABufferIterator iter = naMakeBufferModifier(buffer);
  naWriteBufferBytes(&iter, txtContextData->data, txtContextData->fullsize);
  naClearBufferIterator(&iter);
}



void karoEmitTXTToPixelBuffer(const KaroOutputContext* context, KaroPixelBuffer* buffer) {
  NA_UNUSED(context);
  NA_UNUSED(buffer);
  #ifndef NDEBUG
    karoError("This function is not possible with TXT");
  #endif
}



void karoStartTXTGroup(const KaroOutputContext* context, NAPos shift, double rotate, NASize scale) {  
  NA_UNUSED(rotate);
  
  KaroTXTContextData* txtContextData = karoGetTXTContextData(context);
  double* curmat = naTopStack(&txtContextData->stack);
  NAMat33d transmat;
  double* newmat = naPushStack(&txtContextData->stack);
  naTranslateM33d(transmat, curmat, shift.x, shift.y);
  naScaleM33d(newmat, transmat, scale.width, scale.height);
  
  NAVec2d testvec1;
  naFillV2WithM33Origin(testvec1, curmat);
  NAVec2d testvec2;
  naFillV2WithM33Origin(testvec2, newmat);
  NAMat33d testmat;
  naScaleM33d(testmat, transmat, scale.width, scale.height);
}



void karoEndTXTGroup(const KaroOutputContext* context) {
  KaroTXTContextData* txtContextData = karoGetTXTContextData(context);
  naPopStack(&txtContextData->stack);
}



void karoActivateTXTStrokeColor(const KaroOutputContext* context) {
  NA_UNUSED(context);
}


void karoActivateTXTFillColor(const KaroOutputContext* context) {
  NA_UNUSED(context);
}



void karoActivateTXTLineWidth(const KaroOutputContext* context) {
  NA_UNUSED(context);
}



void karoDrawTXTLine(const KaroOutputContext* context, NAPos pos1, NAPos pos2) {
  KaroTXTContextData* txtContextData = karoGetTXTContextData(context);
  double* curmat = naTopStack(&txtContextData->stack);
  NAVec2d pos1v = {pos1.x, pos1.y};
  NAVec2d pos2v = {pos2.x, pos2.y};
  NAVec2d coord1;
  NAVec2d coord2;
  naFillV2WithM33Coord2(coord1, curmat, pos1v);
  naFillV2WithM33Coord2(coord2, curmat, pos2v);
  NAPosi64 indexPos1 = naMakePosi64(
    (int64)naRound(coord1[0]),
    (int64)naRound(coord1[1]));
  NAPosi64 indexPos2 = naMakePosi64(
    (int64)naRound(coord2[0]),
    (int64)naRound(coord2[1]));
  
  NAUTF8Char endchar;
  double lineang = naAtan2((double)(indexPos1.y - indexPos2.y), (double)(indexPos2.x - indexPos1.x));
  
  lineang += NA_PI / 8.;
  while(lineang < 0.) {lineang += NA_PI;}
  while(lineang > NA_PI) {lineang -= NA_PI;}
  if(lineang < 1. * NA_PI / 4.) {endchar = '-';}
  else if(lineang < 2. * NA_PI / 4.) {endchar = '/';}
  else if(lineang < 3. * NA_PI / 4.) {endchar = '|';}
  else {endchar = '\\';}
  
  NAArray bresenham;
  naInitArrayWithBresenhamLine(&bresenham, indexPos1, indexPos2);
  NAPosi64 prevPos = naMakePosi64Zero();
  for(size_t i = 0; i < naGetArrayCount(&bresenham); ++i) {
    const NAPosi64* curPos = naGetArrayElementConst(&bresenham, i);
    if(curPos->x < 0 || curPos->x >= txtContextData->charWidth - 1) {
//      printf("X");
    }else if(curPos->y < 0 || curPos->y >= txtContextData->documentRect.size.height) {
//      printf("Y");
    }else{
      NAUTF8Char curchar;
      if(i == 0) {curchar = endchar;
      }else if(i == naGetArrayCount(&bresenham) - 1) {curchar = endchar;
      }else if((prevPos.x < curPos->x) && (prevPos.y < curPos->y)) { curchar = '\\';
      }else if((prevPos.x > curPos->x) && (prevPos.y > curPos->y)) { curchar = '\\';      
      }else if((prevPos.x < curPos->x) && (prevPos.y > curPos->y)) { curchar = '/';
      }else if((prevPos.x > curPos->x) && (prevPos.y < curPos->y)) { curchar = '/';
      }else if(prevPos.x == curPos->x) { curchar = '|';
      }else if(prevPos.y == curPos->y) { curchar = '-';
      }else{
        curchar = '+';
      }
      NAUTF8Char presentchar = txtContextData->data[curPos->y * txtContextData->charWidth + curPos->x + txtContextData->prefixLength];
      if(presentchar == '-' || presentchar == '\\' || presentchar == '|' || presentchar == '/') {
        curchar = '+';
      }
      if(presentchar != 'A' && presentchar != '>' && presentchar != 'V' && presentchar != '<') {
        txtContextData->data[curPos->y * txtContextData->charWidth + curPos->x + txtContextData->prefixLength] = curchar;
      }
      prevPos = *curPos;
    }
  }
  naClearArray(&bresenham);
}



void karoDrawTXTTriangle(const KaroOutputContext* context, NAPos pos1, NAPos pos2, NAPos pos3) {
  KaroTXTContextData* txtContextData = karoGetTXTContextData(context);
  double* curmat = naTopStack(&txtContextData->stack);

  NAPos middlepos = naMakePos((pos2.x + pos3.x) / 2., (pos2.y + pos3.y) / 2.);

  NAUTF8Char arrowchar;
  double lineang = naAtan2(-(middlepos.y - pos1.y), middlepos.x - pos1.x);
  lineang += NA_PI / 4.;
  while(lineang < -NA_PI) {lineang += 2. * NA_PI;}
  while(lineang > NA_PI) {lineang -= 2. * NA_PI;}
  if(lineang < -NA_PI / 2.) {arrowchar = '>';}
  else if(lineang < 0) {arrowchar = 'V';}
  else if(lineang < NA_PI / 2.) {arrowchar = '<';}
  else {arrowchar = 'A';}

//  NAVec2d pos1v = {(pos1.x + middlepos.x) / 2., (pos1.y + middlepos.y) / 2.};
  NAVec2d pos1v = {pos1.x, pos1.y};
  NAVec2d coord1;
  naFillV2WithM33Coord2(coord1, curmat, pos1v);
  NAPosi64 indexPos1 = naMakePosi64(
    (int64)naRound(coord1[0]),
    (int64)naRound(coord1[1]));

  txtContextData->data[indexPos1.y * txtContextData->charWidth + indexPos1.x + txtContextData->prefixLength] = arrowchar;
}



void karoDrawTXTRect(const KaroOutputContext* context, NABorder2D border) {
  NAPos point1 = naMakePos(border.begin1,  border.end2);
  NAPos point2 = naMakePos(border.end1, border.end2);
  NAPos point3 = naMakePos(border.end1, border.begin2);
  NAPos point4 = naMakePos(border.begin1,  border.begin2);
  karoDrawTXTLine(context, point1, point2);
  karoDrawTXTLine(context, point2, point3);
  karoDrawTXTLine(context, point3, point4);
  karoDrawTXTLine(context, point4, point1);
}



void karoDrawTXTCircle(const KaroOutputContext* context, NAPos center, double radius, double startAng, double endAng) {
  NA_UNUSED(context);
  NA_UNUSED(center);
  NA_UNUSED(radius);
  NA_UNUSED(startAng);
  NA_UNUSED(endAng);
  #ifndef NDEBUG
    karoError("Should not be called");
  #endif
}



void karoDrawTXTString(const KaroOutputContext* context, NAString* string) {
  KaroTXTContextData* txtContextData = karoGetTXTContextData(context);
  size_t len = naGetStringByteSize(string);
  const NAUTF8Char* charptr = naGetStringUTF8Pointer(string);
  
  double* curmat = naTopStack(&txtContextData->stack);
  NAVec2d coord;
  naFillV2WithM33Origin(coord, curmat);
  while(len) {
    if(*charptr < 32 || *charptr >= 127) {
//      printf("A");
    }else if((int64)naRound(coord[0]) < 0 || (int64)naRound(coord[0]) >= txtContextData->charWidth - 1) {
//      printf("X");
    }else if((int64)naRound(coord[1]) < 0 || (int64)naRound(coord[1]) >= txtContextData->documentRect.size.height) {
//      printf("Y");
    }else{
      txtContextData->data[(int64)naRound(coord[1]) * txtContextData->charWidth + (int64)naRound(coord[0]) + txtContextData->prefixLength] = *charptr;
    }
    coord[0]++;
    charptr++;
    len--;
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
