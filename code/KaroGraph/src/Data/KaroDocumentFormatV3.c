
#include "../Application/KaroCommon.h"

#include "NAStruct/NABuffer.h"
#include "NAStruct/NAList.h"
#include "NAStruct/NATree.h"

#include "../Business/Chunk/KaroCellData.h"
#include "../Business/KaroCanvas.h"
#include "../Business/KaroDocument.h"
#include "../Business/KaroSubLayer.h"
#include "KaroDocumentError.h"
#include "KaroDocumentFormatV3.h"



#define KARO_DOCV3_TOC_TYPE_DATA 2



struct KaroDocV3FileData{
  NATree symbols;
  NATree lines;
  HuepDocV3RasterType rasterType;
};



// ///////////////////////
// Quadtree structures

KARO_HDEF NAPtr karoAllocDocV3ChunkData(const void* key, NAPtr content) {
  NA_UNUSED(key);
  size_t chunkSize = (size_t)*(int64*)naGetPtrConst(content);
  KaroDocV3ChunkData* chunkData = naAlloc(KaroDocV3ChunkData);
  size_t datasize = chunkSize * chunkSize * sizeof(NAByte);
  chunkData->data = naMalloc(datasize);
  naZeron(chunkData->data, datasize);
  return naMakePtrWithDataMutable(chunkData);
}

KARO_HDEF void karoDeallocDocV3ChunkData(NAPtr leafData) {
  KaroDocV3ChunkData* chunkData = (KaroDocV3ChunkData*)naGetPtrMutable(leafData);
  naFree(chunkData->data);
  naFree(chunkData);
}

// ///////////////////////



KARO_DEF NATree* karoGetDocV3FileDataSymbols(KaroDocV3FileData* fileData) {
  return &fileData->symbols;
}
KARO_DEF NATree* karoGetDocV3FileDataLines(KaroDocV3FileData* fileData) {
  return &fileData->lines;
}
KARO_DEF void karoSetDocV3FileRaster(KaroDocV3FileData* fileData, HuepDocV3RasterType rasterType) {
  fileData->rasterType = rasterType;
}



KARO_HDEF void karoReadDocV3LineEurope(KaroSubLayer* plus, KaroDocV3FileData* fileData, NAPosi64 start) {
  NAPos searchpos;
  NAPosi64 end = start;
  int64 chunkSize = KARO_DOCV3_CHUNKSIZE;
  NATreeIterator lineIter = naMakeTreeAccessor(&fileData->lines);
  searchpos = karoMakePosWithPosi64(naMakePosi64(end.x - KARO_DOCV3_CHUNKSIZE, end.y + KARO_DOCV3_CHUNKSIZE));
  if(!naLocateTreeKey(&lineIter, &searchpos, NA_FALSE)) {
    naAddTreeKeyConst(&lineIter, &searchpos, &chunkSize, NA_FALSE);
  }
  const NAPos* origin = naGetTreeCurLeafKey(&lineIter);
  NAPosi64 originInt = karoMakePosi64WithIntegerPos(*origin);
  const KaroDocV3ChunkData* chunkData;
  const NAByte* dataPtr = NA_NULL;
  while(1) {
    if(end.x >= origin->x + KARO_DOCV3_CHUNKSIZE) {
      NAPos newsearchpos = naMakePos(origin->x + KARO_DOCV3_CHUNKSIZE, origin->y);
      if(!naLocateTreeKey(&lineIter, &newsearchpos, NA_FALSE)) {
        naAddTreeKeyConst(&lineIter, &newsearchpos, &chunkSize, NA_FALSE);
      }
      origin = naGetTreeCurLeafKey(&lineIter);
      originInt = karoMakePosi64WithIntegerPos(*origin);
      chunkData = naGetTreeCurLeafConst(&lineIter);
      if(chunkData) {dataPtr = chunkData->data;}
    }else if(end.y < origin->y) {
      NAPos newsearchpos = naMakePos(origin->x, origin->y - KARO_DOCV3_CHUNKSIZE);
      if(!naLocateTreeKey(&lineIter, &newsearchpos, NA_FALSE)) {
        naAddTreeKeyConst(&lineIter, &newsearchpos, &chunkSize, NA_FALSE);
      }
      origin = naGetTreeCurLeafKey(&lineIter);
      originInt = karoMakePosi64WithIntegerPos(*origin);
      chunkData = naGetTreeCurLeafConst(&lineIter);
      if(chunkData) {dataPtr = chunkData->data;}
    }else if(dataPtr && dataPtr[(end.y - originInt.y) * KARO_DOCV3_CHUNKSIZE + (end.x - originInt.x)] & KARO_DOCV3_LINE_E) {
      end.x++;
      end.y--;
    }else{
      break;
    }
  }
  naClearTreeIterator(&lineIter);

  NATreeIterator symbolIter = naMakeTreeAccessor(&fileData->symbols);
  searchpos = karoMakePosWithPosi64(start);
  if(!naLocateTreeKey(&symbolIter, &searchpos, NA_FALSE)) {
    naAddTreeKeyConst(&symbolIter, &searchpos, &chunkSize, NA_FALSE);
  }
  origin = naGetTreeCurLeafKey(&symbolIter);
  originInt = karoMakePosi64WithIntegerPos(*origin);
  chunkData = naGetTreeCurLeafConst(&symbolIter);
  NAByte startsymbol = 0;
  if(chunkData) {startsymbol = chunkData->data[(start.y - originInt.y) * KARO_DOCV3_CHUNKSIZE + (start.x - originInt.x)];}
  searchpos = karoMakePosWithPosi64(end);
  if(!naLocateTreeKey(&symbolIter, &searchpos, NA_FALSE)) {
    naAddTreeKeyConst(&symbolIter, &searchpos, &chunkSize, NA_FALSE);
  }
  origin = naGetTreeCurLeafKey(&symbolIter);
  originInt = karoMakePosi64WithIntegerPos(*origin);
  chunkData = naGetTreeCurLeafConst(&symbolIter);
  NAByte endsymbol = 0;
  if(chunkData) {endsymbol = chunkData->data[(end.y - originInt.y) * KARO_DOCV3_CHUNKSIZE + (end.x - originInt.x)];}
  naClearTreeIterator(&symbolIter);

  KaroArrowHead arrowHead1 = KARO_ARROW_HEAD_NONE;
  KaroArrowHead arrowHead2 = KARO_ARROW_HEAD_NONE;
  uint32 flags = 0;
  if(startsymbol == KARO_DOCV3_SYMBOL_ARROW_IN_E) {arrowHead1 = KARO_ARROW_HEAD_FILLED_POINTY;}
  if(startsymbol == KARO_DOCV3_SYMBOL_ARROW_OUT_S) {arrowHead1 = KARO_ARROW_HEAD_FILLED_POINTY; flags |= KARO_ARROW_1_DIRECTION_IN;}
  if(endsymbol == KARO_DOCV3_SYMBOL_ARROW_IN_S) {arrowHead2 = KARO_ARROW_HEAD_FILLED_POINTY;}
  if(endsymbol == KARO_DOCV3_SYMBOL_ARROW_OUT_E) {arrowHead2 = KARO_ARROW_HEAD_FILLED_POINTY; flags |= KARO_ARROW_2_DIRECTION_IN;}

  KaroJoin* join1 = karoCreateSubLayerJoin(plus, naMakePos((double)start.x, (double)-start.y));
  KaroJoin* join2 = karoCreateSubLayerJoin(plus, naMakePos((double)end.x, (double)-end.y));
  karoCreateSubLayerEdge(plus, join1, join2, KARO_COLOR_BLACK, KARO_LINE_THICKNESS_1, arrowHead1, arrowHead2, flags);
}



