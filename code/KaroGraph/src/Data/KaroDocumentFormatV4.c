
#include "NAStruct/NAArray.h"
#include "NAStruct/NABuffer.h"
#include "NAStruct/NAList.h"
#include "NAUtility/NAString.h"

#include "../Application/KaroMath.h"
#include "../Business/Chunk/KaroCellData.h"
#include "../Business/Chunk/KaroChunk.h"
#include "../Business/Elements/KaroEdge.h"
#include "../Business/Elements/KaroElement.h"
#include "../Business/Elements/KaroJoin.h"
#include "../Business/KaroCanvas.h"
#include "../Business/KaroDocument.h"
#include "../Business/KaroExporter.h"
#include "../Business/KaroSubLayer.h"
#include "../Business/KaroSymbolData.h"
#include "KaroDocumentError.h"



const char* karo_docv4_raster_aspect_titles[KARO_RASTER_ASPECT_COUNT] = {
  [KARO_RASTER_ASPECT_PORTRAIT]  = "Portrait",
  [KARO_RASTER_ASPECT_SQUARE]    = "Square",
  [KARO_RASTER_ASPECT_LANDSCAPE] = "Landscape"
};

const char* karo_docv4_grid_type_titles[KARO_GRID_TYPE_COUNT] = {
  [KARO_GRID_TYPE_RECTANGLES] = "Rectangles",
  [KARO_GRID_TYPE_DIAMONDS]   = "Diamonds",
  [KARO_GRID_TYPE_TRIANGLES]  = "Triangles",
  [KARO_GRID_TYPE_COMBS]      = "Combs",
  [KARO_GRID_TYPE_DOTS]       = "Dots",
  [KARO_GRID_TYPE_CHECKERS]   = "Checkers"
};

const char* karo_docv4_pagination_titles[KARO_PAGINATION_COUNT] = {
  [KARO_PAGINATION_FIT_ON_ONE_PAGE]   = "FitOnOnePage",
  [KARO_PAGINATION_ON_MULTIPLE_PAGES] = "MultiplePages"
};

const char* karo_docv4_comments_titles[KARO_COMMENT_TYPE_COUNT] = {
  [KARO_COMMENT_TYPE_NONE]                   = "None",
  [KARO_COMMENT_TYPE_DOUBLE_SLASH]           = "DoubleSlash",
  [KARO_COMMENT_TYPE_TRIPLE_SLASH]           = "TripleSlash",
  [KARO_COMMENT_TYPE_SLASH_STAR]             = "SlashStar",
  [KARO_COMMENT_TYPE_SLASH_DOUBLE_STAR]      = "SlashDoubleStar",
  [KARO_COMMENT_TYPE_SLASH_STAR_EXCLAMATION] = "SlashStarExclamation",
  [KARO_COMMENT_TYPE_HASH]                   = "Hash",
  [KARO_COMMENT_TYPE_PERCENT]                = "Percent",
  [KARO_COMMENT_TYPE_EXCLAMATION]            = "Exclamation",
  [KARO_COMMENT_TYPE_REM]                    = "REM",
  [KARO_COMMENT_TYPE_APOSTROPH]              = "Apostroph"
};

KARO_HDEF void karoCreateSerializedDocumentSettingsSection(const KaroDocument* doc, NABufferIterator* iter) {
  
  // Canvas Settings
  const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
  KaroRasterAspect aspect = karoGetCanvasRasterAspect(canvas);
  KaroGridType gridType = karoGetCanvasGridType(canvas);
  NABool showSubdivisions = karoGetCanvasGridSubdivisionsVisible(canvas);
  size_t subdivisionCount = karoGetCanvasGridSubDivisionsCount(canvas);
  double spacing = karoGetCanvasGridSpacing(canvas);
  KaroLengthUnit spacingUnit = karoGetCanvasGridSpacingUnit(canvas);
  NAUTF8Char* spacingStr = naAllocSprintf(NA_TRUE, "%f", karoPtToUnit(spacing, spacingUnit));
  double linesWidth = karoGetCanvasGridLinesWidth(canvas);
  KaroLengthUnit linesWidthUnit = karoGetCanvasGridLinesWidthUnit(canvas);
  NAUTF8Char* linesWidthStr = naAllocSprintf(NA_TRUE, "%f", karoPtToUnit(linesWidth, linesWidthUnit));
  NABool showPageBoundaries = karoGetCanvasPageBoundariesVisible(canvas);

  // Export Settings
  const KaroExporter* exporter = karoGetDocumentExporter(doc);
  NABool showBorder = karoGetExporterBorderVisible(exporter);
  NABool showGrid = karoGetExporterGridVisible(exporter);
  NABool gridUsesSymmetry = karoGetExporterUseSymmetry(exporter);
  double exportMargin = karoGetExporterMargin(exporter);
  double exportPaddingX = karoGetExporterPaddingX(exporter);
  double exportPaddingY = karoGetExporterPaddingY(exporter);
  KaroMonospaceFont exportFont = karoGetExporterFont(exporter);
  NABool exportUseCMYK = karoGetExporterUseCMYK(exporter);
  NABool exportCompressHeight = karoGetExporterCompressHeight(exporter);
  NABool exportAddComments = karoGetExporterAddComments(exporter);
  KaroCommentType exportCommentType = karoGetExporterCommentType(exporter);
  KaroPagination pagination = karoGetExporterPagination(exporter);

  naWriteBufferLineWithFormat(iter, NA_NL_UNIX "Section Settings");
    // Document settings
    naWriteBufferLineWithFormat(iter, "Chunksize %d", (int)KARO_CHUNKSIZE);
    naWriteBufferLineWithFormat(iter, "RightHandedCoordSys 1");
    
    // Canvas
    naWriteBufferLineWithFormat(iter, "RasterAspect %s", karo_docv4_raster_aspect_titles[aspect]);
    naWriteBufferLineWithFormat(iter, "GridType %s", karo_docv4_grid_type_titles[gridType]);
    naWriteBufferLineWithFormat(iter, "Subdivisions %d %d", (int)showSubdivisions, (int)subdivisionCount);
    naWriteBufferLineWithFormat(iter, "GridSpacing %s %s", spacingStr, karo_unit_length_titles[spacingUnit]);
    naWriteBufferLineWithFormat(iter, "GridLinesWidth %s %s", linesWidthStr, karo_unit_length_titles[linesWidthUnit]);
    naWriteBufferLineWithFormat(iter, "PageBoundariesVisible %d", (int)showPageBoundaries);
    
    // Exporter
    naWriteBufferLineWithFormat(iter, "ExportBorderVisible %d", (int)showBorder);
    naWriteBufferLineWithFormat(iter, "ExportGridVisible %d", (int)showGrid);
    naWriteBufferLineWithFormat(iter, "ExportGridUsesSymmetry %d", (int)gridUsesSymmetry);
    naWriteBufferLineWithFormat(iter, "ExportMargin %f", exportMargin);
    naWriteBufferLineWithFormat(iter, "ExportPadding %f %f", exportPaddingX, exportPaddingY);
    naWriteBufferLineWithFormat(iter, "ExportFont %s", karo_font_titles[exportFont]);
    naWriteBufferLineWithFormat(iter, "ExportCompressHeight %d", (int)exportCompressHeight);
    naWriteBufferLineWithFormat(iter, "ExportComments %d %s", (int)exportAddComments, karo_docv4_comments_titles[exportCommentType]);
    naWriteBufferLineWithFormat(iter, "ExportUseCMYK %d", (int)exportUseCMYK);
    naWriteBufferLineWithFormat(iter, "ExportPrintPagination %s", karo_docv4_pagination_titles[pagination]);
  naWriteBufferLineWithFormat(iter, "End Section");
}



