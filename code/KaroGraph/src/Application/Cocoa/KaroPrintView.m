
#include "NABase/NABase.h"
#if NA_OS == NA_OS_MAC_OS_X

#import <Cocoa/Cocoa.h>
#include "../KaroCommon.h"

#include "../../Business/KaroCanvas.h"
#include "../../Business/KaroDocument.h"
#include "../../Business/KaroExporter.h"
#include "../../Business/KaroLayer.h"
#include "../../Business/KaroWork.h"
#include "../../Presentation/OutputContexts/KaroOutputContext.h"

#include "NAApp/macOS/NACocoaLegacy.h"


@interface KaroPrintView : NSView {
  const KaroWork* work;
}
+ (void)printWork:(const KaroWork*)work;
- (id)initWithWork:(const KaroWork*)newwork;
- (void)drawRect:(NSRect)rect;
@end



KARO_UIDEF void karoPrintWork(const KaroWork* work) {
  [KaroPrintView printWork:work];
}



@implementation KaroPrintView

+ (void)printWork:(const KaroWork*)work {
  KaroPrintView* printView = [[KaroPrintView alloc] initWithWork:work];
  
  NSPrintInfo* printInfo = [NSPrintInfo sharedPrintInfo];

  NSRect bounds = [printInfo imageablePageBounds];
  NSSize pageSize = [printInfo paperSize];
  NASize printingBounds = karoGetWorkPrintableArea(work);
  NAPos centerOffset = naMakePos(
    (bounds.size.width - printingBounds.width) * .5,
    (bounds.size.height - printingBounds.height) * .5);

  KaroPagination pagination = karoGetWorkExportPagination(work);

  [printInfo setTopMargin:pageSize.height - (bounds.origin.y + centerOffset.y + printingBounds.height)];
  [printInfo setRightMargin:pageSize.width - (bounds.origin.x + centerOffset.x + printingBounds.width)];
  [printInfo setBottomMargin:bounds.origin.y + centerOffset.y];
  [printInfo setLeftMargin:bounds.origin.x + centerOffset.x];

  if(pagination == KARO_PAGINATION_FIT_ON_ONE_PAGE) {
    [printInfo setHorizontallyCentered:YES];
    [printInfo setVerticallyCentered:YES];
    [printInfo setHorizontalPagination:NAPrintingPaginationModeFit];
    [printInfo setVerticalPagination:NAPrintingPaginationModeFit];
  }else{
    [printInfo setHorizontallyCentered:NO];
    [printInfo setVerticallyCentered:NO];
    [printInfo setHorizontalPagination:NAPrintingPaginationModeAutomatic];
    [printInfo setVerticalPagination:NAPrintingPaginationModeAutomatic];
  }
  
  NSPrintOperation *op = [NSPrintOperation
              printOperationWithView:printView
              printInfo:printInfo];
  [op setShowsPrintPanel:YES];
  
  [op runOperation];
              
  NA_COCOA_RELEASE(printView);
}

- (id)initWithWork:(const KaroWork*)newwork{
  work = newwork;
  const KaroDocument* doc = karoGetWorkDocumentConst(work);
  const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
  const KaroExporter* exporter = karoGetDocumentExporter(doc);
  KaroRasterAspect aspect = karoGetCanvasRasterAspect(canvas);
  KaroPagination pagination = karoGetWorkExportPagination(work);
  double paddingX = karoGetExporterPaddingX(exporter);
  double paddingY = karoGetExporterPaddingY(exporter);

  NASize hakaSize = karoGetRasterAspectHakaSize(aspect, karoGetCanvasGridSpacing(canvas));
  NARecti64 workBounds = karoGetWorkBounds(work);
  NASize printingBounds = karoGetWorkPrintableArea(work);

  // Add a projection which shrinks everything by 2 karos such that all lines
  // and big symbols are not cut off.
  NSRect viewRect;
  if(pagination == KARO_PAGINATION_FIT_ON_ONE_PAGE) {
    viewRect = NSMakeRect(
      0., 0.,
      (workBounds.size.width + 2 * paddingX - 1) * hakaSize.width,
      (workBounds.size.height + 2 * paddingY - 1) * hakaSize.height);
  }else{
    NAPos startPos = naMakePos(
      workBounds.pos.x * hakaSize.width - naMod(workBounds.pos.x * hakaSize.width, printingBounds.width),
      workBounds.pos.y * hakaSize.height - naMod(workBounds.pos.y * hakaSize.height, printingBounds.height));
    double xRemainder = naMod(naGetRecti64MaxX(workBounds) * hakaSize.width, printingBounds.width);
    double yRemainder = naMod(naGetRecti64MaxY(workBounds) * hakaSize.height, printingBounds.height);
    NAPos endPos = naMakePos(
      naGetRecti64MaxX(workBounds) * hakaSize.width - xRemainder,
      naGetRecti64MaxY(workBounds) * hakaSize.height - yRemainder);
    if(!naAlmostZero(xRemainder)) { endPos.x += printingBounds.width;}
    if(!naAlmostZero(yRemainder)) { endPos.y += printingBounds.height;}

    viewRect = NSMakeRect(
      0., 0.,
      endPos.x - startPos.x,
      endPos.y - startPos.y);
  }
  
  if(viewRect.size.width < 1 || viewRect.size.height < 1)
    return [super initWithFrame:NSMakeRect(0, 0, printingBounds.width, printingBounds.height)];
  else
    return [super initWithFrame:viewRect];
}