KARO_HDEF void karoReadDocV3LineRight(KaroSubLayer* plus, KaroDocV3FileData* fileData, NAPosi64 start) {
  NAPosi64 end = start;
  NATreeIterator lineIter = naMakeTreeAccessor(&fileData->lines);
  int64 chunkSize = KARO_DOCV3_CHUNKSIZE;
  NAPos searchpos = karoMakePosWithPosi64(naMakePosi64(end.x - KARO_DOCV3_CHUNKSIZE, end.y));
  if(!naLocateTreeKey(&lineIter, &searchpos, NA_FALSE))
  {
    naAddTreeKeyConst(&lineIter, &searchpos, &chunkSize, NA_FALSE);
  }
  const NAPos* origin = naGetTreeCurLeafKey(&lineIter);
  NAPosi64 originInt = karoMakePosi64WithIntegerPos(*origin);
  const KaroDocV3ChunkData* chunkData;
  const NAByte* dataPtr = NA_NULL;
  while(1) {
    if(end.x >= origin->x + KARO_DOCV3_CHUNKSIZE) {
      NAPos newsearchpos = naMakePos(origin->x + KARO_DOCV3_CHUNKSIZE, origin->y);
      if(!naLocateTreeKey(&lineIter, &newsearchpos, NA_FALSE)) {
        naAddTreeKeyConst(&lineIter, &newsearchpos, &chunkSize, NA_FALSE);
      }
      origin = naGetTreeCurLeafKey(&lineIter);
      originInt = karoMakePosi64WithIntegerPos(*origin);
      chunkData = naGetTreeCurLeafConst(&lineIter);
      if(chunkData) {dataPtr = chunkData->data;}
    }else if(dataPtr && dataPtr[(end.y - originInt.y) * KARO_DOCV3_CHUNKSIZE + (end.x - originInt.x)] & KARO_DOCV3_LINE_R) {
      end.x++;
    }else{
      break;
    }
  }
  naClearTreeIterator(&lineIter);

  NATreeIterator symbolIter = naMakeTreeAccessor(&fileData->symbols);
  searchpos = karoMakePosWithPosi64(start);
  if(!naLocateTreeKey(&symbolIter, &searchpos, NA_FALSE)) {
    naAddTreeKeyConst(&symbolIter, &searchpos, &chunkSize, NA_FALSE);
  }
  origin = naGetTreeCurLeafKey(&symbolIter);
  originInt = karoMakePosi64WithIntegerPos(*origin);
  chunkData = naGetTreeCurLeafConst(&symbolIter);
  NAByte startsymbol = 0;
  if(chunkData) {startsymbol = chunkData->data[(start.y - originInt.y) * KARO_DOCV3_CHUNKSIZE + (start.x - originInt.x)];}
  searchpos = karoMakePosWithPosi64(end);
  if(!naLocateTreeKey(&symbolIter, &searchpos, NA_FALSE)) {
    naAddTreeKeyConst(&symbolIter, &searchpos, &chunkSize, NA_FALSE);
  }
  origin = naGetTreeCurLeafKey(&symbolIter);
  originInt = karoMakePosi64WithIntegerPos(*origin);
  chunkData = naGetTreeCurLeafConst(&symbolIter);
  NAByte endsymbol = 0;
  if(chunkData) {endsymbol = chunkData->data[(end.y - originInt.y) * KARO_DOCV3_CHUNKSIZE + (end.x - originInt.x)];}
  naClearTreeIterator(&symbolIter);

  KaroArrowHead arrowHead1 = KARO_ARROW_HEAD_NONE;
  KaroArrowHead arrowHead2 = KARO_ARROW_HEAD_NONE;
  uint32 flags = 0;
  if(startsymbol == KARO_DOCV3_SYMBOL_ARROW_IN_R) {arrowHead1 = KARO_ARROW_HEAD_FILLED_POINTY;}
  if(startsymbol == KARO_DOCV3_SYMBOL_ARROW_OUT_L) {arrowHead1 = KARO_ARROW_HEAD_FILLED_POINTY; flags |= KARO_ARROW_1_DIRECTION_IN;}
  if(endsymbol == KARO_DOCV3_SYMBOL_ARROW_IN_L) {arrowHead2 = KARO_ARROW_HEAD_FILLED_POINTY;}
  if(endsymbol == KARO_DOCV3_SYMBOL_ARROW_OUT_R) {arrowHead2 = KARO_ARROW_HEAD_FILLED_POINTY; flags |= KARO_ARROW_2_DIRECTION_IN;}

  KaroJoin* join1 = karoCreateSubLayerJoin(plus, naMakePos((double)start.x, (double)-start.y));
  KaroJoin* join2 = karoCreateSubLayerJoin(plus, naMakePos((double)end.x, (double)-end.y));
  karoCreateSubLayerEdge(plus, join1, join2, KARO_COLOR_BLACK, KARO_LINE_THICKNESS_1, arrowHead1, arrowHead2, flags);
}



