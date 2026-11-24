
#include "Availability.h"
#ifdef __MAC_10_11  // Metal is only available since macOS 10.11


#include <metal_stdlib>
#include <simd/simd.h>
#include "ShaderTypes.h"
using namespace metal;

#define NA_ABY_FACTOR 0.75
#define SQRT2 1.414213562373095
#define SQRT2_HALF 0.707106781186548
#define SQRT2_DOUBLE 2.82842712474619
#define PI 3.141592653589793
#define PI_HALF 1.570796326794897
#define PI_FORTH 0.785398163397448
#define PI_DOUBLE 6.283185307179586
#define TESTCAPWIDTH 10

typedef struct{
    float4 pixelPos [[position]];
    float2 pos;
    float2 p1;
    float2 p2;
    float arg1;
    float arg2;
    bool flag1;
    bool flag2;
    bool flag3;

    float4 color;
    int type; // 0 = line, 1 = circle

} RasterizerData;


float naUnlinearizeColorValue(float value);
float naLinearizeColorValue(float value);
float karoAtan2(float y, float x);


float naUnlinearizeColorValue(float value) {
//  return pow(value, 1./2.2);
//  return value / (NA_ABY_FACTOR * value + (1. - NA_ABY_FACTOR));
  return value;
}
float naLinearizeColorValue(float value) {
//  return pow(value, 2.2);
//  return (1. - NA_ABY_FACTOR) * value / (1. - NA_ABY_FACTOR * value);
  return value;
}

float karoAtan2(float y, float x) {
  if(x > 0)
    return atan(y / x);
  else if(x < 0) {
    if(y >= 0)
      return atan(y / x) + PI;
    else
      return atan(y / x) - PI;
  }
  else if(y > 0)
    return PI_HALF;
  else if(y < 0)
    return -PI_HALF;
  else
    return 0;
}


