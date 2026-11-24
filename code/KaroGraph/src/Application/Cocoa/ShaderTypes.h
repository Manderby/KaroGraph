
#ifndef KARO_SHADER_TYPES_INCLUDED
#define KARO_SHADER_TYPES_INCLUDED

#include "Availability.h"
#ifdef __MAC_10_11  // Metal is only available since macOS 10.11

// On older compilers, we have to make sure the types are compileable even if
// there is no notion of metal.
#if defined __METAL_VERSION__
  typedef metal::packed_float2 KaroPackedFloat2;
  typedef metal::packed_float4 KaroPackedFloat4;
  typedef metal::int32_t KaroMetalInt32;
#else
  typedef float KaroPackedFloat2[2];
  typedef float KaroPackedFloat4[4];
  typedef int32_t KaroMetalInt32;
#endif

#include <simd/simd.h>

#define KARO_METAL_TYPE_LINE 0
#define KARO_METAL_TYPE_DISC 1
#define KARO_METAL_TYPE_ARC 2
#define KARO_METAL_TYPE_RECT 3
#define KARO_METAL_TYPE_RAW_RECT 4
#define KARO_METAL_TYPE_TRIANGLE 5
#define KARO_METAL_TYPE_RAW_TRIANGLE 6

typedef struct KaroMetalLineData KaroMetalLineData;
struct KaroMetalLineData{
  KaroPackedFloat2 p1;
  KaroPackedFloat2 p2;
  KaroPackedFloat4 color;
  float arg1;
  float arg2;
  bool flag1;
  bool flag2;
  bool flag3;
  KaroMetalInt32 type;
};

typedef struct KaroVertexData KaroVertexData;
struct KaroVertexData{
  KaroPackedFloat2 pos;
  KaroPackedFloat2 p1;
  KaroPackedFloat2 p2;
  float arg1;
  float arg2;
  bool flag1;
  bool flag2;
  bool flag3;
  KaroPackedFloat4 color;
  int type; // 0 = triangle, 1 = circle
};

//typedef struct KaroVertexData KaroVertexData;
//struct KaroVertexData{
//  packed_float2 pos;
//  packed_float4 color;
////  int colorId;
////  float blend;
//  float edgeOffset;
//  int type; // 0 = solid, 1 = gradient 1to0, 2 = gradient 0to1
//  packed_float2 posP1;
//  packed_float2 posP2;
//  packed_float2 posP3;
//};

typedef struct KaroDrawEnvironmentData KaroDrawEnvironmentData;
struct KaroDrawEnvironmentData{
  matrix_float4x4 projectionMatrix;
  float zoom;
};


#endif // __MAC_10_11

#endif // KARO_SHADER_TYPES_INCLUDED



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
