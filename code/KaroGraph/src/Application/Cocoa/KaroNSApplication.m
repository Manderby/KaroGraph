
#include "NABase/NABase.h"
#if NA_OS == NA_OS_MAC_OS_X



#import <Cocoa/Cocoa.h>

#include "NAApp/NAApp.h"
#include "NAUtility/NANotifier.h"
#include "NAApp/NAPreferences.h"
#include "NAApp/macOS/NACocoaLegacy.h"
#include "../KaroApplication.h"
#include "../KaroModalInfo.h"
#include "../KaroPreferences.h"
#include "../KaroTranslator.h"
#include "../KaroWorkManager.h"
#include "../../Business/KaroWork.h"
#include "../../Business/Zone/KaroZone.h"
#include "../../Presentation/ToolsControllers/KaroToolsController.h"
#include "../../Presentation/KaroUIManager.h"
#include "../../Presentation/OutputContexts/KaroOutputContext.h"
#include "../../Presentation/OutputContexts/KaroMetalContext.h"

#import <QuartzCore/CAMetalLayer.h>
#include <Metal/Metal.h>



KARO_UIDEF NABool isOpenGLAPIAvailable() {
  void* openGLLib = karoGetOpenGLLib();
  return openGLLib != NA_NULL;
}



KARO_UIDEF NABool isMetalAPIAvailable() {
  // Availability, see CAMetalLayer.h
  #ifdef __MAC_10_11
    static int available = -1;
    if(available == -1) {
      void* metalLib = karoGetMetalLib();
      available = metalLib && [CAMetalLayer instancesRespondToSelector:@selector(device)];
      if(available) {
        id device = MTLCreateSystemDefaultDevice();
        if(!device) {
          // This is a hugely important test! The metal framework being available
          // is not a sufficiently enough condition for metal to work. It needs
          // to be supported by the hardware. Hence, testing if a default device
          // can be created results nil in case it is not and therefore, Metal
          // should not be used.
          available = 0;
        }else{
          KaroOutputContext* testContext = karoAllocOutputContext(
            KARO_DRAW_TARGET_METAL,
            NA_NULL,
            NA_FALSE);

          // Draw a test 2x2 image with the two left pixels 50% grey
          NARect rect = naMakeRectS(0, 0, 2, 2);

          karoActivateOutputContext(testContext, rect);

          #define OFFSCREEN_TEST_DATASIZE (2 * 2 * 4 * sizeof(uint8))
          uint8 goalData[OFFSCREEN_TEST_DATASIZE] = {
            0x40, 0x40, 0x40, 0x80,
            0x00, 0x00, 0x00, 0x00,
            0x40, 0x40, 0x40, 0x80,
            0x00, 0x00, 0x00, 0x00};
          
          karoSetOutputContextStrokeColorId(testContext, KARO_COLOR_TRANSPARENT);
          karoSetOutputContextFillColorId(testContext, KARO_COLOR_TEST);
          float backingColor[4] = {0., 0., 0., 0.};
          NABorder2D border = {0, 1, 0, 2};
          karoStartOutputContextPage(testContext, rect, backingColor);
          karoDrawRect(testContext, border);
          karoEndOutputContextPage(testContext);

          KaroPixelBuffer pixelBuffer;
          karoEmitOutputContextToPixelBuffer(testContext, &pixelBuffer);
          
          if(memcmp(goalData, pixelBuffer.buf, OFFSCREEN_TEST_DATASIZE)) {
            available = 0;
          }
          naFree(pixelBuffer.buf);

          karoDeactivateOutputContext(testContext);
          karoDeallocOutputContext(testContext);
          NA_COCOA_RELEASE(device);
        }
      }
    }
    return available ? YES : NO;
  #else
    return NO;
  #endif
}



KARO_UIDEF NASize karoGetApplicationPageBounds() {
  return naMakeSizeWithNSSize([[NSPrintInfo sharedPrintInfo] imageablePageBounds].size);
}



KARO_UIDEF void karoOpenPageLayout() {
  [NSApp runPageLayout: nil];
  naPublish(
    karoGetApplicationUIManager(),
    karoGetUIManagerTopic(),
    visualRepresentationChanged,
    NA_NULL);
}