KARO_HDEF void karoCreateSerializedDocumentSymbolSection(const KaroDocument* doc, NABufferIterator* iter) {
  naWriteBufferLineWithFormat(iter, NA_NL_UNIX "Section Symbols");
  for(int64 i = 0; i < KARO_DOCUMENT_SYMBOL_COUNT; ++i) {
    const KaroSymbolData* symbolData = karoGetDocumentSymbolDataConst(doc, (KaroSymbolId)i);
    if(karoIsSymbolDataEmpty(symbolData)) {continue;}
    
    naWriteBufferLineWithFormat(iter, "Symbol %d", (int)i);
    NAString* plainsymbolname = naNewStringWithFormat(karoGetSymbolDataName(symbolData));
    NAString* escapedsymbolname = naNewStringCEscaped(plainsymbolname);
    naDelete(plainsymbolname);
    naWriteBufferLineWithFormat(iter, "Name \"%s\"", naGetStringUTF8Pointer(escapedsymbolname));
    naDelete(escapedsymbolname);
    naWriteBufferLineWithFormat(iter, "Ascii %c", karoGetSymbolDataAscii(symbolData));
    naWriteBufferLineWithFormat(iter, "Large %d", (karoGetSymbolDataLarge(symbolData) ? 1 : 0));
    naWriteBufferLineWithFormat(iter, "InvertBlack %d", (karoGetSymbolDataInvertBlack(symbolData) ? 1 : 0));
    NAString* escapedsymbolcode = naNewStringCEscaped(karoGetSymbolDataCode(symbolData));
    naWriteBufferLineWithFormat(iter, "Code \"%s\"", naGetStringUTF8Pointer(escapedsymbolcode));
    naDelete(escapedsymbolcode);
    naWriteBufferLineWithFormat(iter, "End Symbol");
  }
  naWriteBufferLineWithFormat(iter, "End Section");
}



KARO_HDEF void karoSerializeEdge(const KaroEdge* edge, NABufferIterator* iter) {
  const KaroJoin* join1;
  const KaroJoin* join2;
  karoGetEdgeMainJoinsConst(edge, &join1, &join2);
  naWriteBufferLineWithFormat(iter, "Edge");
  naWriteBufferLineWithFormat(iter, "StartJoin %f %f", karoGetJoinAnchorPos(join1).x, karoGetJoinAnchorPos(join1).y);
  naWriteBufferLineWithFormat(iter, "EndJoin %f %f", karoGetJoinAnchorPos(join2).x, karoGetJoinAnchorPos(join2).y);
  naWriteBufferLineWithFormat(iter, "Color %d", karoGetEdgeColor(edge));
  naWriteBufferLineWithFormat(iter, "Thickness %d", karoGetLineThickness(edge));
  naWriteBufferLineWithFormat(iter, "StartArrowHead %d", karoGetEdgeArrowHead1(edge));
  naWriteBufferLineWithFormat(iter, "EndArrowHead %d", karoGetEdgeArrowHead2(edge));
  naWriteBufferLineWithFormat(iter, "Flags %d", karoGetEdgeFlags(edge));
  naWriteBufferLineWithFormat(iter, "End Edge");
}