- (void)drawRect:(NSRect)rect{
  NA_UNUSED(rect);
  if (![NSGraphicsContext currentContextDrawingToScreen]) {
    const KaroLayer* layer = karoGetWorkLayerConst(work);
    const KaroDocument* doc = karoGetWorkDocumentConst(work);
    const KaroCanvas* canvas = karoGetDocumentCanvas(doc);
    const KaroExporter* exporter = karoGetDocumentExporter(doc);
    KaroRasterAspect aspect = karoGetCanvasRasterAspect(canvas);
    KaroPagination pagination = karoGetWorkExportPagination(work);
    NABool printGrid = karoGetExporterGridVisible(exporter);
    NABool useCMYK = karoGetExporterUseCMYK(exporter);
    double paddingX = karoGetExporterPaddingX(exporter);
    double paddingY = karoGetExporterPaddingY(exporter);

    NARecti64 workBounds = karoGetWorkBounds(work);
    NASize hakaSize = karoGetRasterAspectHakaSize(aspect, karoGetCanvasGridSpacing(canvas));
    
    // Make a continuous rect out of this.
    NARect paddingRect;
    
    if(pagination == KARO_PAGINATION_FIT_ON_ONE_PAGE) {
      paddingRect = naMakeRectS(
        (workBounds.pos.x - paddingX) * hakaSize.width,
        (workBounds.pos.y - paddingY) * hakaSize.height,
        (workBounds.size.width + 2 * paddingX - 1) * hakaSize.width,
        (workBounds.size.height + 2 * paddingY - 1) * hakaSize.height);
    }else{
      NASize printingBounds = karoGetWorkPrintableArea(work);
      NAPos startPos = naMakePos(
        workBounds.pos.x * hakaSize.width - naMod(workBounds.pos.x * hakaSize.width, printingBounds.width),
        workBounds.pos.y * hakaSize.height - naMod(workBounds.pos.y * hakaSize.height, printingBounds.height));
      double xRemainder = naMod((naGetRecti64MaxX(workBounds) - 0) * hakaSize.width, printingBounds.width);
      double yRemainder = naMod((naGetRecti64MaxY(workBounds) - 0) * hakaSize.height, printingBounds.height);
      NAPos endPos = naMakePos(
        (naGetRecti64MaxX(workBounds) - 0) * hakaSize.width - xRemainder,
        (naGetRecti64MaxY(workBounds) - 0) * hakaSize.height - yRemainder);
      if(!naAlmostZero(xRemainder)) { endPos.x += printingBounds.width;}
      if(!naAlmostZero(yRemainder)) { endPos.y += printingBounds.height;}
      paddingRect = naMakeRectCombination(startPos, endPos);
    }
   
    CGContextRef systemContext = (CGContextRef)[[NSGraphicsContext currentContext] CGContext];

    karoTick();
    KaroOutputContext* outputContext = karoAllocOutputContext(
      KARO_DRAW_TARGET_PDF,
      systemContext,
      useCMYK);
    karoActivateOutputContext(outputContext, paddingRect);
      
    karoSetOutputContextEnvironmentSettings(
      outputContext,
      karoGetDocumentCanvas(doc),
      karoGetDocumentExporter(doc));

    // Note for the future: paddingRect isn't actually used in the startPage
    // function. Instead, the computation from the init function is used.
    karoStartOutputContextPage(outputContext, naMakeRectS(0., 0., 1., 1.), NA_NULL);

    if(printGrid) {
      NABool exportCMYK = false;
      NARecti64 gridRect = naMakeRecti64Combination(
        naMakePosi64(
          (int64)naFloor(paddingRect.pos.x),
          (int64)naFloor(paddingRect.pos.y)),
        naMakePosi64(
          (int64)naCeil(naGetRectEndX(paddingRect)),
          (int64)naCeil(naGetRectEndY(paddingRect))));
      karoSetOutputContextLineWidth(outputContext, 1.);
      karoSetOutputContextClipRect(outputContext, &paddingRect);
      karoDrawCanvasGrid(
        outputContext,
        canvas,
        karoMakeRectWithRecti64(gridRect),
        exportCMYK ? 1. : KARO_RULER_OPACITY_DEFAULT,
        .5);
      karoSetOutputContextClipRect(outputContext, NA_NULL);
    }

    karoDrawLayerInRecti(layer, NA_NULL, outputContext, doc, NA_FALSE);
    karoEndOutputContextPage(outputContext);

    karoDeactivateOutputContext(outputContext);
    karoDeallocOutputContext(outputContext);
  }
}



@end

#endif // NA_OS == NA_OS_MAC_OS_X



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