KARO_HDEF void karoReadDocV3LineAfrica(KaroSubLayer* plus, KaroDocV3FileData* fileData, NAPosi64 start) {
  NAPosi64 end = start;
  int64 chunkSize = KARO_DOCV3_CHUNKSIZE;
  NATreeIterator lineIter = naMakeTreeAccessor(&fileData->lines);
  NAPos searchpos = karoMakePosWithPosi64(naMakePosi64(end.x - KARO_DOCV3_CHUNKSIZE, end.y - KARO_DOCV3_CHUNKSIZE));
  if(!naLocateTreeKey(&lineIter, &searchpos, NA_FALSE)) {
    naAddTreeKeyConst(&lineIter, &searchpos, &chunkSize, NA_FALSE);
  }
  const NAPos* origin = naGetTreeCurLeafKey(&lineIter);
  NAPosi64 originInt = karoMakePosi64WithIntegerPos(*origin);
  const KaroDocV3ChunkData* chunkData;
  const NAByte* dataPtr = NA_NULL;
  while(1) {
    if(end.x >= origin->x + KARO_DOCV3_CHUNKSIZE) {
      NAPos newsearchpos = naMakePos(origin->x + KARO_DOCV3_CHUNKSIZE, origin->y);
      if(!naLocateTreeKey(&lineIter, &newsearchpos, NA_FALSE)) {
        naAddTreeKeyConst(&lineIter, &newsearchpos, &chunkSize, NA_FALSE);
      }
      origin = naGetTreeCurLeafKey(&lineIter);
      originInt = karoMakePosi64WithIntegerPos(*origin);
      chunkData = naGetTreeCurLeafConst(&lineIter);
      if(chunkData) {dataPtr = chunkData->data;}
    }else if(end.y >= origin->y + KARO_DOCV3_CHUNKSIZE) {
      NAPos newsearchpos = naMakePos(origin->x, origin->y + KARO_DOCV3_CHUNKSIZE);
      if(!naLocateTreeKey(&lineIter, &newsearchpos, NA_FALSE)) {
        naAddTreeKeyConst(&lineIter, &newsearchpos, &chunkSize, NA_FALSE);
      }
      origin = naGetTreeCurLeafKey(&lineIter);
      originInt = karoMakePosi64WithIntegerPos(*origin);
      chunkData = naGetTreeCurLeafConst(&lineIter);
      if(chunkData) {dataPtr = chunkData->data;}
    }else if(dataPtr && dataPtr[(end.y - originInt.y) * KARO_DOCV3_CHUNKSIZE + (end.x - originInt.x)] & KARO_DOCV3_LINE_A) {
      end.x++;
      end.y++;
    }else{
      break;
    }
  }
  naClearTreeIterator(&lineIter);

  NATreeIterator symbolIter = naMakeTreeAccessor(&fileData->symbols);
  searchpos = karoMakePosWithPosi64(start);
  if(!naLocateTreeKey(&symbolIter, &searchpos, NA_FALSE)) {
    naAddTreeKeyConst(&symbolIter, &searchpos, &chunkSize, NA_FALSE);
  }
  origin = naGetTreeCurLeafKey(&symbolIter);
  originInt = karoMakePosi64WithIntegerPos(*origin);
  chunkData = naGetTreeCurLeafConst(&symbolIter);
  NAByte startsymbol = 0;
  if(chunkData) {startsymbol = chunkData->data[(start.y - originInt.y) * KARO_DOCV3_CHUNKSIZE + (start.x - originInt.x)];}
  searchpos = karoMakePosWithPosi64(end);
  if(!naLocateTreeKey(&symbolIter, &searchpos, NA_FALSE)) {
    naAddTreeKeyConst(&symbolIter, &searchpos, &chunkSize, NA_FALSE);
  }
  origin = naGetTreeCurLeafKey(&symbolIter);
  originInt = karoMakePosi64WithIntegerPos(*origin);
  chunkData = naGetTreeCurLeafConst(&symbolIter);
  NAByte endsymbol = 0;
  if(chunkData) {endsymbol = chunkData->data[(end.y - originInt.y) * KARO_DOCV3_CHUNKSIZE + (end.x - originInt.x)];}
  naClearTreeIterator(&symbolIter);

  KaroArrowHead arrowHead1 = KARO_ARROW_HEAD_NONE;
  KaroArrowHead arrowHead2 = KARO_ARROW_HEAD_NONE;
  uint32 flags = 0;
  if(startsymbol == KARO_DOCV3_SYMBOL_ARROW_IN_A) {arrowHead1 = KARO_ARROW_HEAD_FILLED_POINTY;}
  if(startsymbol == KARO_DOCV3_SYMBOL_ARROW_OUT_N) {arrowHead1 = KARO_ARROW_HEAD_FILLED_POINTY; flags |= KARO_ARROW_1_DIRECTION_IN;}
  if(endsymbol == KARO_DOCV3_SYMBOL_ARROW_IN_N) {arrowHead2 = KARO_ARROW_HEAD_FILLED_POINTY;}
  if(endsymbol == KARO_DOCV3_SYMBOL_ARROW_OUT_A) {arrowHead2 = KARO_ARROW_HEAD_FILLED_POINTY; flags |= KARO_ARROW_2_DIRECTION_IN;}

  KaroJoin* join1 = karoCreateSubLayerJoin(plus, naMakePos((double)start.x, (double)-start.y));
  KaroJoin* join2 = karoCreateSubLayerJoin(plus, naMakePos((double)end.x, (double)-end.y));
  karoCreateSubLayerEdge(plus, join1, join2, KARO_COLOR_BLACK, KARO_LINE_THICKNESS_1, arrowHead1, arrowHead2, flags);
}



