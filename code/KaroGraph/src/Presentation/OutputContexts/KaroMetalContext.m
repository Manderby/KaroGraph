
#include "NABase/NABase.h"

#include "NAMath/NACoord.h"
#include "NAApp/NAApp.h"
#include "NAStruct/NAStack.h"
#include "NAMath/NAVectorAlgebra.h"

#include "../../Application/KaroApplication.h"
#include "../../Application/KaroPreferences.h"
#include "../KaroColor.h"
#include "../KaroUIMetrics.h"
#include "KaroOutputContext.h"
#include "KaroMetalContext.h"


#if(NA_COMPILE_METAL == 1) && defined __MAC_10_12
// Metal is only available since macOS 10.11, Metal devices for rendering since 10.12

  #import <Cocoa/Cocoa.h>
  #import <Metal/Metal.h>
  #import <QuartzCore/CAMetalLayer.h>
  #include "../../Application/Cocoa/ShaderTypes.h"
  #include <simd/simd.h>



  // read about differences between metal and opengl matrix
  // https://metashapes.com/blog/opengl-metal-projection-matrix-problem/



  #include "Availability.h"

  void cubFillMatrixPerspective(NAMat44d matrix, double fovy, double aspect, double nearZ, double farZ) {
    double cotan = naInv(naTan(naDegToRad(fovy)  * .5));
    matrix[ 0] = cotan / aspect;
    matrix[ 1] = 0.;
    matrix[ 2] = 0.;
    matrix[ 3] = 0.;
    matrix[ 4] = 0.;
    matrix[ 5] = cotan;
    matrix[ 6] = 0.;
    matrix[ 7] = 0.;
    matrix[ 8] = 0.;
    matrix[ 9] = 0.;
    matrix[10] = (farZ + nearZ) / (nearZ - farZ);
    matrix[11] = -1.;
    matrix[12] = 0.;
    matrix[13] = 0.;
    matrix[14] = (2. * farZ * nearZ) / (nearZ - farZ);
    matrix[15] = 0.;
  }


  void cubFillMatrixOrtho(NAMat44f matrix, float left, float right, float bottom, float top, float nearZ, float farZ) {
    float ral = right + left;
    float rsl = right - left;
    float tab = top + bottom;
    float tsb = top - bottom;
    float fan = farZ + nearZ;
    float fsn = farZ - nearZ;
      
    matrix[ 0] = 2.f / rsl;
    matrix[ 1] = 0.f;
    matrix[ 2] = 0.f;
    matrix[ 3] = 0.f;
    matrix[ 4] = 0.f;
    matrix[ 5] = 2.f / tsb;
    matrix[ 6] = 0.f;
    matrix[ 7] = 0.f;
    matrix[ 8] = 0.f;
    matrix[ 9] = 0.f;
    matrix[10] = -2.f / fsn;
    matrix[11] = 0.f;
    matrix[12] = -ral / rsl;
    matrix[13] = -tab / tsb;
    matrix[14] = -fan / fsn;
    matrix[15] = 1.f;
  }



  void cubFillMatrixLookAt(NAMat44d matrix, double eyeX, double eyeY, double eyeZ, double centerX, double centerY, double centerZ, double upX, double upY, double upZ) {
    NAVec3d u;
    NAVec3d v;

    NAVec3d ev = { eyeX, eyeY, eyeZ };
    NAVec3d uv = { upX, upY, upZ };
    NAVec3d n = {eyeX - centerX, eyeY - centerY, eyeZ - centerZ};
    naNormalizeV3dS(n);
    naCrossV3d(u, uv, n);
    naNormalizeV3dS(u);
    naCrossV3d(v, n, u);
    
    matrix[ 0] = u[0];
    matrix[ 1] = v[0];
    matrix[ 2] = n[0];
    matrix[ 3] = 0.;
    matrix[ 4] = u[1];
    matrix[ 5] = v[1];
    matrix[ 6] = n[1];
    matrix[ 7] = 0.;
    matrix[ 8] = u[2];
    matrix[ 9] = v[2];
    matrix[10] = n[2];
    matrix[11] = 0.;
    naNegV3dS(u);
    naNegV3dS(v);
    naNegV3dS(n);
    matrix[12] = naDotV3d(u, ev);
    matrix[13] = naDotV3d(v, ev);
    matrix[14] = naDotV3d(n, ev);
    matrix[15] = 1.;
  }


  void cubFillMatrixLookAtCoordSys(NAMat44d matrix, NAMat44d coordsys) {
    cubFillMatrixLookAt(matrix,
      coordsys[12], coordsys[13], coordsys[14],
      coordsys[12] + coordsys[4], coordsys[13] + coordsys[5], coordsys[14] + coordsys[6],
      coordsys[8], coordsys[9], coordsys[10]);
  }



  struct KaroMetalContextData{
    void* systemContext;
    void* offscreenContext;
    NABool activated;

    NARect canvasRect;
    NASizes frame;

    CAMetalLayer* metalLayer;
    id<MTLDevice> device;
    id<MTLTexture> texture;
    id<MTLComputePipelineState> mtlGeometryPipelineState;
    id<MTLRenderPipelineState> mtlRenderPipelineState;
    id<MTLCommandQueue> mtlCommandQueue; // this should be long lived.
    id<MTLBuffer> colorBuffer;
    NARect projectionRect;
    NAMat44f projectionMatrix;
    NAStack modelViews;
    NAStack lines;
    float* backingColor;
  };



  void* karoAllocMetalContextData(void* systemContext) {
    KaroMetalContextData* metalContextData = naAlloc(KaroMetalContextData);
  
    #if NA_MACOS_USES_ARC
      naZeron(metalContextData, sizeof(KaroMetalContextData));
    #endif

    metalContextData->systemContext = systemContext;
    metalContextData->offscreenContext = NA_NULL;
    metalContextData->activated = NA_FALSE;
    metalContextData->metalLayer = NA_NULL;
    metalContextData->device = NA_NULL;

    // Offscreen contexts have no system context.
    if(metalContextData->systemContext) {
      // onscreen.
      // The systemContext given is of type CAMetalLayer* and corresponds to the
      // metalContextData layer of the NSView.
      metalContextData->metalLayer = (NA_COCOA_BRIDGE CAMetalLayer*)systemContext;
      metalContextData->device = [metalContextData->metalLayer device];
    }else{
      // offscreen.
      metalContextData->device = MTLCreateSystemDefaultDevice();
    }



    // Create the shader source code library. The default library gets compiled
    // out of all available .metalContextData resources. No need to copy to bundle.
    id<MTLLibrary> mtlLibrary = [metalContextData->device newDefaultLibrary];

    // We get the main shader functions
    id<MTLFunction> mtlGeometryFunc = [mtlLibrary newFunctionWithName:@"karoGeometryFunc"];
    id<MTLFunction> mtlVertexFunc   = [mtlLibrary newFunctionWithName:@"karoVertexFunc"];
    id<MTLFunction> mtlFragmentFunc = [mtlLibrary newFunctionWithName:@"karoFragmentFunc"];

    NA_COCOA_RELEASE(mtlLibrary);



    // Defining the geometry pipeline:
    metalContextData->mtlGeometryPipelineState = [metalContextData->device newComputePipelineStateWithFunction:mtlGeometryFunc error:nil];
    NA_COCOA_RELEASE(mtlGeometryFunc);



    // Define the render pipeline:
    MTLRenderPipelineDescriptor* desc = [[MTLRenderPipelineDescriptor alloc] init];
    desc.label = @"Karo Render Pipeline";
    desc.vertexFunction = mtlVertexFunc;
    desc.fragmentFunction = mtlFragmentFunc;

    desc.rasterSampleCount = 1; // Just one sample per Pixel.
    desc.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
    desc.colorAttachments[0].blendingEnabled = true;
    desc.colorAttachments[0].alphaBlendOperation = MTLBlendOperationAdd;
    desc.colorAttachments[0].rgbBlendOperation = MTLBlendOperationAdd;
    
    // non-premultiplied
    desc.colorAttachments[0].sourceAlphaBlendFactor = MTLBlendFactorOneMinusDestinationAlpha;
    desc.colorAttachments[0].destinationAlphaBlendFactor = MTLBlendFactorOne;
    desc.colorAttachments[0].sourceRGBBlendFactor = MTLBlendFactorSourceAlpha;
    desc.colorAttachments[0].destinationRGBBlendFactor = MTLBlendFactorOneMinusSourceAlpha;

    // premultiplied. Looks like this is not needed anymore
  //  desc.colorAttachments[0].sourceAlphaBlendFactor = MTLBlendFactorSourceAlpha;
  //  desc.colorAttachments[0].destinationAlphaBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
  //  desc.colorAttachments[0].sourceRGBBlendFactor = MTLBlendFactorOne;
  //  desc.colorAttachments[0].destinationRGBBlendFactor = MTLBlendFactorOneMinusSourceAlpha;

    metalContextData->mtlRenderPipelineState = [metalContextData->device newRenderPipelineStateWithDescriptor:desc error:nil];
    NA_COCOA_RELEASE(desc);
    NA_COCOA_RELEASE(mtlFragmentFunc);
    NA_COCOA_RELEASE(mtlVertexFunc);

    
    
    // Define the command queue: todo: This should be long lived. Otherwise
    // error "Context leak detected, CoreAnalytics returned false" can occur.
    metalContextData->mtlCommandQueue = [metalContextData->device newCommandQueue];



    // Prepare the color buffer.
    size_t colorBufferSize = sizeof(float) * 4 * KARO_COLOR_COUNT;
    metalContextData->colorBuffer = [metalContextData->device
      newBufferWithLength:colorBufferSize options:(MTLResourceOptions)(
        MTLCPUCacheModeWriteCombined |
        MTLResourceStorageModeShared |
        MTLResourceHazardTrackingModeDefault)];
    // Copy the color data
    naCopyn([metalContextData->colorBuffer contents], karoGetColorRGBA(0), colorBufferSize);



    // Initialize the model view matrices.
    naInitStack(&metalContextData->modelViews, sizeof(NAMat44f), 0, 0);
    NAMat44f* curModelView = naPushStack(&metalContextData->modelViews);
    naFillM44fWithDiag(*curModelView, 1.);

    return metalContextData;
  }



  void karoDeallocMetalContextData(void* contextData) {
    KaroMetalContextData* metalContextData = (KaroMetalContextData*)contextData;
    naClearStack(&metalContextData->modelViews);
    
    NA_COCOA_RELEASE(metalContextData->colorBuffer);
    NA_COCOA_RELEASE(metalContextData->mtlCommandQueue);
    NA_COCOA_RELEASE(metalContextData->mtlRenderPipelineState);
    NA_COCOA_RELEASE(metalContextData->mtlGeometryPipelineState);

    // Offscreen contexts have no system context.
    if(metalContextData->systemContext) {
      // onscreen. Nothing to do
    }else{
      // An offscreen renderer has its own texture and device created. We need
      // to erase it from existence again.
      NA_COCOA_RELEASE(metalContextData->device);
    }

    naFree(metalContextData);
  }



  void karoActivateMetal(KaroOutputContext* context, NARect canvasRect) {
    KaroMetalContextData* metalContextData = karoGetMetalContextData(context);

    metalContextData->canvasRect = canvasRect;
    metalContextData->canvasRect.size.width *= karoGetOutputContextScaleFactor(context);
    metalContextData->canvasRect.size.height *= karoGetOutputContextScaleFactor(context);

    metalContextData->frame = naMakeSizes(
      (size_t)metalContextData->canvasRect.size.width,
      (size_t)metalContextData->canvasRect.size.height);

    // Offscreen contexts have no system context.
    if(metalContextData->systemContext) {
      // onscreen. Nothing to do
    }else{
      // offscreen.
      #if NA_DEBUG
        if(metalContextData->offscreenContext)
          karoError("Offscreen context still existing");
      #endif

      metalContextData->offscreenContext = naAllocateMetalOffscreenContext();
      naActivateMetalOffscreenContext(metalContextData->offscreenContext, metalContextData->frame);

      MTLTextureDescriptor* textureDesc = [MTLTextureDescriptor
        texture2DDescriptorWithPixelFormat: MTLPixelFormatBGRA8Unorm
        width:  metalContextData->frame.width
        height: metalContextData->frame.height
        mipmapped: false];
      textureDesc.usage = MTLTextureUsageRenderTarget;

      metalContextData->texture = [metalContextData->device newTextureWithDescriptor: textureDesc];
    }
    
    metalContextData->activated = NA_TRUE;
  }
  
  
  
  void karoDeactivateMetal(KaroOutputContext* context) {
    KaroMetalContextData* metalContextData = karoGetMetalContextData(context);

    metalContextData->activated = NA_FALSE;

    // Offscreen contexts have no system context.
    if(metalContextData->systemContext) {
      // onscreen. Nothing to do
    }else{
      // offscreen.
      naDeactivateMetalOffscreenContext(metalContextData->offscreenContext);  
      naDeallocateMetalOffscreenContext(metalContextData->offscreenContext);
      metalContextData->offscreenContext = NA_NULL;

      // An offscreen renderer has its own texture and device created. We need
      // to erase it from existence again.
      NA_COCOA_RELEASE(metalContextData->texture);
    }
  }



  void karoStartMetalPage(const KaroOutputContext* context, NARect projectionRect, float* backingColor) {
    KaroMetalContextData* metalContextData = karoGetMetalContextData(context);
    
    metalContextData->projectionRect = projectionRect;
    metalContextData->backingColor = backingColor;

    // Start with a group to correct for odd sizes.
    double transx = 0.f;
    double transy = 0.f;
    if((int)(metalContextData->canvasRect.size.width) % 2 == 1) {
      transx = 1.f / metalContextData->canvasRect.size.width;
    }
    if((int)(metalContextData->canvasRect.size.height) % 2 == 1) {
      transy = 1.f / metalContextData->canvasRect.size.height;
    }

    karoStartMetalGroup(context, naMakePos(transx, transy), 0., naMakeSize(1.f, 1.f));

    naInitStack(&metalContextData->lines, sizeof(KaroMetalLineData), 0, 0);
  }



  void karoEndMetalPage(const KaroOutputContext* context) {
    KaroMetalContextData* metalContextData = karoGetMetalContextData(context);

    id<CAMetalDrawable> drawable = NA_NULL;

    // Offscreen contexts have no system context.
    if(metalContextData->systemContext) {
      // onscreen.
      // If we have an onscreen renderer, we get the next drawable and retrieve
      // the appropriate texture.
      drawable = [metalContextData->metalLayer nextDrawable];
      #ifndef NDEBUG
        if(!drawable)
          karoError("No current drawable available.");
      #endif
      metalContextData->texture = [drawable texture];
    }else{
      // offscreen. Nothing to do
    }



    size_t lineCount = naGetStackCount(&metalContextData->lines);
    if(lineCount) {

      // Create a new commandBuffer
      id<MTLCommandBuffer> mtlCommandBuffer = [metalContextData->mtlCommandQueue commandBuffer];
      mtlCommandBuffer.label = @"KaroCommandBuffer";
      // Note: Although documentation suggests to have one single command queue
      // created at the start of the application, it just does not seem to work
      // and so we create a new command buffer each time we get here. See the
      // documentation of the commit method which actually tells us that a
      // command buffer can indeed only be used once. Fancy that!



      // Prepare the projectionMatrix
      if(metalContextData->offscreenContext) {
        cubFillMatrixOrtho(
          metalContextData->projectionMatrix,
          (float)metalContextData->projectionRect.pos.x,
          (float)naGetRectEndX(metalContextData->projectionRect),
          (float)naGetRectEndY(metalContextData->projectionRect),
          (float)metalContextData->projectionRect.pos.y,
          -1,
          1);
      }else{
        // Metal on macOS GUI layers always works top to bottom.
        cubFillMatrixOrtho(
          metalContextData->projectionMatrix,
          (float)metalContextData->projectionRect.pos.x,
          (float)naGetRectEndX(metalContextData->projectionRect),
          (float)metalContextData->projectionRect.pos.y,
          (float)naGetRectEndY(metalContextData->projectionRect),
          -1,
          1);
      }
      
      
      
      // Prepare the current draw environment data (ded).
      KaroDrawEnvironmentData ded;
      naFillM44fWithCopy((float*)&ded.projectionMatrix, metalContextData->projectionMatrix);
      ded.zoom = (float)karoGetOutputContextZoom(context);
      
      
      
      // ////////////////
      // Line compute kernel
      // ////////////////
      
      // Create a computeEncoder
      id<MTLComputeCommandEncoder> computeEncoder = [mtlCommandBuffer computeCommandEncoder];
      [computeEncoder setComputePipelineState:metalContextData->mtlGeometryPipelineState];



      // //////////////////
      // Allocate the buffers
      // //////////////////

      size_t inputBufferSize = sizeof(KaroMetalLineData) * lineCount;
      id<MTLBuffer> lineInputBuffer = [metalContextData->device
        newBufferWithLength:inputBufferSize
        options:(MTLResourceOptions)(
          MTLCPUCacheModeWriteCombined |
          MTLResourceStorageModeShared |
          MTLResourceHazardTrackingModeDefault)];
      // Copy the line data
      KaroMetalLineData* localInput = [lineInputBuffer contents];
      naDumpStack(&metalContextData->lines, localInput);
      naClearStack(&metalContextData->lines);

      size_t outputBufferSize = sizeof(KaroVertexData) * (lineCount * 6);
      id<MTLBuffer> vertexBuffer = [metalContextData->device
        newBufferWithLength:outputBufferSize options:(MTLResourceOptions)(
          MTLResourceCPUCacheModeDefaultCache |
          MTLResourceStorageModePrivate |
          MTLResourceHazardTrackingModeDefault)];

      size_t dedBufferSize = sizeof(KaroDrawEnvironmentData);
      id<MTLBuffer> dedBuffer = [metalContextData->device
        newBufferWithLength:dedBufferSize options:(MTLResourceOptions)(
          MTLCPUCacheModeWriteCombined |
          MTLResourceStorageModeShared |
          MTLResourceHazardTrackingModeDefault)];
      // Copy the ded data
      naCopyn([dedBuffer contents], &ded, dedBufferSize);



      // Attach the buffers to the kernel
      [computeEncoder setBuffer:lineInputBuffer offset:0 atIndex:0];
      [computeEncoder setBuffer:vertexBuffer offset:0 atIndex:1];
      [computeEncoder setBuffer:dedBuffer offset:0 atIndex:2];
      [computeEncoder setBuffer:metalContextData->colorBuffer offset:0 atIndex:3];



      // Configure and run the encoder.
      [computeEncoder dispatchThreadgroups:MTLSizeMake(lineCount, 1, 1) threadsPerThreadgroup:MTLSizeMake(1, 1, 1)];
      [computeEncoder endEncoding];



      // ////////////////
      // Render pipeline
      // ////////////////

      MTLRenderPassDescriptor* renderPassDescriptor = [MTLRenderPassDescriptor renderPassDescriptor];
      MTLClearColor clearColor = {
        metalContextData->backingColor[0],
        metalContextData->backingColor[1],
        metalContextData->backingColor[2],
        metalContextData->backingColor[3]
      };
          
      renderPassDescriptor.colorAttachments[0].texture = metalContextData->texture;
      renderPassDescriptor.colorAttachments[0].loadAction = MTLLoadActionClear;
      renderPassDescriptor.colorAttachments[0].clearColor = clearColor;



      id<MTLRenderCommandEncoder> renderEncoder = [mtlCommandBuffer renderCommandEncoderWithDescriptor:renderPassDescriptor];
      renderEncoder.label = @"KaroGraphRenderEncoder";
      [renderEncoder setRenderPipelineState:metalContextData->mtlRenderPipelineState];

      // Set the region of the texture to which we'll draw.
      [renderEncoder setViewport:(MTLViewport) {metalContextData->canvasRect.pos.x, metalContextData->canvasRect.pos.y, metalContextData->canvasRect.size.width, metalContextData->canvasRect.size.height, -1.0, 1.0 }];

      // Set the vertex buffers
      [renderEncoder setVertexBuffer:vertexBuffer offset:0 atIndex:0];
      [renderEncoder setVertexBuffer:dedBuffer offset:0 atIndex:1];
      
      // Set the fragemt buffers
      [renderEncoder setFragmentBuffer:dedBuffer offset:0 atIndex:0];

      // Start drawing
      [renderEncoder drawPrimitives:MTLPrimitiveTypeTriangle
        vertexStart:0
        vertexCount:lineCount * 6];
                        
      // finish encoding this render pipeline
      [renderEncoder endEncoding];



      if(drawable) {
        // Needs to be called before commit. Will add an internal finish handler
        // which puts the drawable onscreen.
        [mtlCommandBuffer presentDrawable:drawable];
      }
      
      // Start doing stuff.
      [mtlCommandBuffer commit];
      
      if(metalContextData->offscreenContext) {
        // Offscreen renderer needs to wait, because otherwise it is too fast and
        // we read out the last or potentially a corrupted texture when using
        // karoEmitMetalToPixelBuffer
        [mtlCommandBuffer waitUntilCompleted];
      }else{
        // Set the pointers to null, to potentially trigger a release when using
        // ARC (automatic reference counting)
        metalContextData->texture = NA_NULL;
      }
      
      NA_COCOA_RELEASE(lineInputBuffer);
      NA_COCOA_RELEASE(dedBuffer);
      NA_COCOA_RELEASE(vertexBuffer);
    }

    // End the group which corrects for odd sizes.
    karoEndMetalGroup(context);
  }



  void karoEmitMetalToFile(const KaroOutputContext* context, NAFile* file) {
    NA_UNUSED(context);
    NA_UNUSED(file);
    #ifndef NDEBUG
      karoError("This function is not possible with Metal");
    #endif
  }



  void karoEmitMetalToBuffer(const KaroOutputContext* context, NABuffer* buffer) {
    NA_UNUSED(context);
    NA_UNUSED(buffer);
    #ifndef NDEBUG
      karoError("This function is not possible with Metal");
    #endif
  }



  void karoEmitMetalToPixelBuffer(const KaroOutputContext* context, KaroPixelBuffer* buffer) {
    KaroMetalContextData* metalContextData = karoGetMetalContextData(context);

    buffer->frame = metalContextData->frame;
    buffer->bytesPerPixel = 4 * sizeof(uint8);
    buffer->buf = naMalloc(naGetSizesIndexCount(buffer->frame) * buffer->bytesPerPixel);

    NSUInteger bytesPerRow = buffer->bytesPerPixel * (NSUInteger)metalContextData->canvasRect.size.width;
    NSUInteger imageByteCount = bytesPerRow * (NSUInteger)metalContextData->canvasRect.size.height;

    MTLRegion region = MTLRegionMake2D(
      (NSUInteger)metalContextData->canvasRect.pos.x,
      (NSUInteger)metalContextData->canvasRect.pos.y,
      (NSUInteger)metalContextData->frame.width,
      (NSUInteger)metalContextData->frame.height);
    [metalContextData->texture getBytes:buffer->buf bytesPerRow:bytesPerRow bytesPerImage:imageByteCount fromRegion:region mipmapLevel:(NSUInteger)0 slice:(NSUInteger)0];

    // Metal draws BGRA instead of RBGA, so we need to swap manually.
    for(size_t i = 0; i < imageByteCount; i += buffer->bytesPerPixel) {
      uint8 tmp = buffer->buf[i + 0];
      buffer->buf[i + 0] = buffer->buf[i + 2];
      buffer->buf[i + 2] = tmp;
    }

    // https://stackoverflow.com/questions/38224249/example-of-offscreen-drawing-using-textures-in-metalkit

  }



  void karoStartMetalGroup(const KaroOutputContext* context, NAPos shift, double rotate, NASize scale) {
    KaroMetalContextData* metalContextData = karoGetMetalContextData(context);
    NAMat44f* curModelView = naTopStack(&metalContextData->modelViews);
    NAMat44f* newModelView = naPushStack(&metalContextData->modelViews);
    naFillM44fWithCopy(*newModelView, *curModelView);

    naTranslateM44fS(*newModelView, (float)shift.x, (float)shift.y, 0.f);
    naRotateM44ZfS(*newModelView, (float)rotate);
    naScaleM44fS(*newModelView, (float)scale.width, (float)scale.height, 1.f);
  }



  void karoEndMetalGroup(const KaroOutputContext* context) {
    KaroMetalContextData* metalContextData = karoGetMetalContextData(context);
    naPopStack(&metalContextData->modelViews);
  }



  void karoActivateMetalStrokeColor(const KaroOutputContext* context) {
    NA_UNUSED(context);
    // Metal has no need to activate
  }



  void karoActivateMetalFillColor(const KaroOutputContext* context) {
    NA_UNUSED(context);
    // Metal has no need to activate
  }



  void karoActivateMetalLineWidth(const KaroOutputContext* context) {
    NA_UNUSED(context);
    // Metal has no need to activate
  }


  void karoDrawMetalDisc(const KaroOutputContext* context, NAPos pos, double radius, double startAng, double endAng) {
    KaroMetalContextData* metalContextData = karoGetMetalContextData(context);
    NAMat44f* curModelView = naTopStack(&metalContextData->modelViews);

    if((startAng > endAng) || ((endAng - startAng) >= NA_PI2) || (startAng == endAng)) {startAng = 0; endAng = NA_PI2;}
    while(startAng > NA_PI) {startAng -= NA_PI2; endAng -= NA_PI2;}
    while(startAng < -NA_PI) {startAng += NA_PI2; endAng += NA_PI2;}
    while(endAng > NA_PI) {startAng -= NA_PI2; endAng -= NA_PI2;}
    while(endAng < -NA_PI) {startAng += NA_PI2; endAng += NA_PI2;}

    NAVec4f floatPos = {(float)pos.x, (float)pos.y, 0.f, 1.f};
    NAVec4f projPos;
    naMulM44fV4f(projPos, *curModelView, floatPos);

    const float* fillColor = karoGetOutputContextFillColor(context);

    NAVec4f originalRadius = {(float)radius, 0.f, 0.f, 0.f};
    NAVec4f transformedRadius;
    naMulM44fV4f(transformedRadius, *curModelView, originalRadius);

    KaroMetalLineData* lineData = naPushStack(&metalContextData->lines);
    lineData->p1[0] = projPos[0];
    lineData->p1[1] = projPos[1];
    lineData->p2[0] = (float)startAng;
    lineData->p2[1] = (float)endAng;
    lineData->arg1 = naLengthV2f(transformedRadius);
    lineData->color[0] = fillColor[0];
    lineData->color[1] = fillColor[1];
    lineData->color[2] = fillColor[2];
    lineData->color[3] = fillColor[3];
    lineData->type = KARO_METAL_TYPE_DISC;
  }



  void karoDrawMetalArc(const KaroOutputContext* context, NAPos pos, double radius, double startAng, double endAng) {
    KaroMetalContextData* metalContextData = karoGetMetalContextData(context);
    NAMat44f* curModelView = naTopStack(&metalContextData->modelViews);

    NAVec4f originalStartAng = {naCosf((float)startAng), naSinf((float)startAng), 0.f, 0.f};
    NAVec4f transformedStartAng;
    naMulM44fV4f(transformedStartAng, *curModelView, originalStartAng);
    float finalStartAng = naAtan2f(transformedStartAng[1], transformedStartAng[0]);

    NAVec4f originalEndAng = {naCosf((float)endAng), naSinf((float)endAng), 0.f, 0.f};
    NAVec4f transformedEndAng;
    naMulM44fV4f(transformedEndAng, *curModelView, originalEndAng);
    float finalEndAng = naAtan2f(transformedEndAng[1], transformedEndAng[0]);

    while(finalStartAng > NA_PI2f) {finalStartAng -= NA_PI2f;}
    while(finalEndAng > NA_PI2f) {finalEndAng -= NA_PI2f;}
    while(finalStartAng < 0.f) {finalStartAng += NA_PI2f;}
    while(finalEndAng < 0.f) {finalEndAng += NA_PI2f;}
    if(finalStartAng > finalEndAng) {finalStartAng -= NA_PI2f;}
    if(naAlmostf(finalStartAng, finalEndAng)) {finalStartAng = 0.f; finalEndAng = NA_PI2f;}
    
    double lineWidth = karoGetOutputContextLineWidth(context);
    NAVec4f originalLineWidth = {(float)lineWidth, 0.f, 0.f, 0.f};
    NAVec4f transformedLineWidth;
    naMulM44fV4f(transformedLineWidth, *curModelView, originalLineWidth);
    
    NAVec4f originalRadius = {(float)radius, 0.f, 0.f, 0.f};
    NAVec4f transformedRadius;
    naMulM44fV4f(transformedRadius, *curModelView, originalRadius);

    NAVec4f floatPos = {(float)pos.x, (float)pos.y, 0.f, 1.f};
    NAVec4f projPos;
    naMulM44fV4f(projPos, *curModelView, floatPos);

    const float* strokeColor = karoGetOutputContextStrokeColor(context);

    KaroMetalLineData* lineData = naPushStack(&metalContextData->lines);
    lineData->p1[0] = projPos[0];
    lineData->p1[1] = projPos[1];
    lineData->p2[0] = (float)startAng;
    lineData->p2[1] = (float)endAng;
    lineData->p2[0] = finalStartAng;
    lineData->p2[1] = finalEndAng;
    lineData->arg1 = naLengthV2f(transformedRadius);
    lineData->arg2 = naLengthV2f(transformedLineWidth);
    lineData->color[0] = strokeColor[0];
    lineData->color[1] = strokeColor[1];
    lineData->color[2] = strokeColor[2];
    lineData->color[3] = strokeColor[3];
    lineData->type = KARO_METAL_TYPE_ARC;
  }



  void karoDrawMetalCircle(const KaroOutputContext* context, NAPos center, double radius, double startAng, double endAng) {
    if(karoGetOutputContextFill(context)) {
      karoDrawMetalDisc(context, center, radius, startAng, endAng);
    }
    
    if(karoGetOutputContextStroke(context)) {
      karoDrawMetalArc(context, center, radius, startAng, endAng);
    }
  }



  void karoDrawMetalTriangle(const KaroOutputContext* context, NAPos pos1, NAPos pos2, NAPos pos3) {
    KaroMetalContextData* metalContextData = karoGetMetalContextData(context);
    NAMat44f* curModelView = naTopStack(&metalContextData->modelViews);

    if(karoGetOutputContextFill(context)) {
      NAVec4f floatPos1 = {(float)pos1.x, (float)pos1.y, 0.f, 1.f};
      NAVec4f floatPos2 = {(float)pos2.x, (float)pos2.y, 0.f, 1.f};
      NAVec4f floatPos3 = {(float)pos3.x, (float)pos3.y, 0.f, 1.f};
      NAVec4f projPos1;
      NAVec4f projPos2;
      NAVec4f projPos3;
      naMulM44fV4f(projPos1, *curModelView, floatPos1);
      naMulM44fV4f(projPos2, *curModelView, floatPos2);
      naMulM44fV4f(projPos3, *curModelView, floatPos3);

      const float* fillColor = karoGetOutputContextFillColor(context);

      KaroMetalLineData* lineData = naPushStack(&metalContextData->lines);
      lineData->p1[0] = projPos1[0];
      lineData->p1[1] = projPos1[1];
      lineData->p2[0] = projPos2[0];
      lineData->p2[1] = projPos2[1];
      lineData->arg1 = projPos3[0];
      lineData->arg2 = projPos3[1];
      lineData->flag1 = karoGetOutputContextAA1(context);
      lineData->flag2 = karoHasOutputContextAA2(context);
      lineData->flag3 = karoHasOutputContextAA3(context);
      lineData->color[0]= fillColor[0];
      lineData->color[1]= fillColor[1];
      lineData->color[2]= fillColor[2];
      lineData->color[3]= fillColor[3];
      lineData->type = KARO_METAL_TYPE_TRIANGLE;
    }
    
    if(karoGetOutputContextStroke(context)) {
      karoActivateMetalStrokeColor(context);
      karoDrawMetalLine(context, pos1, pos2);
      karoDrawMetalLine(context, pos2, pos3);
      karoDrawMetalLine(context, pos3, pos1);
    }
  }



  void karoDrawMetalRect(const KaroOutputContext* context, NABorder2D border) {
    KaroMetalContextData* metalContextData = karoGetMetalContextData(context);
    NAMat44f* curModelView = naTopStack(&metalContextData->modelViews);

    NARect rect = naMakeRectSE(border.begin1, border.begin2, (border.end1 - border.begin1), (border.end2 - border.begin2));
    NARect positiveRect = naMakeRectPositive(rect);

    if(karoGetOutputContextFill(context)) {
      NAVec4f floatPos = {(float)positiveRect.pos.x, (float)positiveRect.pos.y, 0.f, 1.f};
      NAVec4f floatSize = {(float)positiveRect.size.width, (float)positiveRect.size.height, 0.f, 0.f};
      NAVec4f projPos;
      NAVec4f projSize;
      naMulM44fV4f(projPos, *curModelView, floatPos);
      naMulM44fV4f(projSize, *curModelView, floatSize);

      const float* fillColor = karoGetOutputContextFillColor(context);

      KaroMetalLineData* lineData = naPushStack(&metalContextData->lines);
      lineData->p1[0] = projPos[0];
      lineData->p1[1] = projPos[1];
      lineData->p2[0] = projSize[0];
      lineData->p2[1] = projSize[1];
      lineData->color[0] = fillColor[0];
      lineData->color[1] = fillColor[1];
      lineData->color[2] = fillColor[2];
      lineData->color[3] = fillColor[3];
      lineData->type = KARO_METAL_TYPE_RECT;
    }

    if(karoGetOutputContextStroke(context)) {
      karoDrawMetalLine(context, naMakePos(border.begin1,  border.begin2), naMakePos(border.end1, border.begin2));
      karoDrawMetalLine(context, naMakePos(border.end1, border.begin2), naMakePos(border.end1, border.end2));
      karoDrawMetalLine(context, naMakePos(border.end1, border.end2),    naMakePos(border.begin1,  border.end2));
      karoDrawMetalLine(context, naMakePos(border.begin1,  border.end2),    naMakePos(border.begin1,  border.begin2));
    }
  }



  void karoDrawMetalLine(const KaroOutputContext* context, NAPos pos1, NAPos pos2) {
    KaroMetalContextData* metalContextData = karoGetMetalContextData(context);
    double lineWidth = karoGetOutputContextLineWidth(context);
    NAMat44f* curModelView = naTopStack(&metalContextData->modelViews);

    NAVec4f floatPos1 = {(float)pos1.x, (float)pos1.y, 0.f, 1.f};
    NAVec4f floatPos2 = {(float)pos2.x, (float)pos2.y, 0.f, 1.f};
    NAVec4f projPos1;
    NAVec4f projPos2;
    naMulM44fV4f(projPos1, *curModelView, floatPos1);
    naMulM44fV4f(projPos2, *curModelView, floatPos2);

    NAVec4f originalLineWidth = {(float)lineWidth, 0.f, 0.f, 0.f};
    NAVec4f transformedLineWidth;
    naMulM44fV4f(transformedLineWidth, *curModelView, originalLineWidth);

    const float* strokeColor = karoGetOutputContextStrokeColor(context);

    KaroMetalLineData* lineData = naPushStack(&metalContextData->lines);
    lineData->p1[0] = projPos1[0];
    lineData->p1[1] = projPos1[1];
    lineData->p2[0] = projPos2[0];
    lineData->p2[1] = projPos2[1];
    lineData->arg1 = naLengthV2f(transformedLineWidth);
    lineData->color[0] = strokeColor[0];
    lineData->color[1] = strokeColor[1];
    lineData->color[2] = strokeColor[2];
    lineData->color[3] = strokeColor[3];
    lineData->type = KARO_METAL_TYPE_LINE;

    return;
  }


  #define KARO_METAL_SEGMENTS_PER_LINE 100

  void karoDrawMetalHakaCubicBezier(const KaroOutputContext* context, const NAPos parameters[4]) {
    NA_UNUSED(context);
    NA_UNUSED(parameters);
  //  if(karoGetOutputContextStroke(context)) {
  //    double zoom = karoGetOutputContextZoom(context);
  //    double lineWidth = karoGetOutputContextLineWidth(context);
  //    NASize hakaSize = karoGetOutputContextHakaSize(context);
  //
  ////     ( 1 1 1 1 )     ( p2 )           ( -2  2  1  1 )
  //// A = ( 0 0 0 1 ) b = ( p1 )    A^-1 = (  3 -3 -1 -2 )
  ////     ( 3 2 1 0 )     ( q2-p2 )        (  0  0  0  1 )
  ////     ( 0 0 1 0 )     ( q1-p1 )        (  0  1  0  0 )
  //
  ////    NAPos p[4];
  ////    double xa = -3 * p2.x + p1.x + q2.x + q1.x;
  ////    double xb = 4 * p2.x - p1.x - q2.x -2 * q1.x;
  ////    double xc = q1.x - p1.x;
  ////    double xd = p1.x;
  ////    double ya = -3 * p2.y + p1.y + q2.y + q1.y;
  ////    double yb = 4 * p2.y - p1.y - q2.y -2 * q1.y;
  ////    double yc = q1.y - p1.y;
  ////    double yd = p1.y;
  //
  //    glLineWidth((GLfloat)(lineWidth * zoom));
  //    glPointSize((GLfloat)(lineWidth * zoom));
  //    glBegin(GL_LINES);
  //      for(size_t i = 0; i < KARO_METAL_SEGMENTS_PER_LINE; ++i) {
  //        double t = (i / (double)KARO_METAL_SEGMENTS_PER_LINE);
  //        glVertex2d(
  //        hakaSize.width * (((parameters[0].x * t + parameters[1].x) * t + parameters[2].x) * t + parameters[3].x),
  //        hakaSize.height * (((parameters[0].y * t + parameters[1].y) * t + parameters[2].y) * t + parameters[3].y));
  //      }
  //    glEnd();
  //  }
  }



  void karoDrawMetalString(const KaroOutputContext* context, NAString* string) {
    NA_UNUSED(context);
    NA_UNUSED(string);
    // Metal can not draw text currently.
  }