KARO_DEF void karoSerializeSubLayer(const KaroSubLayer* subLayer, NABufferIterator* iter) {
  const NATree* chunks = karoGetSubLayerChunksConst(subLayer);
  int64 chunkLength = (1 << KARO_CHUNKEXPONENT);

  NATreeIterator quadIter = naMakeTreeAccessor(chunks);
  while(naIterateTree(&quadIter, NA_NULL, NA_NULL)) {
    const KaroChunk* chunk = naGetTreeCurLeafConst(&quadIter);
    
    NAPos origin = *(NAPos*)naGetTreeCurLeafKey(&quadIter);
    naWriteBufferLineWithFormat(iter, "Chunk %f %f", origin.x, origin.y);
      NAString* database64 = naGetChunkDataBase64(chunk, chunkLength);
      if(!naIsStringEmpty(database64)) {naWriteBufferLineWithFormat(iter, "Data %s", naGetStringUTF8Pointer(database64));}
      naDelete(database64);
      NAString* colorbase64 = naGetChunkColorBase64(chunk, chunkLength);
      if(!naIsStringEmpty(colorbase64)) {naWriteBufferLineWithFormat(iter, "Color %s", naGetStringUTF8Pointer(colorbase64));}
      naDelete(colorbase64);
      const NAList* objlist = karoGetChunkObjects(chunk);

      NAListIterator listIter = naMakeListAccessor(objlist);
      while(naIterateList(&listIter)) {
        const KaroObject* obj = naGetListCurConst(&listIter);

        if(karoTickElement(obj)) {
        switch(karoGetElementType(obj)) {
          case KARO_ELEMENT_JOIN:
            break;
          case KARO_ELEMENT_EDGE:
            karoSerializeEdge((const KaroEdge*)obj, iter);
            break;
          default:
            break;
          }
        }
      }
      naClearListIterator(&listIter);

    naWriteBufferLineWithFormat(iter, "End Chunk");
  }
  naClearTreeIterator(&quadIter);
  naWriteBufferLineWithFormat(iter, "End Section");
}



KARO_HDEF void karoCreateSerializedDocumentLayerSection(const KaroDocument* doc, NABufferIterator* iter) {
  const KaroSubLayer* content = karoGetDocumentContentConst(doc);

  naWriteBufferLineWithFormat(iter, NA_NL_UNIX "Section Layer");
  karoSerializeSubLayer(content, iter);
}



KARO_DEF void karoCreateSerializedDocument_v4(const KaroDocument* doc, NABufferIterator* iter) {
  karoCreateSerializedDocumentSettingsSection(doc, iter);
  karoCreateSerializedDocumentSymbolSection(doc, iter);
  karoTick();
  karoCreateSerializedDocumentLayerSection(doc, iter);
}




// //////////////////////////////////////




KARO_HDEF NAArray* readTokenArray(NAArray* array, NAString* line) {
  NAList tokenlist;
  naInitList(&tokenlist);
  
  NABufferIterator lineIter = naMakeBufferAccessor(naGetStringBufferMutable(line));
  naLocateBufferAtStart(&lineIter, 0);
  NAString* token = naParseBufferToken(&lineIter);
  while(!naIsStringEmpty(token)) {
    naAddListLastMutable(&tokenlist, token);
    token = naParseBufferToken(&lineIter);
  }
  naDelete(token); // Delete the last, empty token.
  naClearBufferIterator(&lineIter);
  
  if(naGetListCount(&tokenlist) == 0) {
    naInitArray(array);
  }else{
    naInitArrayWithCount(array, sizeof(NAString*), naGetListCount(&tokenlist));
    size_t index = 0;
    NAListIterator listIter = naMakeListMutator(&tokenlist);
    while(naIterateList(&listIter)) {
      *((NAList**)naGetArrayElementMutable(array, index)) = naGetListCurMutable(&listIter);
      index++;
    }
    naClearListIterator(&listIter);
  }
  naClearList(&tokenlist, NA_NULL);
  return array;
}


KARO_HDEF void clearTokenArray(NAArray* array) {
  naForeachArraypMutable(array, naDelete);
  naClearArray(array);    
}


KARO_HDEF NAString* readTokenValue(NAString* line, NAUTF8Char* ident, NAList* errorList, size_t lineNum, NABool ignorewrongtoken) {
  NAString* value = NA_NULL;
  NABufferIterator lineIter = naMakeBufferAccessor(naGetStringBufferMutable(line));
  naLocateBufferAtStart(&lineIter, 0);
  NAString* token = naParseBufferToken(&lineIter);
  if(naEqualStringToUTF8CString(token, ident, NA_FALSE)) {
    value = naParseBufferRemainder(&lineIter);
  }else{
    if(!ignorewrongtoken) {
      naAddListLastMutable(errorList, karoAllocDocumentError(
        lineNum,
        KARO_DOCERROR_EXPECTED_TOKEN,
        naNewStringWithFormat(ident),
        NA_FALSE));
    }
  }
  naDelete(token);
  naClearBufferIterator(&lineIter);
  return value;
}