KARO_HDEF void karoReadDocV3LineBottom(KaroSubLayer* plus, KaroDocV3FileData* fileData, NAPosi64 start) {
  NAPosi64 end = start;
  int64 chunkSize = KARO_DOCV3_CHUNKSIZE;
  NATreeIterator lineIter = naMakeTreeAccessor(&fileData->lines);
  NAPos searchpos = karoMakePosWithPosi64(naMakePosi64(end.x, end.y - KARO_DOCV3_CHUNKSIZE));
  if(!naLocateTreeKey(&lineIter, &searchpos, NA_FALSE)) {
    naAddTreeKeyConst(&lineIter, &searchpos, &chunkSize, NA_FALSE);
  }
  const NAPos* origin = naGetTreeCurLeafKey(&lineIter);
  NAPosi64 originInt = karoMakePosi64WithIntegerPos(*origin);
  const KaroDocV3ChunkData* chunkData;
  const NAByte* dataPtr = NA_NULL;
  while(1) {
    if(end.y >= origin->y + KARO_DOCV3_CHUNKSIZE) {
      NAPos newsearchpos = naMakePos(origin->x, origin->y + KARO_DOCV3_CHUNKSIZE);
      if(!naLocateTreeKey(&lineIter, &newsearchpos, NA_FALSE)) {
        naAddTreeKeyConst(&lineIter, &newsearchpos, &chunkSize, NA_FALSE);
      }
      origin = naGetTreeCurLeafKey(&lineIter);
      originInt = karoMakePosi64WithIntegerPos(*origin);
      chunkData = naGetTreeCurLeafConst(&lineIter);
      if(chunkData) {dataPtr = chunkData->data;}
    }else if(dataPtr && dataPtr[(end.y - originInt.y) * KARO_DOCV3_CHUNKSIZE + (end.x - originInt.x)] & KARO_DOCV3_LINE_B) {
      end.y++;
    }else{
      break;
    }
  }
  naClearTreeIterator(&lineIter);

  NATreeIterator symbolIter = naMakeTreeAccessor(&fileData->symbols);
  searchpos = karoMakePosWithPosi64(start);
  if(!naLocateTreeKey(&symbolIter, &searchpos, NA_FALSE)) {
    naAddTreeKeyConst(&symbolIter, &searchpos, &chunkSize, NA_FALSE);
  }
  origin = naGetTreeCurLeafKey(&symbolIter);
  originInt = karoMakePosi64WithIntegerPos(*origin);
  chunkData = naGetTreeCurLeafConst(&symbolIter);
  NAByte startsymbol = 0;
  if(chunkData) {startsymbol = chunkData->data[(start.y - originInt.y) * KARO_DOCV3_CHUNKSIZE + (start.x - originInt.x)];}
  searchpos = karoMakePosWithPosi64(end);
  if(!naLocateTreeKey(&symbolIter, &searchpos, NA_FALSE)) {
    naAddTreeKeyConst(&symbolIter, &searchpos, &chunkSize, NA_FALSE);
  }
  origin = naGetTreeCurLeafKey(&symbolIter);
  originInt = karoMakePosi64WithIntegerPos(*origin);
  chunkData = naGetTreeCurLeafConst(&symbolIter);
  NAByte endsymbol = 0;
  if(chunkData) {endsymbol = chunkData->data[(end.y - originInt.y) * KARO_DOCV3_CHUNKSIZE + (end.x - originInt.x)];}
  naClearTreeIterator(&symbolIter);

  KaroArrowHead arrowHead1 = KARO_ARROW_HEAD_NONE;
  KaroArrowHead arrowHead2 = KARO_ARROW_HEAD_NONE;
  uint32 flags = 0;
  if(startsymbol == KARO_DOCV3_SYMBOL_ARROW_IN_B) {arrowHead1 = KARO_ARROW_HEAD_FILLED_POINTY;}
  if(startsymbol == KARO_DOCV3_SYMBOL_ARROW_OUT_T) {arrowHead1 = KARO_ARROW_HEAD_FILLED_POINTY; flags |= KARO_ARROW_1_DIRECTION_IN;}
  if(endsymbol == KARO_DOCV3_SYMBOL_ARROW_IN_T) {arrowHead2 = KARO_ARROW_HEAD_FILLED_POINTY;}
  if(endsymbol == KARO_DOCV3_SYMBOL_ARROW_OUT_B) {arrowHead2 = KARO_ARROW_HEAD_FILLED_POINTY; flags |= KARO_ARROW_2_DIRECTION_IN;}

  KaroJoin* join1 = karoCreateSubLayerJoin(plus, naMakePos((double)start.x, (double)-start.y));
  KaroJoin* join2 = karoCreateSubLayerJoin(plus, naMakePos((double)end.x, (double)-end.y));
  karoCreateSubLayerEdge(plus, join1, join2, KARO_COLOR_BLACK, KARO_LINE_THICKNESS_1, arrowHead1, arrowHead2, flags);
}