@interface KaroNSApplication : NSApplication <NSApplicationDelegate>{
}
@end
           
@implementation KaroNSApplication


- (id) init{

  self = [super init];
  [self setDelegate: self];
  return self;
}

// This will be called when a karo document is dropped onto the app icon or
// opened by double-click AFTER the application is running.
// Beware: Only the most prominently stored application with the highest
// version number will be opened. The preference seems like:
// - Application folder.
// - Other user folders
// - XCode archive folders
// - Derived Data folders (XCode debug builds)
- (void)application:(NSApplication *)sender openURLs:(NSArray<NSURL *> *) urls{

  for(NSUInteger i = 0; i < [urls count]; ++i) {
    karoOpenWork([[(NSURL*)[urls objectAtIndex:i] path] UTF8String]);
  }
}

// This will be called when a karo document is dropped onto the app icon or
// opened by double-click BEFORE the application is running.
- (BOOL)application:(NSApplication *)sender openFile:(NSString *) filename{

  karoOpenWork([filename UTF8String]);
  return YES;
}



// This will be called BEFORE any document is opened.
// Up till now, the following base functionality must be ready to use:
// User Defaults
// Translations
// Image creation and color conversion
- (void)applicationWillFinishLaunching:(NSNotification*)notification{
  NA_UNUSED(notification);
  
  // Note that this function will be called after karoPreStartupApplication!
  // Use the option key at startup to change the behaviour.
  NSUInteger modifiers = ([NSEvent modifierFlags] & NADeviceIndependentModifierFlagsMask);
  if (modifiers == NAEventModifierFlagOption) {
    karoSetPrefsGraphicsEngine(KARO_GRAPHICS_ENGINE_OPENGL);
    NAString* appUrl = naNewApplicationResourceBaseUrl();
    naPresentAlertBox(
      NA_ALERT_BOX_INFO,
      "Developer Info",
      naAllocSprintf(NA_TRUE, "Resource path: %s\n", naGetStringUTF8Pointer(appUrl)));
    naDelete(appUrl);
  }

  if (karoGetPrefsGraphicsEngine() == KARO_GRAPHICS_ENGINE_METAL) {
    karoSetOffscreenRendererUsesMetal(NA_TRUE);
  }

  // Do whatever post-startup needs to be done on the Backend side.
  karoWillFinishLaunchingApplication();
}



// This may be called after some document has already been opened.
- (void)applicationDidFinishLaunching:(NSNotification*)notification{
  NA_UNUSED(notification);

  // We need to re-display the tools window because some jerk decided that
  // the new macOS system Ventura should change the behaviour.
  naShowWindow(karoGetToolsControllerWindow(karoGetUIManagerToolsController(karoGetApplicationUIManager())));

  [[NSNotificationCenter defaultCenter] 
    addObserver:self
    selector:@selector(handleLocaleDidChange:)
    name:NSCurrentLocaleDidChangeNotification
    object:nil];
}



// delegate function
- (void)applicationDidChangeScreenParameters:(NSNotification*)notification{
  NA_UNUSED(notification);

  naPublish(
    NA_NULL,
    karoGetUIManagerTopic(),
    screenResolutionChanged,
    NA_NULL);
}



// function called from the notification center
- (void)handleLocaleDidChange:(NSNotification *)notification {
  NA_UNUSED(notification);

  NALanguageCode3 languageCode = karoGetPrefsPreferredLanguage();
  if(languageCode == 0) {
    naResetApplicationPreferredTranslatorLanguages();
    naPublish(
      karoGetApplicationUIManager(),
      karoGetUIManagerTopic(),
      localizationChanged,
      NA_NULL);
  }
}



- (NSApplicationTerminateReply)applicationShouldTerminate:(NSNotification*)notification{
  NA_UNUSED(notification);
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationQuit(dummyReaction);
  // We intercept the quitting process and terminate the application manually.
  return NSTerminateCancel;
}

- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication*)nsApp{
  NA_UNUSED(nsApp);
  return NO;  // we do it manually.
}

- (BOOL)applicationShouldOpenUntitledFile:(NSApplication*)nsApp{
  NA_UNUSED(nsApp);
  return NO;  // we do it manually.
}