KARO_HDEF NAString* readLineOrEnd(NABufferIterator* iter, const NAUTF8Char* ident, NAList* errorList, NABool ignorewrongend) {
  NABool endfound = NA_FALSE;
  NAString* line = naParseBufferLine(iter, NA_TRUE);
  if(naIsStringEmpty(line)) {
    naAddListLastMutable(errorList, karoAllocDocumentError(
      naGetBufferLineNumber(iter),
      KARO_DOCERROR_NO_MORE_DATA,
      NA_NULL,
      NA_FALSE));
    naDelete(line);
    return NA_NULL;
  }

  NAString* value = readTokenValue(line, "End", errorList, naGetBufferLineNumber(iter), NA_TRUE);
  if(!value) {
    // There is no end.
  }else{
    if(naEqualStringToUTF8CString(value, ident, NA_FALSE)) {
      endfound = NA_TRUE;
    }else{
      if(!ignorewrongend) {
        naAddListLastMutable(errorList, karoAllocDocumentError(
          naGetBufferLineNumber(iter),
          KARO_DOCERROR_WRONG_END,
          NA_NULL,
          NA_FALSE));
      }
    }
    naDelete(value);
  }

  if(endfound) {
    naDelete(line);
    return NA_NULL;
  }else{
    return line;
  }
}



KARO_HDEF void readEnd(NABufferIterator* iter, const NAUTF8Char* ident, NAList* errorList) {
  NAString* line = naParseBufferLine(iter, NA_TRUE);
  if(naIsStringEmpty(line)) {
    naAddListLastMutable(errorList, karoAllocDocumentError(
      naGetBufferLineNumber(iter),
      KARO_DOCERROR_NO_MORE_DATA,
      NA_NULL,
      NA_FALSE));
    naDelete(line);
  }else{
    NAString* value = readTokenValue(line, "End", errorList, naGetBufferLineNumber(iter), NA_TRUE);
    if(!naEqualStringToUTF8CString(value, ident, NA_FALSE)) {
      naAddListLastMutable(errorList, karoAllocDocumentError(
        naGetBufferLineNumber(iter),
        KARO_DOCERROR_WRONG_END,
        NA_NULL,
        NA_FALSE));
    }
    naDelete(value);
    naDelete(line);
  }
}



KARO_HDEF void readInvalidPart(NABufferIterator* iter, const NAUTF8Char* ident, NAList* errorList) {
  NAString* line;
  while((line = readLineOrEnd(iter, ident, errorList, NA_TRUE))) {
    naDelete(line);
  }
}



KARO_HDEF int getEnumFromToken(NAString* token, const NAUTF8Char** stringArray, int arrayCount, int defaultValue) {
  for(int i = 0; i < arrayCount; ++i) {
    if(naEqualStringToUTF8CString(token, stringArray[i], NA_TRUE)) {
      return i;
    }
  }
  return defaultValue;
}