kernel void karoGeometryFunc(
  constant KaroMetalLineData* in [[ buffer(0) ]],
  device KaroVertexData* out [[ buffer(1) ]],
  constant KaroDrawEnvironmentData* ded [[buffer(2)]],
  constant float4* colors [[buffer(3)]],
  uint id [[ thread_position_in_grid ]])
{
  int baseIndex = id * 6;
  
  // Compute the base color
  float4 baseColor = {
    naUnlinearizeColorValue(in[id].color[0]),
    naUnlinearizeColorValue(in[id].color[1]),
    naUnlinearizeColorValue(in[id].color[2]),
    in[id].color[3]};
  
  switch(in[id].type) {
  case KARO_METAL_TYPE_LINE: {
    float lineAng = karoAtan2(in[id].p2[1] - in[id].p1[1], in[id].p2[0] - in[id].p1[0]);
    
    // We expand the line by a pixel. We give the shader a diagonal size so
    // that enough pixels are available to be filled when creating 45 degree
    // lines.
    float expansion = SQRT2 / ded->zoom;
    float expandedLineWidth = in[id].arg1 + expansion;

    // compute the sizes needed in x and y for the expansion.
    float lineSpanx = cos(lineAng) * expandedLineWidth * .5f;
    float lineSpany = sin(lineAng) * expandedLineWidth * .5f;

    // Triangle coordinates:
    out[baseIndex + 0].pos = float2{in[id].p1[0] - lineSpanx - lineSpany, in[id].p1[1] - lineSpany + lineSpanx};
    out[baseIndex + 1].pos = float2{in[id].p1[0] - lineSpanx + lineSpany, in[id].p1[1] - lineSpany - lineSpanx};
    out[baseIndex + 2].pos = float2{in[id].p2[0] + lineSpanx - lineSpany, in[id].p2[1] + lineSpany + lineSpanx};
    out[baseIndex + 3].pos = float2{in[id].p1[0] - lineSpanx + lineSpany, in[id].p1[1] - lineSpany - lineSpanx};
    out[baseIndex + 4].pos = float2{in[id].p2[0] + lineSpanx - lineSpany, in[id].p2[1] + lineSpany + lineSpanx};
    out[baseIndex + 5].pos = float2{in[id].p2[0] + lineSpanx + lineSpany, in[id].p2[1] + lineSpany - lineSpanx};

    break;
  } case KARO_METAL_TYPE_DISC: {
    // We expand our two triangles by a diagonal pixel size. Diagonal because
    // we need sufficient space at the 45 degree angles, expecially when the
    // radius is very small
    float expansion = SQRT2 / ded->zoom;
    float expandedRadius = in[id].arg1 + expansion;

    // Triangle coordinates:
    out[baseIndex + 0].pos = float2{in[id].p1[0] - expandedRadius, in[id].p1[1] - expandedRadius};
    out[baseIndex + 1].pos = float2{in[id].p1[0] - expandedRadius, in[id].p1[1] + expandedRadius};
    out[baseIndex + 2].pos = float2{in[id].p1[0] + expandedRadius, in[id].p1[1] - expandedRadius};
    out[baseIndex + 3].pos = float2{in[id].p1[0] - expandedRadius, in[id].p1[1] + expandedRadius};
    out[baseIndex + 4].pos = float2{in[id].p1[0] + expandedRadius, in[id].p1[1] - expandedRadius};
    out[baseIndex + 5].pos = float2{in[id].p1[0] + expandedRadius, in[id].p1[1] + expandedRadius};

    // Other inputs for the fragment shader.
    
    break;
  } case KARO_METAL_TYPE_ARC: {
    // We expand our two triangles by a diagonal pixel size. Diagonal because
    // we need sufficient space at the 45 degree angles, expecially when the
    // radius and lineWidth is very small
    float expansion = SQRT2 / ded->zoom;
    float expandedLineWidth = in[id].arg2 + expansion;
    float totalRadius = in[id].arg1 + expandedLineWidth * .5;

    // Triangle coordinates:
    out[baseIndex + 0].pos = float2{in[id].p1[0] - totalRadius, in[id].p1[1] - totalRadius};
    out[baseIndex + 1].pos = float2{in[id].p1[0] - totalRadius, in[id].p1[1] + totalRadius};
    out[baseIndex + 2].pos = float2{in[id].p1[0] + totalRadius, in[id].p1[1] - totalRadius};
    out[baseIndex + 3].pos = float2{in[id].p1[0] - totalRadius, in[id].p1[1] + totalRadius};
    out[baseIndex + 4].pos = float2{in[id].p1[0] + totalRadius, in[id].p1[1] - totalRadius};
    out[baseIndex + 5].pos = float2{in[id].p1[0] + totalRadius, in[id].p1[1] + totalRadius};

    break;
  } case KARO_METAL_TYPE_RECT: {
    float expansion = .5 / ded->zoom;

    // Triangle coordinates:
    out[baseIndex + 0].pos = float2{in[id].p1[0] - expansion, in[id].p1[1] - expansion};
    out[baseIndex + 1].pos = float2{in[id].p1[0] - expansion, in[id].p1[1] + in[id].p2[1] + expansion};
    out[baseIndex + 2].pos = float2{in[id].p1[0] + in[id].p2[0] + expansion, in[id].p1[1] - expansion};
    out[baseIndex + 3].pos = float2{in[id].p1[0] - expansion, in[id].p1[1] + in[id].p2[1] + expansion};
    out[baseIndex + 4].pos = float2{in[id].p1[0] + in[id].p2[0] + expansion, in[id].p1[1] - expansion};
    out[baseIndex + 5].pos = float2{in[id].p1[0] + in[id].p2[0] + expansion, in[id].p1[1] + in[id].p2[1] + expansion};

  break;
  } case KARO_METAL_TYPE_RAW_RECT: {
    // Triangle coordinates:
    out[baseIndex + 0].pos = float2{in[id].p1[0], in[id].p1[1]};
    out[baseIndex + 1].pos = float2{in[id].p1[0], in[id].p1[1] + in[id].p2[1]};
    out[baseIndex + 2].pos = float2{in[id].p1[0] + in[id].p2[0], in[id].p1[1]};
    out[baseIndex + 3].pos = float2{in[id].p1[0], in[id].p1[1] + in[id].p2[1]};
    out[baseIndex + 4].pos = float2{in[id].p1[0] + in[id].p2[0], in[id].p1[1]};
    out[baseIndex + 5].pos = float2{in[id].p1[0] + in[id].p2[0], in[id].p1[1] + in[id].p2[1]};

  break;
  } case KARO_METAL_TYPE_TRIANGLE: {
    float2 d1 = {in[id].p2.x - in[id].p1.x, in[id].p2.y - in[id].p1.y};
    float2 d2 = {in[id].arg1 - in[id].p2.x, in[id].arg2 - in[id].p2.y};
    float2 d3 = {in[id].p1.x - in[id].arg1, in[id].p1.y - in[id].arg2};
    float2 o1 = {-d1.y, d1.x};
    float2 o2 = {-d2.y, d2.x};
    float2 o3 = {-d3.y, d3.x};
    o1 = o1 / length(o1);
    o2 = o2 / length(o2);
    o3 = o3 / length(o3);

    float expansion = .5 / ded->zoom;
    if(dot(d2 - d1, o1) > 0.) {expansion *= -1.;}

    float2 newp1 = in[id].p1;
    if(in[id].flag1) {newp1 += (expansion * o1);}
    float2 newp2 = in[id].p2;
    if(in[id].flag2) {newp2 += (expansion * o2);}
    float2 newp3 = float2{in[id].arg1, in[id].arg2};
    if(in[id].flag3) {newp3 += (expansion * o3);}

    float t11;
    float t12;
    if(abs(d1.x) < abs(d1.y)){
      float dxy1 = d1.x / d1.y;
      t12 = (newp2.x - newp1.x - newp2.y * dxy1 + newp1.y * dxy1) / (d2.y * dxy1 - d2.x);
      t11 = (newp2.y + t12 * d2.y - newp1.y) / d1.y;
    }else{
      float dyx1 = d1.y / d1.x;
      t12 = (newp2.y - newp1.y - newp2.x * dyx1 + newp1.x * dyx1) / (d2.x * dyx1 - d2.y);
      t11 = (newp2.x + t12 * d2.x - newp1.x) / d1.x;
    }

    float t21;
    float t22;
    if(abs(d2.x) < abs(d2.y)){
      float dxy2 = d2.x / d2.y;
      t22 = (newp3.x - newp2.x - newp3.y * dxy2 + newp2.y * dxy2) / (d3.y * dxy2 - d3.x);
      t21 = (newp3.y + t22 * d3.y - newp2.y) / d2.y;
    }else{
      float dyx2 = d2.y / d2.x;
      t22 = (newp3.y - newp2.y - newp3.x * dyx2 + newp2.x * dyx2) / (d3.x * dyx2 - d3.y);
      t21 = (newp3.x + t22 * d3.x - newp2.x) / d2.x;
    }

    float t31;
    float t32;
    if(abs(d3.x) < abs(d3.y)){
      float dxy3 = d3.x / d3.y;
      t32 = (newp1.x - newp3.x - newp1.y * dxy3 + newp3.y * dxy3) / (d1.y * dxy3 - d1.x);
      t31 = (newp1.y + t32 * d1.y - newp3.y) / d3.y;
    }else{
      float dyx3 = d3.y / d3.x;
      t32 = (newp1.y - newp3.y - newp1.x * dyx3 + newp3.x * dyx3) / (d1.x * dyx3 - d1.y);
      t31 = (newp1.x + t32 * d1.x - newp3.x) / d3.x;
    }

    out[baseIndex + 0].pos = newp3 + t31 * d3;
    out[baseIndex + 1].pos = newp1 + t11 * d1;
    out[baseIndex + 2].pos = newp2 + t21 * d2;
    out[baseIndex + 3].pos = float2{0, 0};
    out[baseIndex + 4].pos = float2{0, 0};
    out[baseIndex + 5].pos = float2{0, 0};

  break;
  } case KARO_METAL_TYPE_RAW_TRIANGLE: {
    // Triangle coordinates:
    out[baseIndex + 0].pos = in[id].p1;
    out[baseIndex + 1].pos = in[id].p2;
    out[baseIndex + 2].pos = float2{in[id].arg1, in[id].arg2};
    out[baseIndex + 3].pos = float2{0, 0};
    out[baseIndex + 4].pos = float2{0, 0};
    out[baseIndex + 5].pos = float2{0, 0};

  break;
}
}

  // Copy over all other arguments.
  out[baseIndex + 0].p1 = in[id].p1;
  out[baseIndex + 1].p1 = in[id].p1;
  out[baseIndex + 2].p1 = in[id].p1;
  out[baseIndex + 3].p1 = in[id].p1;
  out[baseIndex + 4].p1 = in[id].p1;
  out[baseIndex + 5].p1 = in[id].p1;
  out[baseIndex + 0].p2 = in[id].p2;
  out[baseIndex + 1].p2 = in[id].p2;
  out[baseIndex + 2].p2 = in[id].p2;
  out[baseIndex + 3].p2 = in[id].p2;
  out[baseIndex + 4].p2 = in[id].p2;
  out[baseIndex + 5].p2 = in[id].p2;
  out[baseIndex + 0].arg1 = in[id].arg1;
  out[baseIndex + 1].arg1 = in[id].arg1;
  out[baseIndex + 2].arg1 = in[id].arg1;
  out[baseIndex + 3].arg1 = in[id].arg1;
  out[baseIndex + 4].arg1 = in[id].arg1;
  out[baseIndex + 5].arg1 = in[id].arg1;
  out[baseIndex + 0].arg2 = in[id].arg2;
  out[baseIndex + 1].arg2 = in[id].arg2;
  out[baseIndex + 2].arg2 = in[id].arg2;
  out[baseIndex + 3].arg2 = in[id].arg2;
  out[baseIndex + 4].arg2 = in[id].arg2;
  out[baseIndex + 5].arg2 = in[id].arg2;
  out[baseIndex + 0].flag1 = in[id].flag1;
  out[baseIndex + 1].flag1 = in[id].flag1;
  out[baseIndex + 2].flag1 = in[id].flag1;
  out[baseIndex + 3].flag1 = in[id].flag1;
  out[baseIndex + 4].flag1 = in[id].flag1;
  out[baseIndex + 5].flag1 = in[id].flag1;
  out[baseIndex + 0].flag2 = in[id].flag2;
  out[baseIndex + 1].flag2 = in[id].flag2;
  out[baseIndex + 2].flag2 = in[id].flag2;
  out[baseIndex + 3].flag2 = in[id].flag2;
  out[baseIndex + 4].flag2 = in[id].flag2;
  out[baseIndex + 5].flag2 = in[id].flag2;
  out[baseIndex + 0].flag3 = in[id].flag3;
  out[baseIndex + 1].flag3 = in[id].flag3;
  out[baseIndex + 2].flag3 = in[id].flag3;
  out[baseIndex + 3].flag3 = in[id].flag3;
  out[baseIndex + 4].flag3 = in[id].flag3;
  out[baseIndex + 5].flag3 = in[id].flag3;
  out[baseIndex + 0].color = baseColor;
  out[baseIndex + 1].color = baseColor;
  out[baseIndex + 2].color = baseColor;
  out[baseIndex + 3].color = baseColor;
  out[baseIndex + 4].color = baseColor;
  out[baseIndex + 5].color = baseColor;
  out[baseIndex + 0].type = in[id].type;
  out[baseIndex + 1].type = in[id].type;
  out[baseIndex + 2].type = in[id].type;
  out[baseIndex + 3].type = in[id].type;
  out[baseIndex + 4].type = in[id].type;
  out[baseIndex + 5].type = in[id].type;
}