KARO_HDEF void karoOrDocV3Line(NATreeIterator* lineIter, NAPosi64 pos, NAByte value) {
  NAPos searchpos = karoMakePosWithPosi64(pos);
  int64 chunkSize = KARO_DOCV3_CHUNKSIZE;
  naAddTreeKeyConst(lineIter, &searchpos, &chunkSize, NA_FALSE);
  const NAPos* origin = naGetTreeCurLeafKey(lineIter);
  NAPosi64 originInt = karoMakePosi64WithIntegerPos(*origin);
  KaroDocV3ChunkData* chunkData = naGetTreeCurLeafMutable(lineIter);
  chunkData->data[(pos.y - originInt.y) * KARO_DOCV3_CHUNKSIZE + pos.x - originInt.x] |= value;
}



KARO_DEF void karoNandDocV3Line(NATreeIterator* lineIter, NAPosi64 pos, NAByte value) {
  NAPos searchpos = karoMakePosWithPosi64(pos);
  int64 chunkSize = KARO_DOCV3_CHUNKSIZE;
  naAddTreeKeyConst(lineIter, &searchpos, &chunkSize, NA_FALSE);
  const NAPos* origin = naGetTreeCurLeafKey(lineIter);
  NAPosi64 originInt = karoMakePosi64WithIntegerPos(*origin);
  KaroDocV3ChunkData* chunkData = naGetTreeCurLeafMutable(lineIter);
  chunkData->data[(pos.y - originInt.y) * KARO_DOCV3_CHUNKSIZE + pos.x - originInt.x] &= ~value;
}