KARO_HDEF void karoDeserializeSettingsSection(KaroDocument* doc, NABufferIterator* iter, int64* dataChunkSize, NABool* rightHandedCoordSys, NAList* errorList) {
  KaroCanvas* canvas = karoNewCanvasWithCanvas(karoGetDocumentCanvas(doc));
  KaroExporter* exporter = karoNewExporterWithExporter(karoGetDocumentExporter(doc));
  
  NAString* line;
  while((line = readLineOrEnd(iter, "Section", errorList, NA_FALSE))) {
    NABufferIterator lineIter = naMakeBufferAccessor(naGetStringBufferMutable(line));
    naLocateBufferAbsolute(&lineIter, 0);
    NAString* keytoken = naParseBufferToken(&lineIter);
    if(naEqualStringToUTF8CString(keytoken, "Chunksize", NA_FALSE)) {
      NAString* value = naParseBufferRemainder(&lineIter);
      *dataChunkSize = (int64)naParseStringi64(value);
      naDelete(value);
    }else if(naEqualStringToUTF8CString(keytoken, "RightHandedCoordSys", NA_FALSE)) {
      NAString* value = naParseBufferRemainder(&lineIter);
      *rightHandedCoordSys = (NABool)naParseStringi64(value);
      naDelete(value);
      
    // Canvas:
    }else if(naEqualStringToUTF8CString(keytoken, "RasterAspect", NA_FALSE)) {
      NAString* value = naParseBufferRemainder(&lineIter);
      karoSetCanvasAspect(canvas, (KaroRasterAspect)getEnumFromToken(
        value,
        karo_docv4_raster_aspect_titles,
        KARO_RASTER_ASPECT_COUNT,
        KARO_RASTER_ASPECT_SQUARE));
      naDelete(value);
    }else if(naEqualStringToUTF8CString(keytoken, "GridType", NA_FALSE)) {
      NAString* value = naParseBufferRemainder(&lineIter);
      karoSetCanvasGridType(canvas, (KaroGridType)getEnumFromToken(
        value,
        karo_docv4_grid_type_titles,
        KARO_GRID_TYPE_COUNT,
        KARO_GRID_TYPE_RECTANGLES));
      naDelete(value);
    }else if(naEqualStringToUTF8CString(keytoken, "Subdivisions", NA_FALSE)) {
      NAString* visibleValue = naParseBufferToken(&lineIter);
      NAString* countValue = naParseBufferRemainder(&lineIter);
      karoSetCanvasGridSubdivisionsVisible(canvas, (NABool)naParseStringi64(visibleValue));
      karoSetCanvasGridSubDivisionsCount(canvas, (size_t)naParseStringi64(countValue));
      naDelete(visibleValue);
      naDelete(countValue);
    }else if(naEqualStringToUTF8CString(keytoken, "GridSpacing", NA_FALSE)) {
      NAString* value = naParseBufferToken(&lineIter);
      NAString* unitValue = naParseBufferRemainder(&lineIter);
      KaroLengthUnit unit = (KaroLengthUnit)getEnumFromToken(
        unitValue,
        karo_unit_length_titles,
        KARO_LENGTH_UNIT_COUNT,
        KARO_LENGTH_UNIT_POINT);
      karoSetCanvasGridSpacing(canvas, karoUnitToPt(naParseStringDouble(value), unit));
      karoSetCanvasGridSpacingUnit(canvas, unit);
      naDelete(value);
      naDelete(unitValue);
    }else if(naEqualStringToUTF8CString(keytoken, "GridLinesWidth", NA_FALSE)) {
      NAString* value = naParseBufferToken(&lineIter);
      NAString* unitValue = naParseBufferRemainder(&lineIter);
      KaroLengthUnit unit = (KaroLengthUnit)getEnumFromToken(
        unitValue,
        karo_unit_length_titles,
        KARO_LENGTH_UNIT_COUNT,
        KARO_LENGTH_UNIT_POINT);
      karoSetCanvasGridLinesWidth(canvas, karoUnitToPt(naParseStringDouble(value), unit));
      karoSetCanvasGridLinesWidthUnit(canvas, unit);
      naDelete(value);
      naDelete(unitValue);
    }else if(naEqualStringToUTF8CString(keytoken, "PageBoundariesVisible", NA_FALSE)) {
      NAString* value = naParseBufferRemainder(&lineIter);
      karoSetCanvasPageBoundariesVisible(canvas, (NABool)naParseStringi64(value));
      naDelete(value);

    // Exporter:
    }else if(naEqualStringToUTF8CString(keytoken, "ExportBorderVisible", NA_FALSE)) {
      NAString* value = naParseBufferRemainder(&lineIter);
      karoSetExporterBorderVisible(exporter, (NABool)naParseStringi64(value));
      naDelete(value);
    }else if(naEqualStringToUTF8CString(keytoken, "ExportGridVisible", NA_FALSE)) {
      NAString* value = naParseBufferRemainder(&lineIter);
      karoSetExporterGridVisible(exporter, (NABool)naParseStringi64(value));
      naDelete(value);
    }else if(naEqualStringToUTF8CString(keytoken, "ExportGridUsesSymmetry", NA_FALSE)) {
      NAString* value = naParseBufferRemainder(&lineIter);
      karoSetExporterUseSymmetry(exporter, (NABool)naParseStringi64(value));
      naDelete(value);
    }else if(naEqualStringToUTF8CString(keytoken, "ExportMargin", NA_FALSE)) {
      NAString* value = naParseBufferRemainder(&lineIter);
      karoSetExporterMargin(exporter, naParseStringDouble(value));
      naDelete(value);
    }else if(naEqualStringToUTF8CString(keytoken, "ExportPadding", NA_FALSE)) {
      NAString* valueX = naParseBufferToken(&lineIter);
      NAString* valueY = naParseBufferRemainder(&lineIter);
      karoSetExporterPaddingX(exporter, naParseStringDouble(valueX));
      karoSetExporterPaddingY(exporter, naParseStringDouble(valueY));
      naDelete(valueX);
      naDelete(valueY);
    }else if(naEqualStringToUTF8CString(keytoken, "ExportFont", NA_FALSE)) {
      NAString* value = naParseBufferRemainder(&lineIter);
      karoSetExporterFont(exporter, (KaroMonospaceFont)getEnumFromToken(
        value,
        karo_font_titles,
        KARO_MONOSPACE_FONT_COUNT,
        KARO_MONOSPACE_FONT_COURIER));
      naDelete(value);
    }else if(naEqualStringToUTF8CString(keytoken, "ExportCompressHeight", NA_FALSE)) {
      NAString* value = naParseBufferRemainder(&lineIter);
      karoSetExporterCompressHeight(exporter, (NABool)naParseStringi64(value));
      naDelete(value);
    }else if(naEqualStringToUTF8CString(keytoken, "ExportComments", NA_FALSE)) {
      NAString* addValue = naParseBufferToken(&lineIter);
      NAString* commentValue = naParseBufferRemainder(&lineIter);
      karoSetExporterAddComments(exporter, (NABool)naParseStringi64(addValue));
      karoSetExporterCommentType(exporter, (KaroCommentType)getEnumFromToken(
        commentValue,
        karo_docv4_comments_titles,
        KARO_COMMENT_TYPE_COUNT,
        KARO_COMMENT_TYPE_NONE));
      naDelete(addValue);
      naDelete(commentValue);
    }else if(naEqualStringToUTF8CString(keytoken, "ExportUseCMYK", NA_FALSE)) {
      NAString* value = naParseBufferRemainder(&lineIter);
      karoSetExporterUseCMYK(exporter, (NABool)naParseStringi64(value));
      naDelete(value);
    }else if(naEqualStringToUTF8CString(keytoken, "ExportPrintPagination", NA_FALSE)) {
      NAString* value = naParseBufferRemainder(&lineIter);
      karoSetExporterPagination(exporter, (KaroPagination)getEnumFromToken(
        value,
        karo_docv4_pagination_titles,
        KARO_PAGINATION_COUNT,
        KARO_PAGINATION_FIT_ON_ONE_PAGE));
      naDelete(value);
    
    // Error
    }else{
      naAddListLastMutable(errorList, karoAllocDocumentError(
        iter->lineNum,
        KARO_DOCERROR_UNEXPECTED_KEY,
        naNewStringExtraction(keytoken, 0, -1),
        NA_FALSE));
    }
    naDelete(keytoken);
    naClearBufferIterator(&lineIter);
    naDelete(line);
  }
  
  karoSetDocumentCanvas(doc, canvas);
  karoSetDocumentExporter(doc, exporter);
}