vertex RasterizerData karoVertexFunc(
  const device KaroVertexData* in [[ buffer(0) ]],
  unsigned int id [[ vertex_id ]],
  constant KaroDrawEnvironmentData* ded [[buffer(1)]])
{
  RasterizerData out;

  out.pixelPos = ded[0].projectionMatrix * float4(in[id].pos, 0.0, 1.0);
  
  // pos will be given in non-pixel coordinates.
  out.pos = in[id].pos;
  
  // Copy over all other arguments
  out.p1 = in[id].p1;
  out.p2 = in[id].p2;
  out.arg1 = in[id].arg1;
  out.arg2 = in[id].arg2;
  out.flag1 = in[id].flag1;
  out.flag2 = in[id].flag2;
  out.flag3 = in[id].flag3;
  out.color = in[id].color;
  out.type = in[id].type;
  
  return out;
}



float computeLineAlpha(float2 pos, float2 p1, float2 p2, float width, float zoom);
float computeFullDiscAlpha(float2 pos, float2 center, float radius, float zoom);
float computeDiscAlpha(float2 pos, float2 center, float radius, float startAng, float endAng, float zoom);
float computeArcAlpha(float2 pos, float2 center, float radius, float width, float startAng, float endAng, float zoom);
float computeRectAlpha(float2 pos, float2 origin, float2 size, float zoom);