KARO_DEF void karoReadDocV3FromFileData(KaroDocument* doc, KaroDocV3FileData* fileData) {
  KaroSubLayer* content = karoGetDocumentContentMutable(doc);

  KaroCanvas* canvas;
  switch(fileData->rasterType) {
    case KARO_DOCV3_RASTER_SQUARE_RECTANGLES:    canvas = karoNewCanvas(KARO_RASTER_ASPECT_SQUARE,    KARO_GRID_TYPE_RECTANGLES); break;
    case KARO_DOCV3_RASTER_SQUARE_DIAMONDS:      canvas = karoNewCanvas(KARO_RASTER_ASPECT_SQUARE,    KARO_GRID_TYPE_DIAMONDS); break;
    case KARO_DOCV3_RASTER_PORTRAIT_RECTANGLES:  canvas = karoNewCanvas(KARO_RASTER_ASPECT_PORTRAIT,  KARO_GRID_TYPE_RECTANGLES); break;
    case KARO_DOCV3_RASTER_PORTRAIT_COMBS:       canvas = karoNewCanvas(KARO_RASTER_ASPECT_PORTRAIT,  KARO_GRID_TYPE_COMBS); break;
    case KARO_DOCV3_RASTER_PORTRAIT_TRIANGLES:   canvas = karoNewCanvas(KARO_RASTER_ASPECT_PORTRAIT,  KARO_GRID_TYPE_TRIANGLES); break;
    case KARO_DOCV3_RASTER_PORTRAIT_DOTS:        canvas = karoNewCanvas(KARO_RASTER_ASPECT_PORTRAIT,  KARO_GRID_TYPE_DOTS); break;
    case KARO_DOCV3_RASTER_LANDSCAPE_RECTANGLES: canvas = karoNewCanvas(KARO_RASTER_ASPECT_LANDSCAPE, KARO_GRID_TYPE_RECTANGLES); break;
    case KARO_DOCV3_RASTER_LANDSCAPE_COMBS:      canvas = karoNewCanvas(KARO_RASTER_ASPECT_LANDSCAPE, KARO_GRID_TYPE_COMBS); break;
    case KARO_DOCV3_RASTER_LANDSCAPE_TRIANGLES:  canvas = karoNewCanvas(KARO_RASTER_ASPECT_LANDSCAPE, KARO_GRID_TYPE_TRIANGLES); break;
    case KARO_DOCV3_RASTER_LANDSCAPE_DOTS:       canvas = karoNewCanvas(KARO_RASTER_ASPECT_LANDSCAPE, KARO_GRID_TYPE_DOTS); break;
    default:                                     canvas = karoNewCanvas(KARO_RASTER_ASPECT_SQUARE,    KARO_GRID_TYPE_RECTANGLES); break;
  }
  KaroRasterAspect aspect = karoGetCanvasRasterAspect(canvas);
  karoSetDocumentCanvas(doc, canvas);

  // Go through all symbols again and convert them to the new format.
  // This might change some lines as well.
  NATreeIterator lineIter = naMakeTreeModifier(&fileData->lines);

  NATreeIterator symbolIter = naMakeTreeAccessor(&fileData->symbols);
  while(naIterateTree(&symbolIter, NA_NULL, NA_NULL)) {
    const KaroDocV3ChunkData* chunkData = naGetTreeCurLeafConst(&symbolIter);

    const NAPos* origin = naGetTreeCurLeafKey(&symbolIter);
    NAPosi64 originInt = karoMakePosi64WithIntegerPos(*origin);
    const NAByte* dataPtr = chunkData->data;
    
    for(int64 y = 0; y < KARO_DOCV3_CHUNKSIZE; ++y) {
      for(int64 x = 0; x < KARO_DOCV3_CHUNKSIZE; ++x) {
        NAByte symbol = 0;
        switch(*dataPtr) {
        case KARO_DOCV3_SYMBOL_NULL: symbol = 0; break;
        case KARO_DOCV3_SYMBOL_SMALL_DOT: symbol = 128 + 2; break;
        case KARO_DOCV3_SYMBOL_BLACK_DOT: symbol = 128 + 1; break;
        case KARO_DOCV3_SYMBOL_WHITE_DOT: symbol = 128 + 6; break;
        case KARO_DOCV3_SYMBOL_SMALL_PIXEL:
            switch(aspect) {
            case KARO_RASTER_ASPECT_PORTRAIT: symbol = 128 + 36; break;
            case KARO_RASTER_ASPECT_SQUARE: symbol = 128 + 3; break;
            case KARO_RASTER_ASPECT_LANDSCAPE: symbol = 128 + 38; break;
            default: break;
            }
            break;
        case KARO_DOCV3_SYMBOL_LARGE_PIXEL:
            switch(aspect) {
            case KARO_RASTER_ASPECT_PORTRAIT: symbol = 128 + 35; break;
            case KARO_RASTER_ASPECT_SQUARE: symbol = 128 + 4; break;
            case KARO_RASTER_ASPECT_LANDSCAPE: symbol = 128 + 39; break;
            default: break;
            }
            break;
        case KARO_DOCV3_SYMBOL_STRAIGHT_JUMP:
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x, originInt.y + y), KARO_DOCV3_LINE_T | KARO_DOCV3_LINE_R | KARO_DOCV3_LINE_B | KARO_DOCV3_LINE_L);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x, originInt.y + y-1), KARO_DOCV3_LINE_B);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x+1, originInt.y + y), KARO_DOCV3_LINE_L);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x, originInt.y + y+1), KARO_DOCV3_LINE_T);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x-1, originInt.y + y), KARO_DOCV3_LINE_R);
          break;
        case KARO_DOCV3_SYMBOL_DIAGONAL_JUMP:
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x, originInt.y + y), KARO_DOCV3_LINE_N | KARO_DOCV3_LINE_E | KARO_DOCV3_LINE_A | KARO_DOCV3_LINE_S);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x-1, originInt.y + y-1), KARO_DOCV3_LINE_A);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x+1, originInt.y + y-1), KARO_DOCV3_LINE_S);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x+1, originInt.y + y+1), KARO_DOCV3_LINE_N);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x-1, originInt.y + y+1), KARO_DOCV3_LINE_E);
          break;
        case KARO_DOCV3_SYMBOL_CURVE_NE: // curve top
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x, originInt.y + y), KARO_DOCV3_LINE_N | KARO_DOCV3_LINE_E);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x-1, originInt.y + y-1), KARO_DOCV3_LINE_A);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x+1, originInt.y + y-1), KARO_DOCV3_LINE_S);
          break;
        case KARO_DOCV3_SYMBOL_CURVE_TR: // curve Europe
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x, originInt.y + y), KARO_DOCV3_LINE_T | KARO_DOCV3_LINE_R);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x, originInt.y + y-1), KARO_DOCV3_LINE_B);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x+1, originInt.y + y), KARO_DOCV3_LINE_L);
          break;
        case KARO_DOCV3_SYMBOL_CURVE_EA: // curve right
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x, originInt.y + y), KARO_DOCV3_LINE_E | KARO_DOCV3_LINE_A);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x+1, originInt.y + y-1), KARO_DOCV3_LINE_S);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x+1, originInt.y + y+1), KARO_DOCV3_LINE_N);
          break;
        case KARO_DOCV3_SYMBOL_CURVE_RB: // curve Africa
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x, originInt.y + y), KARO_DOCV3_LINE_R | KARO_DOCV3_LINE_B);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x+1, originInt.y + y), KARO_DOCV3_LINE_L);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x, originInt.y + y+1), KARO_DOCV3_LINE_T);
          break;
        case KARO_DOCV3_SYMBOL_CURVE_AS: // curve bottom
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x, originInt.y + y), KARO_DOCV3_LINE_A | KARO_DOCV3_LINE_S);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x+1, originInt.y + y+1), KARO_DOCV3_LINE_N);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x-1, originInt.y + y+1), KARO_DOCV3_LINE_E);
          break;
        case KARO_DOCV3_SYMBOL_CURVE_BL: // curve South America
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x, originInt.y + y), KARO_DOCV3_LINE_B | KARO_DOCV3_LINE_L);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x, originInt.y + y+1), KARO_DOCV3_LINE_T);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x-1, originInt.y + y), KARO_DOCV3_LINE_R);
          break;
        case KARO_DOCV3_SYMBOL_CURVE_SN: // curve left
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x, originInt.y + y), KARO_DOCV3_LINE_S | KARO_DOCV3_LINE_N);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x-1, originInt.y + y+1), KARO_DOCV3_LINE_E);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x-1, originInt.y + y-1), KARO_DOCV3_LINE_A);
          break;
        case KARO_DOCV3_SYMBOL_CURVE_LT: // curve North America
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x, originInt.y + y), KARO_DOCV3_LINE_L | KARO_DOCV3_LINE_T);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x-1, originInt.y + y), KARO_DOCV3_LINE_R);
          karoOrDocV3Line(&lineIter, naMakePosi64(originInt.x + x, originInt.y + y-1), KARO_DOCV3_LINE_B);
          break;
        default:
          if(*dataPtr >= 32 && *dataPtr < 127) {
            symbol = *dataPtr;  // ASCII
          }else{
            // do not check for errors here as there still are the arrows
            // which are handeled in the line readings.
            // #ifndef NDEBUG
            //   karoError("karoReadDocV3FromBuffer", "Undefined content");
            // #endif
          }
          break;
        }
        if(symbol) {
          KaroCellData data = {symbol, KARO_COLOR_BLACK};
          karoRefSubLayerCellData(content, data, naMakePosi64(originInt.x + x, -(originInt.y + y)), NA_TRUE);
        }
        dataPtr++;
      }
    }
  }
  naClearTreeIterator(&symbolIter);
  naClearTreeIterator(&lineIter);  
  
  // Convert the lines to edges
  NATreeIterator lineIter2 = naMakeTreeAccessor(&fileData->lines);
  while(naIterateTree(&lineIter2, NA_NULL, NA_NULL)) {
    const KaroDocV3ChunkData* chunkData = naGetTreeCurLeafConst(&lineIter2);

    const NAPos* origin = naGetTreeCurLeafKey(&lineIter2);
    NAPosi64 originInt = karoMakePosi64WithIntegerPos(*origin);
    const NAByte* dataPtr = chunkData->data;
    for(int64 y = 0; y < KARO_DOCV3_CHUNKSIZE; ++y) {
      for(int64 x = 0; x < KARO_DOCV3_CHUNKSIZE; ++x) {
        if(*dataPtr) {
          if((*dataPtr & KARO_DOCV3_LINE_E) && !(*dataPtr & KARO_DOCV3_LINE_S)) {
            karoReadDocV3LineEurope(content, fileData, naMakePosi64(originInt.x + x, originInt.y + y));
          }
          if((*dataPtr & KARO_DOCV3_LINE_R) && !(*dataPtr & KARO_DOCV3_LINE_L)) {
            karoReadDocV3LineRight(content, fileData, naMakePosi64(originInt.x + x, originInt.y + y));
          }
          if((*dataPtr & KARO_DOCV3_LINE_A) && !(*dataPtr & KARO_DOCV3_LINE_N)) {
            karoReadDocV3LineAfrica(content, fileData, naMakePosi64(originInt.x + x, originInt.y + y));
          }
          if((*dataPtr & KARO_DOCV3_LINE_B) && !(*dataPtr & KARO_DOCV3_LINE_T)) {
            karoReadDocV3LineBottom(content, fileData, naMakePosi64(originInt.x + x, originInt.y + y));
          }
        }
        dataPtr++;
      }
    }
  }
  naClearTreeIterator(&lineIter2);
}