KARO_HDEF void karoDeserializeSymbolSection(KaroDocument* doc, NABufferIterator* iter, NAList* errorList) {
  NAString* line;

  karoEmptyAllDocumentSymbolDatas(doc);

  while((line = readLineOrEnd(iter, "Section", errorList, NA_FALSE))) {
    NAString* symbolIndexStr = readTokenValue(line, "Symbol", errorList, naGetBufferLineNumber(iter), NA_FALSE);
    naDelete(line);
    line = naParseBufferLine(iter, NA_TRUE);
    NAString* symbolNameStr = readTokenValue(line, "Name", errorList, naGetBufferLineNumber(iter), NA_FALSE);
    NAString* symbolNameStrContent;
    if(naGetStringByteSize(symbolNameStr) <= 2) {
      #ifndef NDEBUG
        if(naGetStringByteSize(symbolNameStr) < 2)
          karoError("String smaller than zero");
      #endif
      symbolNameStrContent = naNewString();
    }else{
      symbolNameStrContent = naNewStringWithBufferExtraction(naGetStringBufferMutable(symbolNameStr), naMakeRangei64E(1, (int64)naGetStringByteSize(symbolNameStr) - 2));
    }
    naDelete(symbolNameStr);
    naDelete(line);
    line = naParseBufferLine(iter, NA_TRUE);
    NAString* symbolAscStr = readTokenValue(line, "Ascii", errorList, naGetBufferLineNumber(iter), NA_FALSE);
    naDelete(line);
    line = naParseBufferLine(iter, NA_TRUE);
    NAString* symbolLargeStr = readTokenValue(line, "Large", errorList, naGetBufferLineNumber(iter), NA_FALSE);
    naDelete(line);
    line = naParseBufferLine(iter, NA_TRUE);
    NAString* symbolInvertBlackStr = readTokenValue(line, "InvertBlack", errorList, naGetBufferLineNumber(iter), NA_FALSE);
    naDelete(line);
    line = naParseBufferLine(iter, NA_TRUE);
    NAString* symbolCodeStr = readTokenValue(line, "Code", errorList, naGetBufferLineNumber(iter), NA_FALSE);
    NAString* symbolCodeStrDecoded = naNewStringCUnescaped(symbolCodeStr);
    NAString* symbolCodeStrContent = naNewStringWithBufferExtraction(naGetStringBufferMutable(symbolCodeStrDecoded), naMakeRangei64(1, (int64)naGetStringByteSize(symbolCodeStrDecoded) - 2));
    naDelete(symbolCodeStr);
    naDelete(symbolCodeStrDecoded);
    naDelete(line);
    
    int64 index = naParseStringi64(symbolIndexStr);
    KaroSymbolData* symbolData = karoGetDocumentSymbolDataMutable(doc, (KaroSymbolId)index);

    karoSetSymbolDataAscii(symbolData, naGetStringChar(symbolAscStr, 0));
    karoSetSymbolDataName(symbolData, naGetStringUTF8Pointer(symbolNameStrContent));
    karoSetSymbolDataLarge(symbolData, (naParseStringu8(symbolLargeStr) ? NA_TRUE : NA_FALSE));
    karoSetSymbolDataInvertBlack(symbolData, (naParseStringu8(symbolInvertBlackStr) ? NA_TRUE : NA_FALSE));
    karoSetSymbolDataCode(symbolData, naGetStringUTF8Pointer(symbolCodeStrContent));

    naDelete(symbolIndexStr);
    naDelete(symbolNameStrContent);
    naDelete(symbolAscStr);
    naDelete(symbolLargeStr);
    naDelete(symbolInvertBlackStr);
    naDelete(symbolCodeStrContent);
    readEnd(iter, "Symbol", errorList);
  }
}