float computeLineAlpha(float2 pos, float2 p1, float2 p2, float width, float zoom) {
  float alpha = 1.f;
  if (width * zoom < 1) {
    alpha = width * zoom;
  }

  float2 sampleDiff = pos - p1;
  float2 baseDiff = p2 - p1;
  float baseLength = length(baseDiff);

  // Using directly the sine is faster but proved too noisy:
  // float sampleLength = length(sampleDiff);
  // float dotProduct = dot(baseDiff, sampleDiff) / baseLength / sampleLength;
  // return sqrt(1. - dotProduct * dotProduct) * sampleLength;

  // We use the cosine instead to compute a projected point and then the
  // distance to the sample point.
  float dotProduct = dot(baseDiff, sampleDiff) / baseLength;
  float2 projectedDiff = baseDiff * dotProduct / baseLength;
  
  float t;
  if(abs(baseDiff.x) > abs(baseDiff.y)) {
    t = projectedDiff.x / baseDiff.x;
  }else{
    t = projectedDiff.y / baseDiff.y;
  }
  
  if(t < 0) {
    return alpha * computeFullDiscAlpha(pos, p1, width * .5, zoom);
  }else if(t > 1) {
    return alpha * computeFullDiscAlpha(pos, p2, width * .5, zoom);
  }else{
    // add 1/zoom to the width to the extra half pixel for anti aliasing
    float retAlpha = alpha * (((width + 1. / zoom) * .5) - distance(sampleDiff, projectedDiff)) * zoom;
    return retAlpha > 1. ? 1. : retAlpha;
  }
}