KARO_DEF KaroDocV3FileData* karoAllocDocV3FileData() {
  KaroDocV3FileData* fileData = naAlloc(KaroDocV3FileData);
  NATreeConfiguration* configuration = naCreateTreeConfiguration(NA_TREE_QUADTREE | NA_TREE_KEY_DOUBLE | NA_TREE_ROOT_NO_LEAF);
  naSetTreeConfigurationLeafCallbacks(configuration, karoAllocDocV3ChunkData, karoDeallocDocV3ChunkData/*, NA_NULL*/);
  naSetTreeConfigurationBaseLeafExponent(configuration, KARO_DOCV3_CHUNKEXPONENT);
  naInitTree(&fileData->symbols, configuration);
  naInitTree(&fileData->lines, configuration);
  naRelease(configuration);
  return fileData;
}



KARO_DEF void karoDeallocDocV3FileData(KaroDocV3FileData* fileData) {
  naClearTree(&fileData->symbols);
  naClearTree(&fileData->lines);
}



KARO_DEF void karoReadDocV3FromBuffer(KaroDocument* doc, NABufferIterator* iter, NAList* errorList) {
  // Read some flags which are not used.
  uint16 flags = naReadBufferu16(iter);
  flags = flags;  // no warning
  
  // Read all TOC entries and find out the data address. There is just one
  // which is interesting for this file format version.
  uint32 noftocentries = naReadBufferu32(iter);
  uint64 dataAddr = 0;
  NABool unrecognizedtocs = NA_FALSE;
  for(uint32 i = 0; i < noftocentries; ++i) {
    uint32 toctype = naReadBufferu32(iter);
    uint32 dummy = naReadBufferu32(iter);
    dummy = dummy;  // no warning
    uint64 tocaddr = naReadBufferu64(iter);
    if(toctype == KARO_DOCV3_TOC_TYPE_DATA) {
      dataAddr = tocaddr;
    }else{
      unrecognizedtocs = NA_TRUE;
    }
  }
  if(unrecognizedtocs) {
    naAddListLastMutable(errorList, karoAllocDocumentError(
      iter->lineNum,
      KARO_DOCERROR_UNREAD_CONTENTS,
      NA_NULL,
      NA_FALSE));
  }
  if(!dataAddr) {
    naAddListLastMutable(errorList, karoAllocDocumentError(
      iter->lineNum,
      KARO_DOCERROR_NO_DATA,
      NA_NULL,
      NA_TRUE));
  }

  // Jump to the data address and read the data configuration
  naLocateBufferAbsolute(iter, (int64)dataAddr);
  uint16 chunkwidth = naReadBufferu16(iter);
  uint16 chunkheight = naReadBufferu16(iter);
  #ifndef NDEBUG
    if(chunkwidth != KARO_DOCV3_CHUNKSIZE || chunkheight != KARO_DOCV3_CHUNKSIZE)
      karoError("Width and height incorrect");
  #endif
  uint32 symbolchunkcount = naReadBufferu32(iter);
  uint32 linechunkcount = naReadBufferu32(iter);
  uint32 pageflags = naReadBufferu32(iter);

  // Create the intermediate storage.
  KaroDocV3FileData* file3Data = karoAllocDocV3FileData();
  file3Data->rasterType = pageflags & 0xff;
  NATreeIterator symbolIter = naMakeTreeModifier(&file3Data->symbols);
  NATreeIterator lineIter = naMakeTreeModifier(&file3Data->lines);
  
  // Read all symbol chunks
  for(size_t i = 0; i < symbolchunkcount; ++i) {
    NAPosi32 origin;
    origin.x = naReadBufferi32(iter);
    origin.y = naReadBufferi32(iter);
    NAPos searchpos = karoMakePosWithPosi64(origin);
    int64 chunkSize = KARO_DOCV3_CHUNKSIZE;
    naAddTreeKeyConst(&symbolIter, &searchpos, &chunkSize, NA_FALSE);
    KaroDocV3ChunkData* chunkData = naGetTreeCurLeafMutable(&symbolIter);
    naReadBufferBytes(iter, chunkData->data, chunkwidth * chunkheight);
    
    NAByte* dataPtr = chunkData->data;
    for(uint16 y = 0; y < chunkheight; ++y) {
      for(uint16 x = 0; x < chunkwidth; ++x) {
        if(*dataPtr == 127) {*dataPtr = 0;}
        dataPtr++;
      }
    }
  }
  
  // Read all line chunks
  for(size_t i = 0; i < linechunkcount; ++i) {
    NAPosi32 origin;
    origin.x = naReadBufferi32(iter);
    origin.y = naReadBufferi32(iter);
    NAPos searchpos = karoMakePosWithPosi64(origin);
    int64 chunkSize = KARO_DOCV3_CHUNKSIZE;
    naAddTreeKeyConst(&lineIter, &searchpos, &chunkSize, NA_FALSE);
    KaroDocV3ChunkData* chunkData = naGetTreeCurLeafMutable(&lineIter);
    naReadBufferBytes(iter, chunkData->data, chunkwidth * chunkheight);
  }
  
  // Clean up the intermediate storage
  naClearTreeIterator(&symbolIter);
  naClearTreeIterator(&lineIter); 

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