KARO_HDEF void karoDeserializeEdge(KaroSubLayer* subLayer, NABufferIterator* iter, NABool rightHandedCoordSys, int64 docFormatVersion, NAList* errorList) {
  NAString* line;
  NAArray tokenarray;

  KaroJoin* join1 = NA_NULL;
  KaroJoin* join2 = NA_NULL;
  KaroColorId color = 0;
  KaroLineThickness thickness = KARO_LINE_THICKNESS_1;
  KaroArrowHead arrowHead1 = KARO_ARROW_HEAD_NONE;
  KaroArrowHead arrowHead2 = KARO_ARROW_HEAD_NONE;
  uint32 flags = 0;

  while((line = readLineOrEnd(iter, "Edge", errorList, NA_FALSE))) {
    readTokenArray(&tokenarray, line);
    naDelete(line);
    NAString* key = naGetArrayElementpMutable(&tokenarray, 0);

    if(naEqualStringToUTF8CString(key, "StartJoin", NA_TRUE)) {
      NAPos pos = naMakePos(naParseStringDouble(naGetArrayElementpMutable(&tokenarray, 1)), naParseStringDouble(naGetArrayElementpMutable(&tokenarray, 2)));
      if(!rightHandedCoordSys) {pos.y = -pos.y;}
      join1 = karoCreateSubLayerJoin(subLayer, pos);
    }else if(naEqualStringToUTF8CString(key, "EndJoin", NA_TRUE)) {
      NAPos pos = naMakePos(naParseStringDouble(naGetArrayElementpMutable(&tokenarray, 1)), naParseStringDouble(naGetArrayElementpMutable(&tokenarray, 2)));
      if(!rightHandedCoordSys) {pos.y = -pos.y;}
      join2 = karoCreateSubLayerJoin(subLayer, pos);
    }else if(naEqualStringToUTF8CString(key, "Color", NA_TRUE)) {
      color = (KaroColorId)naParseStringi64(naGetArrayElementpMutable(&tokenarray, 1));
    }else if(naEqualStringToUTF8CString(key, "Thickness", NA_TRUE)) {
      thickness = (KaroLineThickness)naParseStringi64(naGetArrayElementpMutable(&tokenarray, 1));
    }else if(naEqualStringToUTF8CString(key, "StartArrowHead", NA_TRUE)) {
      arrowHead1 = (KaroArrowHead)naParseStringi64(naGetArrayElementpMutable(&tokenarray, 1));
    }else if(naEqualStringToUTF8CString(key, "EndArrowHead", NA_TRUE)) {
      arrowHead2 = (KaroArrowHead)naParseStringi64(naGetArrayElementpMutable(&tokenarray, 1));
    }else if(naEqualStringToUTF8CString(key, "Flags", NA_TRUE)) {
      flags = naParseStringu32(naGetArrayElementpMutable(&tokenarray, 1));
    }else{
      naAddListLastMutable(errorList, karoAllocDocumentError(
        iter->lineNum,
        KARO_DOCERROR_UNEXPECTED_KEY,
        naNewStringExtraction(key, 0, -1),
        NA_FALSE));
    }

    clearTokenArray(&tokenarray);
  }
  
  // Convert old arrow flags to new arrow entries
  if(docFormatVersion < 5) {
    uint32 oldFlags = flags;
    flags = 0;
    
    #define KARO_DEPRECATED_EDGE_FLAG_ARROW_1_MASK 0x0f
    #define KARO_DEPRECATED_EDGE_FLAG_ARROW_1_NONE 0x00
    #define KARO_DEPRECATED_EDGE_FLAG_ARROW_1_OUT  0x01
    #define KARO_DEPRECATED_EDGE_FLAG_ARROW_1_IN   0x02

    #define KARO_DEPRECATED_EDGE_FLAG_ARROW_2_MASK 0xf0
    #define KARO_DEPRECATED_EDGE_FLAG_ARROW_2_NONE 0x00
    #define KARO_DEPRECATED_EDGE_FLAG_ARROW_2_OUT  0x10
    #define KARO_DEPRECATED_EDGE_FLAG_ARROW_2_IN   0x20

    if((oldFlags & KARO_DEPRECATED_EDGE_FLAG_ARROW_1_MASK) == KARO_DEPRECATED_EDGE_FLAG_ARROW_1_OUT) {
      arrowHead1 = KARO_ARROW_HEAD_FILLED_POINTY;
    }
    if((oldFlags & KARO_DEPRECATED_EDGE_FLAG_ARROW_1_MASK) == KARO_DEPRECATED_EDGE_FLAG_ARROW_1_IN) {
      arrowHead1 = KARO_ARROW_HEAD_FILLED_POINTY;
      flags |= KARO_ARROW_1_DIRECTION_IN;
    }
    if((oldFlags & KARO_DEPRECATED_EDGE_FLAG_ARROW_2_MASK) == KARO_DEPRECATED_EDGE_FLAG_ARROW_2_OUT) {
      arrowHead2 = KARO_ARROW_HEAD_FILLED_POINTY;
    }
    if((oldFlags & KARO_DEPRECATED_EDGE_FLAG_ARROW_2_MASK) == KARO_DEPRECATED_EDGE_FLAG_ARROW_2_IN) {
      arrowHead2 = KARO_ARROW_HEAD_FILLED_POINTY;
      flags |= KARO_ARROW_2_DIRECTION_IN;
    }
  }
  
  karoCreateSubLayerEdge(subLayer, join1, join2, color, thickness, arrowHead1, arrowHead2, flags);
}