float computeFullDiscAlpha(float2 pos, float2 center, float radius, float zoom) {
  // add .5/zoom to the width to the extra half pixel for anti aliasing
  float dist = distance(pos, center);
  float alpha = ((radius + .5 / zoom) - dist) * zoom;
  if(alpha > 1.) {alpha = 1.;}
  if(alpha < 0.) {alpha = 0.;}
  return alpha;
}



float computeDiscAlpha(float2 pos, float2 center, float radius, float startAng, float endAng, float zoom) {
  float alpha = 1.f;
  
  float2 diff = pos - center;
  float lineAng = karoAtan2(diff.y, diff.x);
  float halfAng = (startAng + endAng) * .5;
  if(lineAng > halfAng + PI) {lineAng -= PI_DOUBLE;}
  if(lineAng < halfAng - PI) {lineAng += PI_DOUBLE;}

  alpha *= computeFullDiscAlpha(pos, center, radius, zoom);

  // This does not work yet. Try later.
  if(lineAng < startAng) {
    float2 startAngPoint = {center.x + cos(startAng) * radius, center.y + sin(startAng) * radius};
    alpha *= computeLineAlpha(pos, center, startAngPoint, 0.f, zoom);
  }else if(lineAng > endAng) {
    float2 endAngPoint = {center.x + cos(endAng) * radius, center.y + sin(endAng) * radius};
    alpha *= computeLineAlpha(pos, center, endAngPoint, 0.f, zoom);
  }
  return alpha;
}