// This fucking thing gets called when macOS thinks it is more intelligent
// than a toaster.
- (BOOL) restoreWindowWithIdentifier:(NSUserInterfaceItemIdentifier) identifier 
                               state:(NSCoder *) state 
                   completionHandler:(void (^)(NSWindow *, NSError *)) completionHandler
{
  return NO;
}
                   

- (IBAction)newDocument:(id)sender{
  // The keyboard shortcut is automatically captured by naAddUIKeyboardShortcut
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationNew(dummyReaction);
}
- (IBAction)openDocument:(id)sender{
  // The keyboard shortcut is automatically captured by naAddUIKeyboardShortcut
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationOpen(dummyReaction);
}
- (IBAction)performClose:(id)sender {
  // The keyboard shortcut is automatically captured by naAddUIKeyboardShortcut
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationClose(dummyReaction);
}

- (IBAction)saveDocument:(id)sender {
  // The keyboard shortcut is automatically captured by naAddUIKeyboardShortcut
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationSave(dummyReaction);
}
- (IBAction)saveDocumentAs:(id)sender {
  // The keyboard shortcut is automatically captured by naAddUIKeyboardShortcut
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationSaveAs(dummyReaction);
}
- (IBAction)saveDocumentAll:(id)sender {
  // The keyboard shortcut is automatically captured by naAddUIKeyboardShortcut
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationSaveAll(dummyReaction);
}

- (IBAction)runPageLayout:(id)sender{
  // todo: the modal status of the work, application and window is not right.
  KaroZone* zone = karoGetActiveZoneMutable();
  KaroWork* work = karoGetZoneWorkMutable(zone);
  
  karoSetWorkInteractionStatus(work, KARO_INTERACTION_STATUS_PROGRESS);
  // The following function is not returning until the print dialog disappears.
  // Therefore, the notifier must run manually.
  naRunNotifier();

  NSPageLayout* layout = [NSPageLayout alloc];
  [layout runModal];
  NA_COCOA_RELEASE(layout);

  karoSetWorkInteractionStatus(work, KARO_INTERACTION_STATUS_WORK_READY);
}
- (IBAction)printDocument:(id)sender{
  // The keyboard shortcut is automatically captured by naAddUIKeyboardShortcut
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationPrint(dummyReaction);
}

- (IBAction)openPreferences:(id)sender{
  // The keyboard shortcut is automatically captured by naAddUIKeyboardShortcut
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationPreferences(dummyReaction);
}
- (IBAction)showAbout:(id)sender{
  // The keyboard shortcut is automatically captured by naAddUIKeyboardShortcut
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationAbout(dummyReaction);
}

- (IBAction)performUndo:(id)sender{
  // The keyboard shortcut is automatically captured by naAddUIKeyboardShortcut
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationUndo(dummyReaction);
}
- (IBAction)performRedo:(id)sender{
  // The keyboard shortcut is automatically captured by naAddUIKeyboardShortcut
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationRedo(dummyReaction);
}

- (IBAction)cut:(id)sender{
  // The keyboard shortcut is automatically captured by naAddUIKeyboardShortcut
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationCut(dummyReaction);
}
- (IBAction)copy:(id)sender{
  // The keyboard shortcut is automatically captured by naAddUIKeyboardShortcut
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationCopy(dummyReaction);
}
- (IBAction)paste:(id)sender{
  // The keyboard shortcut is automatically captured by naAddUIKeyboardShortcut
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationPaste(dummyReaction);
}



- (IBAction)openHelp:(id)sender{
  NA_UNUSED(sender);
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationOnlineHelp(dummyReaction);
}



- (IBAction)selectAll:(id)sender{
  NA_UNUSED(sender);
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationSelectAll(dummyReaction);
}
- (IBAction)deselectAll:(id)sender{
  NA_UNUSED(sender);
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationDeselectAll(dummyReaction);
}
- (IBAction)deleteSelectedContents:(id)sender{
  NA_UNUSED(sender);
  NAReaction dummyReaction = { 0 };
  karoPerformApplicationDeleteSelectedContents(dummyReaction);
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
