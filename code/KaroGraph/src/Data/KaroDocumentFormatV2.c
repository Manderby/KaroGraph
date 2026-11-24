
#include "../Business/KaroDocument.h"

#include "NAStruct/NABuffer.h"
#include "NAStruct/NAList.h"
#include "NAStruct/NATree.h"

#include "../Application/KaroMath.h"
#include "KaroDocumentError.h"
#include "KaroDocumentFormatV3.h"



// This conversion actually works for both version 1 and 2.



#define KARO_DOCV2_TOC_TYPE_PAGE_TABLE 1

KARO_HDEF NAByte karo_ConvertV2ToV3Line(NAByte indata) {
  NAByte outdata;
  switch(indata % 16) {
    case  0: outdata = 0; break;
    case  1: outdata = KARO_DOCV3_LINE_T; break;
    case  2: outdata = KARO_DOCV3_LINE_R; break;
    case  3: outdata = KARO_DOCV3_LINE_T | KARO_DOCV3_LINE_R; break;
    case  4: outdata = KARO_DOCV3_LINE_B; break;
    case  5: outdata = KARO_DOCV3_LINE_T | KARO_DOCV3_LINE_B; break;
    case  6: outdata = KARO_DOCV3_LINE_R | KARO_DOCV3_LINE_B; break;
    case  7: outdata = KARO_DOCV3_LINE_T | KARO_DOCV3_LINE_R | KARO_DOCV3_LINE_B; break;
    case  8: outdata = KARO_DOCV3_LINE_L; break;
    case  9: outdata = KARO_DOCV3_LINE_T | KARO_DOCV3_LINE_L; break;
    case 10: outdata = KARO_DOCV3_LINE_R | KARO_DOCV3_LINE_L; break;
    case 11: outdata = KARO_DOCV3_LINE_T | KARO_DOCV3_LINE_R | KARO_DOCV3_LINE_L; break;
    case 12: outdata = KARO_DOCV3_LINE_B | KARO_DOCV3_LINE_L; break;
    case 13: outdata = KARO_DOCV3_LINE_T | KARO_DOCV3_LINE_B | KARO_DOCV3_LINE_L; break;
    case 14: outdata = KARO_DOCV3_LINE_R | KARO_DOCV3_LINE_B | KARO_DOCV3_LINE_L; break;
    case 15: outdata = KARO_DOCV3_LINE_T | KARO_DOCV3_LINE_R | KARO_DOCV3_LINE_B | KARO_DOCV3_LINE_L; break;
    default: outdata = 0; break;
  }
  return outdata;
}



KARO_HDEF void karo_PlaceDocV2DataInV3Tree(NATreeIterator* treeiter, NAByte symbolId, NAPosi64 curPos) {
  NAPos searchpos = karoMakePosWithPosi64(curPos);
  int64 chunkSize = KARO_DOCV3_CHUNKSIZE;
  
  naAddTreeKeyConst(treeiter, &searchpos, &chunkSize, NA_FALSE);

  KaroDocV3ChunkData* chunkData = naGetTreeCurLeafMutable(treeiter);
  NAPos origin = *(NAPos*)naGetTreeCurLeafKey(treeiter);
  NAPosi64 origini = karoMakePosi64WithPosRound(origin);
  chunkData->data[(curPos.y - origini.y) * KARO_DOCV3_CHUNKSIZE + (curPos.x - origini.x)] = symbolId;
}