float computeArcAlpha(float2 pos, float2 center, float radius, float width, float startAng, float endAng, float zoom) {
  float alpha = 1.f;
  if (width * zoom < 1)
  {
    alpha = width * zoom;
  }

  float2 diff = pos - center;
  float lineAng = karoAtan2(diff.y, diff.x);
  float halfAng = (startAng + endAng) * .5;
  if(lineAng > halfAng + PI) {lineAng -= PI_DOUBLE;}
  if(lineAng < halfAng - PI) {lineAng += PI_DOUBLE;}

  if(lineAng < startAng) {
    float2 capCenter = {center.x + cos(startAng) * radius, center.y + sin(startAng) * radius};
    alpha *= computeFullDiscAlpha(pos, capCenter, width * .5, zoom);
  }else if(lineAng > endAng) {
    float2 capCenter = {center.x + cos(endAng) * radius, center.y + sin(endAng) * radius};
    alpha *= computeFullDiscAlpha(pos, capCenter, width * .5, zoom);
  }else{
    float dist = length(diff);
    float retAlpha;
    if(dist > radius) {
      retAlpha = alpha * ((radius + width * .5 + .5 / zoom) - dist) * zoom;
    }else{
      retAlpha = alpha * (dist - (radius - width * .5 - .5 / zoom)) * zoom;
    }
    return retAlpha > 1. ? 1. : retAlpha;
  }

  return alpha;
}



float computeRectAlpha(float2 pos, float2 origin, float2 size, float zoom) {
  float alpha = 1.;
  float expansion = .5f / zoom;
  
  if(pos.x < origin.x - expansion) {
    alpha *= 0.;
  }else if(pos.x > origin.x + size.x + expansion) {
    alpha *= 0.;
  }else if(pos.x < origin.x + expansion) {
    alpha *= 1. - ((origin.x + expansion) - pos.x) * zoom;
  }else if(pos.x > origin.x + size.x - expansion) {
    alpha *= 1. - (pos.x - (origin.x  + size.x - expansion)) * zoom;
  }
  if(alpha < 0.) {alpha = 0.;}
  
  if(pos.y < origin.y - expansion) {
    alpha *= 0.;
  }else if(pos.y > origin.y + size.y + expansion) {
    alpha *= 0.;
  }else if(pos.y < origin.y + expansion) {
    alpha *= 1. - ((origin.y + expansion) - pos.y) * zoom;
  }else if(pos.y > origin.y + size.y - expansion) {
    alpha *= 1. - (pos.y - (origin.y  + size.y - expansion)) * zoom;
  }
  if(alpha < 0.) {alpha = 0.;}

  return alpha;
}