KARO_DEF void karoDeserializeSubLayer(KaroSubLayer* subLayer, NABufferIterator* iter, int64 dataChunkSize, NABool rightHandedCoordSys, int64 docFormatVersion, NAList* errorList) {
  NATree* chunks = karoGetSubLayerChunksMutable(subLayer);
  NAString* line;
  NAArray tokenarray;
  NATreeIterator quadIter = naMakeTreeModifier(chunks);

  while((line = readLineOrEnd(iter, "Section", errorList, NA_FALSE))) {
    readTokenArray(&tokenarray, line);
    naDelete(line);
    NAString* key = naGetArrayElementpMutable(&tokenarray, 0);
    
    if(!naEqualStringToUTF8CString(key, "Chunk", NA_TRUE)) {
      naAddListLastMutable(errorList, karoAllocDocumentError(
        naGetBufferLineNumber(iter),
        KARO_DOCERROR_UNKNOWN_GROUP,
        naNewStringWithFormat(naGetStringUTF8Pointer(key)),
        NA_FALSE));
      readInvalidPart(iter, "Chunk", errorList);
      clearTokenArray(&tokenarray);
    }else{
      NAPos dataorigin;
      dataorigin.x = naRound(naParseStringDouble(naGetArrayElementpMutable(&tokenarray, 1)));
      dataorigin.y = naRound(naParseStringDouble(naGetArrayElementpMutable(&tokenarray, 2)));
      clearTokenArray(&tokenarray);

      naLocateTreeKey(&quadIter, &dataorigin, NA_FALSE);
//      KaroChunk* chunk = naGetQuadTreeCurMutable(&quadIter, NA_TRUE);
//      NAPosi chunkorigin = naGetQuadTreeCurRect(&quadIter).pos;
      
      while((line = readLineOrEnd(iter, "Chunk", errorList, NA_FALSE))) {
        readTokenArray(&tokenarray, line);
        key = naGetArrayElementpMutable(&tokenarray, 0);

        if(naEqualStringToUTF8CString(key, "Data", NA_TRUE)) {
          NAString* datastr = naGetArrayElementpMutable(&tokenarray, 1);
          NABuffer* databuf = naCreateBufferWithStringBase64Decoded(datastr);
          
          NABufferIterator bufIter = naMakeBufferAccessor(databuf);
          KaroCellData data = {0, KARO_COLOR_BLACK};
          for(int64 y = 0; y < dataChunkSize; y++) {
            for(int64 x = 0; x < dataChunkSize; x++) {
              NAPosi64 pos = naMakePosi64(x + (int64)dataorigin.x, y + (int64)dataorigin.y);
              if(!rightHandedCoordSys) {pos.y = -pos.y;}
              data.symbolId = naReadBufferu8(&bufIter);
              if(data.symbolId) {
                karoRefSubLayerCellData(subLayer, data, pos, NA_TRUE);
              }
            }
          }
          
          naClearBufferIterator(&bufIter);
          naRelease(databuf);
        }else if(naEqualStringToUTF8CString(key, "Color", NA_TRUE)) {
          NAString* colorstr = naGetArrayElementpMutable(&tokenarray, 1);
          NABuffer* colorbuf = naCreateBufferWithStringBase64Decoded(colorstr);

          NABufferIterator bufIter = naMakeBufferAccessor(colorbuf);
          for(int64 y = 0; y < dataChunkSize; y++) {
            for(int64 x = 0; x < dataChunkSize; x++) {
              NAPosi64 pos = naMakePosi64(x + (int64)dataorigin.x, y + (int64)dataorigin.y);
              if(!rightHandedCoordSys) {pos.y = -pos.y;}
              KaroCellData data = karoGetSubLayerCellData(subLayer, pos);
              data.colorId = naReadBufferu8(&bufIter);
              karoRefSubLayerCellData(subLayer, data, pos, NA_TRUE);
            }
          }

          naClearBufferIterator(&bufIter);
          naRelease(colorbuf);
        }else if(naEqualStringToUTF8CString(key, "Edge", NA_TRUE)) {
          karoDeserializeEdge(subLayer, iter, rightHandedCoordSys, docFormatVersion, errorList);
        }else{
          naAddListLastMutable(errorList, karoAllocDocumentError(
            iter->lineNum,
            KARO_DOCERROR_UNEXPECTED_KEY,
            naNewStringExtraction(key, 0, -1),
            NA_FALSE));
        }
        
        clearTokenArray(&tokenarray);
        naDelete(line);
      }
    }
  }

  naClearTreeIterator(&quadIter);
}



KARO_HDEF void readLayerSection(KaroDocument* doc, NABufferIterator* iter, int64 dataChunkSize, NABool rightHandedCoordSys, int64 docFormatVersion, NAList* errorList) {
  KaroSubLayer* content = karoGetDocumentContentMutable(doc);
  
  karoDeserializeSubLayer(content, iter, dataChunkSize, rightHandedCoordSys, docFormatVersion, errorList);
  NATree* chunks = karoGetSubLayerChunksMutable(content);
  
  naUpdateTree(chunks);
}



KARO_DEF void karoReadDocV4FromBuffer(KaroDocument* doc, NABufferIterator* iter, int64 docFormatVersion, NAList* errorList) {
  NABool continuereading = NA_TRUE;
  int64 dataChunkSize = KARO_CHUNKSIZE;
  NABool rightHandedCoordSys = NA_FALSE;
  while(NA_TRUE) {
    NAString* line = naParseBufferLine(iter, NA_TRUE);
    if(naIsStringEmpty(line)) {
      naDelete(line);
      break;
    }

    NAString* value = readTokenValue(line, "Section", errorList, naGetBufferLineNumber(iter), NA_FALSE);
    if(value) {
      if(naEqualStringToUTF8CString(value, "Settings", NA_FALSE)) {
        karoDeserializeSettingsSection(doc, iter, &dataChunkSize, &rightHandedCoordSys, errorList);
      }else if(naEqualStringToUTF8CString(value, "Symbols", NA_FALSE)) {
        karoDeserializeSymbolSection(doc, iter, errorList);
      }else if(naEqualStringToUTF8CString(value, "Layer", NA_FALSE)) {
        readLayerSection(doc, iter, dataChunkSize, rightHandedCoordSys, docFormatVersion, errorList);
      }else{
        naAddListLastMutable(errorList, karoAllocDocumentError(
          naGetBufferLineNumber(iter),
          KARO_DOCERROR_UNKNOWN_GROUP,
          naNewStringWithFormat(naGetStringUTF8Pointer(value)),
          NA_FALSE));
        readInvalidPart(iter, "Section", errorList);    
        #ifndef NDEBUG
          karoError("Invalid section read and overjumped");
        #endif    
      }
      naDelete(value);
    }else{
      continuereading = NA_FALSE;
    }
    
    naDelete(line);
    if(!continuereading) {break;}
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