KARO_DEF void karoReadDocV2FromBuffer(KaroDocument* doc, NABufferIterator* iter, NAList* errorList) {

  KaroDocV3FileData* file3Data = karoAllocDocV3FileData();
  NATreeIterator symbolIter = naMakeTreeModifier(karoGetDocV3FileDataSymbols(file3Data));
  NATreeIterator lineIter = naMakeTreeModifier(karoGetDocV3FileDataLines(file3Data));

  // Read the document configuration
  uint16 flags = naReadBufferu16(iter);
  flags = flags;  // no warning
  uint32 noftocentries = naReadBufferu32(iter);
  uint64 pageTableAddr = 0;
  NABool unrecognizedtocs = NA_FALSE;
  for(uint32 i = 0; i < noftocentries; ++i) {
    uint32 toctype = naReadBufferu32(iter);
    int32 dummy = naReadBufferi32(iter);
    dummy = dummy;  // no warning
    uint64 tocaddr = naReadBufferu64(iter);
    if(toctype == KARO_DOCV2_TOC_TYPE_PAGE_TABLE) {
      pageTableAddr = tocaddr;
    }else{
      unrecognizedtocs = NA_TRUE;
    }
  }
  if(unrecognizedtocs) {
    naAddListLastMutable(errorList, karoAllocDocumentError(
      iter->lineNum,
      KARO_DOCERROR_UNREAD_CONTENTS,
      NA_NULL,
      NA_TRUE));
  }
  if(!pageTableAddr) {
    naAddListLastMutable(errorList, karoAllocDocumentError(
      iter->lineNum,
      KARO_DOCERROR_NO_PAGE_TABLE,
      NA_NULL,
      NA_TRUE));
  }
  
  // Jump to the data address and read the pages information
  naLocateBufferAbsolute(iter, (int64)pageTableAddr);
  uint32 nofpages = naReadBufferu32(iter);
  if(nofpages == 0) {
    naAddListLastMutable(errorList, karoAllocDocumentError(
      iter->lineNum,
      KARO_DOCERROR_NO_PAGES_FOUND,
      NA_NULL,
      NA_TRUE));
  }
  if(nofpages > 1) {
    naAddListLastMutable(errorList, karoAllocDocumentError(
      iter->lineNum,
      KARO_DOCERROR_VERSION_ONLY_1ST_PAGE_READ,
      NA_NULL,
      NA_FALSE));
  }

  // starting with fileformat version 2 (Hueslipapier Version 1.3), the lower
  // 8 Bits of the following 32 Bits denote the raster and grid type of a page.
  uint32 pageflags = naReadBufferu32(iter);
  karoSetDocV3FileRaster(file3Data, (HuepDocV3RasterType)(pageflags & 0xff));

  // Read the page.
  uint64 pageaddr = naReadBufferu64(iter);  
  naLocateBufferAbsolute(iter, (int64)pageaddr);
  
  // Read the page size
  NASizei32 karo;
  karo.width = naReadBufferi32(iter);
  karo.height = naReadBufferi32(iter);
  if((karo.width < 1) || (karo.height < 1)) {
    naAddListLastMutable(errorList, karoAllocDocumentError(
      iter->lineNum,
      KARO_DOCERROR_INVALID_PAGE_SIZE,
      NA_NULL,
      NA_TRUE));
  }
  if((karo.width > 127) || (karo.height > 127)) {
    naAddListLastMutable(errorList, karoAllocDocumentError(
      iter->lineNum,
      KARO_DOCERROR_PAGESIZE_MUST_BE_LESS_127,
      NA_NULL,
      NA_TRUE));
  }

  // Read the blocks information
  uint32 numblocks = naReadBufferu32(iter);
  if(numblocks < 1) {
    naAddListLastMutable(errorList, karoAllocDocumentError(
      iter->lineNum,
      KARO_DOCERROR_INVALID_BLOCK_COUNT,
      NA_NULL,
      NA_TRUE));
  }
  if(numblocks > 1) {
    naAddListLastMutable(errorList, karoAllocDocumentError(
      iter->lineNum,
      KARO_DOCERROR_ONLY_SINGLE_BLOCK_READ,
      NA_NULL,
      NA_FALSE));
  }
  
  // Read the blockRect
  NARecti64 blockRect;
  blockRect.pos.x = naReadBufferi32(iter);
  blockRect.pos.y = naReadBufferi32(iter);
  if((blockRect.pos.x != 0) || (blockRect.pos.y != 0)) {
    naAddListLastMutable(errorList, karoAllocDocumentError(
      iter->lineNum,
      KARO_DOCERROR_INVALID_BLOCK_OFFSET,
      NA_NULL,
      NA_TRUE));
  }
  blockRect.size.width = (int32)(naReadBufferu8(iter));
  blockRect.size.height = (int32)(naReadBufferu8(iter));
  if((blockRect.size.width == 0) || (blockRect.size.height == 0)) {
    naAddListLastMutable(errorList, karoAllocDocumentError(
      iter->lineNum,
      KARO_DOCERROR_INVALID_BLOCK_SIZE,
      NA_NULL,
      NA_TRUE));
  }
  
  uint64 blockAddr = naReadBufferu64(iter);
  naLocateBufferAbsolute(iter, (int64)blockAddr);
  
  NAByte* content = naMalloc(naGetSizei64IndexCount(blockRect.size) * sizeof(NAByte));
  naReadBufferBytes(iter, content, naGetSizei64IndexCount(blockRect.size));

  // Go through all data points and check if they are good.
  NABool allok = NA_TRUE;
  NAByte* dataPtr = content;
  NAPosi64 curPos = blockRect.pos;
  for(int v2 = 0; v2 < blockRect.size.height; v2++) {
    curPos.x = 0;
    for(int v1 = 0; v1 < blockRect.size.width; v1++) {
      if(*dataPtr > 0) {
        if(*dataPtr < 16) {
          karo_PlaceDocV2DataInV3Tree(&lineIter, karo_ConvertV2ToV3Line(*dataPtr), curPos);
        }else if(*dataPtr < 32) {
          if     (*dataPtr == 16) {karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_DIAGONAL_JUMP, curPos);}
          else if(*dataPtr == 19) {karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_CURVE_TR, curPos);}
          else if(*dataPtr == 22) {karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_CURVE_RB, curPos);}
          else if(*dataPtr == 25) {karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_CURVE_LT, curPos);}
          else if(*dataPtr == 28) {karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_CURVE_BL, curPos);}
          else if(*dataPtr == 31) {karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_STRAIGHT_JUMP, curPos);}
          else{allok = NA_FALSE;}
        }else if(*dataPtr < 127) {
          karo_PlaceDocV2DataInV3Tree(&symbolIter, *dataPtr, curPos);
        }else if(*dataPtr < 129) {
          allok = NA_FALSE;
        }else if(*dataPtr < 143) {
          karo_PlaceDocV2DataInV3Tree(&lineIter, karo_ConvertV2ToV3Line(*dataPtr), curPos);
          switch(*dataPtr) {
          case 129: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_T, curPos); break;
          case 130: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_R, curPos); break;
          case 131: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_T, curPos); break;
          case 132: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_B, curPos); break;
          case 133: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_T, curPos); break;
          case 134: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_R, curPos); break;
          case 135: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_R, curPos); break;
          case 136: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_L, curPos); break;
          case 137: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_T, curPos); break;
          case 138: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_R, curPos); break;
          case 139: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_T, curPos); break;
          case 140: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_B, curPos); break;
          case 141: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_L, curPos); break;
          case 142: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_B, curPos); break;
          }
        }else if(*dataPtr < 145) {
          allok = NA_FALSE;
        }else if(*dataPtr < 159) {
          karo_PlaceDocV2DataInV3Tree(&lineIter, karo_ConvertV2ToV3Line(*dataPtr), curPos);
          switch(*dataPtr) {
          case 145: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_OUT_B, curPos); break;
          case 146: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_OUT_L, curPos); break;
          case 147: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_R, curPos); break;
          case 148: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_OUT_T, curPos); break;
          case 149: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_B, curPos); break;
          case 150: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_B, curPos); break;
          case 151: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_OUT_L, curPos); break;
          case 152: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_OUT_R, curPos); break;
          case 153: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_L, curPos); break;
          case 154: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_L, curPos); break;
          case 155: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_OUT_B, curPos); break;
          case 156: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_IN_L, curPos); break;
          case 157: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_OUT_R, curPos); break;
          case 158: karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_ARROW_OUT_T, curPos); break;
          }
        }else if(*dataPtr < 160) {
          allok = NA_FALSE;
        }else if(*dataPtr < 176) {
          karo_PlaceDocV2DataInV3Tree(&lineIter, karo_ConvertV2ToV3Line(*dataPtr), curPos);
          karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_BLACK_DOT, curPos);
        }else if(*dataPtr < 192) {
          karo_PlaceDocV2DataInV3Tree(&lineIter, karo_ConvertV2ToV3Line(*dataPtr), curPos);
          karo_PlaceDocV2DataInV3Tree(&symbolIter, KARO_DOCV3_SYMBOL_WHITE_DOT, curPos);
        }else if(*dataPtr < 224) {
          switch(*dataPtr) {
          case 192: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_N | KARO_DOCV3_LINE_E | KARO_DOCV3_LINE_A | KARO_DOCV3_LINE_S, curPos); break;
          case 193: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_E | KARO_DOCV3_LINE_A | KARO_DOCV3_LINE_S, curPos); break;
          case 194: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_N | KARO_DOCV3_LINE_A | KARO_DOCV3_LINE_S, curPos); break;
          case 195: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_A | KARO_DOCV3_LINE_S, curPos); break;
          case 196: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_N | KARO_DOCV3_LINE_E | KARO_DOCV3_LINE_S, curPos); break;
          case 197: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_E | KARO_DOCV3_LINE_S, curPos); break;
          case 198: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_N | KARO_DOCV3_LINE_S, curPos); break;
          case 199: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_S, curPos); break;
          case 200: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_N | KARO_DOCV3_LINE_E | KARO_DOCV3_LINE_A, curPos); break;
          case 201: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_E | KARO_DOCV3_LINE_A, curPos); break;
          case 202: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_N | KARO_DOCV3_LINE_A, curPos); break;
          case 203: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_A, curPos); break;
          case 204: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_N | KARO_DOCV3_LINE_E, curPos); break;
          case 205: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_E, curPos); break;
          case 206: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_N, curPos); break;
          case 207: allok = NA_FALSE; break;
          case 208: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_S | KARO_DOCV3_LINE_T, curPos); break;
          case 209: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_A | KARO_DOCV3_LINE_S | KARO_DOCV3_LINE_T, curPos); break;
          case 210: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_N | KARO_DOCV3_LINE_S | KARO_DOCV3_LINE_R, curPos); break;
          case 211: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_S | KARO_DOCV3_LINE_T | KARO_DOCV3_LINE_R, curPos); break;
          case 212: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_N | KARO_DOCV3_LINE_E | KARO_DOCV3_LINE_B, curPos); break;
          case 213: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_E | KARO_DOCV3_LINE_B, curPos); break;
          case 214: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_N | KARO_DOCV3_LINE_R | KARO_DOCV3_LINE_B, curPos); break;
          case 215: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_S | KARO_DOCV3_LINE_R, curPos); break;
          case 216: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_E | KARO_DOCV3_LINE_A | KARO_DOCV3_LINE_L, curPos); break;
          case 217: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_A | KARO_DOCV3_LINE_T | KARO_DOCV3_LINE_L, curPos); break;
          case 218: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_N | KARO_DOCV3_LINE_R, curPos); break;
          case 219: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_A | KARO_DOCV3_LINE_T, curPos); break;
          case 220: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_E | KARO_DOCV3_LINE_B | KARO_DOCV3_LINE_L, curPos); break;
          case 221: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_E | KARO_DOCV3_LINE_L, curPos); break;
          case 222: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_N | KARO_DOCV3_LINE_B, curPos); break;
          case 223: karo_PlaceDocV2DataInV3Tree(&lineIter, KARO_DOCV3_LINE_A | KARO_DOCV3_LINE_L, curPos); break;
          }
        }else{
          allok = NA_FALSE;
        }
      }
      curPos.x++;
      dataPtr++;
    }
    curPos.y++;
  }

  // Go through all data points again and remove lines at curves.
  dataPtr = content;
  curPos = blockRect.pos;
  for(int v2=0; v2<blockRect.size.height; v2++) {
    curPos.x = 0;
    for(int v1=0; v1<blockRect.size.width; v1++) {
      if(*dataPtr == 16) {karoNandDocV3Line(&lineIter, curPos, KARO_DOCV3_LINE_N | KARO_DOCV3_LINE_E | KARO_DOCV3_LINE_A | KARO_DOCV3_LINE_S);}
      else if(*dataPtr == 19) {karoNandDocV3Line(&lineIter, curPos, KARO_DOCV3_LINE_T | KARO_DOCV3_LINE_R);}
      else if(*dataPtr == 22) {karoNandDocV3Line(&lineIter, curPos, KARO_DOCV3_LINE_R | KARO_DOCV3_LINE_B);}
      else if(*dataPtr == 25) {karoNandDocV3Line(&lineIter, curPos, KARO_DOCV3_LINE_L | KARO_DOCV3_LINE_T);}
      else if(*dataPtr == 28) {karoNandDocV3Line(&lineIter, curPos, KARO_DOCV3_LINE_B | KARO_DOCV3_LINE_L);}
      else if(*dataPtr == 31) {karoNandDocV3Line(&lineIter, curPos, KARO_DOCV3_LINE_T | KARO_DOCV3_LINE_R | KARO_DOCV3_LINE_B | KARO_DOCV3_LINE_L);}
      curPos.x++;
      dataPtr++;
    }
    curPos.y++;
  }

  free(content);
  naClearTreeIterator(&symbolIter);
  naClearTreeIterator(&lineIter);  
  
  if(!allok) {
    naAddListLastMutable(errorList, karoAllocDocumentError(
      iter->lineNum,
      KARO_DOCERROR_ERASED_INVALID_CONTENTS,
      NA_NULL,
      NA_FALSE));
  }
  
  karoReadDocV3FromFileData(doc, file3Data);
  karoDeallocDocV3FileData(file3Data);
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