float computeTriangleAlpha(float2 pos, float2 p1, float2 p2, float2 p3, bool flag1, bool flag2, bool flag3, float zoom) {
  float alpha = 1.;
  float expansion = -0.5f;

  float d1x = p2.x - p1.x;
  float d1y = p2.y - p1.y;
  float d2x = p3.x - p2.x;
  float d2y = p3.y - p2.y;
  float d3x = p1.x - p3.x;
  float d3y = p1.y - p3.y;
  
  float diff1 = flag1
    ? abs(d1y * pos.x - d1x * pos.y + p2.x * p1.y - p1.x * p2.y) / sqrt(d1x * d1x + d1y * d1y) * zoom + expansion
    : 1.;
  float diff2 = flag2
    ? abs(d2y * pos.x - d2x * pos.y + p3.x * p2.y - p2.x * p3.y) / sqrt(d2x * d2x + d2y * d2y) * zoom + expansion
    : 1.;
  float diff3 = flag3
    ? abs(d3y * pos.x - d3x * pos.y + p1.x * p3.y - p3.x * p1.y) / sqrt(d3x * d3x + d3y * d3y) * zoom + expansion
    : 1.;
  alpha = diff1;
  if(diff2 < alpha) {alpha = diff2;}
  if(diff3 < alpha) {alpha = diff3;}
    
  return alpha;
}



// type KARO_METAL_TYPE_LINE:
//   p1, p2: the two endpoints, arg1: lineWidth
// type KARO_METAL_TYPE_DISC:
//   p1: center, p2: start and end angle, arg1: radius
// type KARO_METAL_TYPE_ARC:
//   p1: center, p2: start and end angle, arg1: radius, arg2: lineWidth
// type KARO_METAL_TYPE_RECT:
//   p1: origin, p2: size
// type KARO_METAL_TYPE_RAW_RECT:
//   p1: origin, p2: size
// type KARO_METAL_TYPE_TRIANGLE:
//   p1: point1, p2: point2, arg1+arg2: point3
// type KARO_METAL_TYPE_RAW_TRIANGLE:
//   p1: point1, p2: point2, arg1+arg2: point3

fragment float4 karoFragmentFunc(
  RasterizerData in [[stage_in]],
  constant KaroDrawEnvironmentData* ded [[buffer(0)]])
{
  float alpha = 1.f;
  switch(in.type) {
  case KARO_METAL_TYPE_LINE:
    alpha = computeLineAlpha(
      in.pos,
      in.p1,
      in.p2,
      in.arg1,
      ded->zoom);
    break;
  case KARO_METAL_TYPE_DISC:
    alpha = computeDiscAlpha(
      in.pos,
      in.p1,
      in.arg1,
      in.p2.x,
      in.p2.y,
      ded->zoom);
    break;
  case KARO_METAL_TYPE_ARC:
    alpha = computeArcAlpha(
      in.pos,
      in.p1,
      in.arg1,
      in.arg2,
      in.p2.x,
      in.p2.y,
      ded->zoom);
    break;
  case KARO_METAL_TYPE_RECT:
    alpha = computeRectAlpha(
      in.pos,
      in.p1,
      in.p2,
      ded->zoom);
    break;
  case KARO_METAL_TYPE_RAW_RECT:
    alpha = 1.;
    break;
  case KARO_METAL_TYPE_TRIANGLE:
    alpha = computeTriangleAlpha(
      in.pos,
      in.p1,
      in.p2,
      float2{in.arg1, in.arg2},
      in.flag1,
      in.flag2,
      in.flag3,
      ded->zoom);
    break;
  case KARO_METAL_TYPE_RAW_TRIANGLE:
    alpha = .2;
    break;
  }

  float totalAlpha = in.color.a * alpha;

  // Non-premultiplied
  return {
    in.color.r,
    in.color.g,
    in.color.b,
    totalAlpha};
    
  // premultiplied: Looks like this is not needed anymore
//  return {
//    in.color.r * totalAlpha,
//    in.color.g * totalAlpha,
//    in.color.b * totalAlpha,
//    totalAlpha};
}


#endif // __MAC_10_11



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