#else

  void* karoAllocMetalContextData(void* systemContext) { NA_UNUSED(systemContext); return NA_NULL; }
  void karoDeallocMetalContextData(void* context) { NA_UNUSED(context); }
  void karoEmitMetalToFile(const KaroOutputContext* context, NAFile* file) { NA_UNUSED(context); NA_UNUSED(file); }
  void karoEmitMetalToBuffer(const KaroOutputContext* context, NABuffer* buffer) { NA_UNUSED(context); NA_UNUSED(buffer); }
  void karoEmitMetalToPixelBuffer(const KaroOutputContext* context, uint8* buffer, NASizes size) { NA_UNUSED(context); NA_UNUSED(buffer); NA_UNUSED(size);}
  void karoStartMetalPage(const KaroOutputContext* context, NARect canvasRect, NARect projectionRect, float* backingColor) { NA_UNUSED(context); NA_UNUSED(canvasRect); NA_UNUSED(projectionRect); NA_UNUSED(backingColor); }
  void karoEndMetalPage(const KaroOutputContext* context) { NA_UNUSED(context); }
  void karoStartMetalGroup(const KaroOutputContext* context, NAPos shift, double rotate, NASize scale) { NA_UNUSED(context); NA_UNUSED(shift); NA_UNUSED(rotate); NA_UNUSED(scale); }
  void karoEndMetalGroup(const KaroOutputContext* context) { NA_UNUSED(context); }
  void karoActivateMetalStrokeColor(const KaroOutputContext* context) { NA_UNUSED(context); }
  void karoActivateMetalFillColor(const KaroOutputContext* context) { NA_UNUSED(context); }
  void karoActivateMetalLineWidth(const KaroOutputContext* context) { NA_UNUSED(context); }
  void karoDrawMetalDisc(const KaroOutputContext* context, NAPos pos, double radius, double startAng, double endAng) { NA_UNUSED(context); NA_UNUSED(pos); NA_UNUSED(radius); NA_UNUSED(startAng); NA_UNUSED(endAng); }
  void karoDrawMetalArc(const KaroOutputContext* context, NAPos pos, double radius, double startAng, double endAng) { NA_UNUSED(context); NA_UNUSED(pos); NA_UNUSED(radius); NA_UNUSED(startAng); NA_UNUSED(endAng); }
  void karoDrawMetalCircle(const KaroOutputContext* context, NAPos center, double radius, double startAng, double endAng) { NA_UNUSED(context); NA_UNUSED(center); NA_UNUSED(radius); NA_UNUSED(startAng); NA_UNUSED(endAng); }
  void karoDrawMetalTriangle(const KaroOutputContext* context, NAPos pos1, NAPos pos2, NAPos pos3) { NA_UNUSED(context); NA_UNUSED(pos1); NA_UNUSED(pos2); NA_UNUSED(pos3); }
  void karoDrawMetalRect(const KaroOutputContext* context, NABorder2D border) { NA_UNUSED(context); NA_UNUSED(border); }
  void karoDrawMetalLine(const KaroOutputContext* context, NAPos pos1, NAPos pos2) { NA_UNUSED(context); NA_UNUSED(pos1); NA_UNUSED(pos2); }
  void karoDrawMetalHakaCubicBezier(const KaroOutputContext* context, const NAPos parameters[4]) { NA_UNUSED(context); NA_UNUSED(parameters); }
  void karoDrawMetalString(const KaroOutputContext* context, NAString* string) { NA_UNUSED(context); NA_UNUSED(string); }

#endif // (NA_COMPILE_METAL == 1) && defined __MAC_10_12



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
