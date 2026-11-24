
#include "KaroMath.h"

#include "NAMath/NAMathOperators.h"



double karo_sin[KARO_CIRCLE_SUBDIVISIONS];
double karo_cos[KARO_CIRCLE_SUBDIVISIONS];

const char* karo_unit_length_titles[KARO_LENGTH_UNIT_COUNT] = {
  [KARO_LENGTH_UNIT_POINT] = "pt",
  [KARO_LENGTH_UNIT_MM]    = "mm",
  [KARO_LENGTH_UNIT_MIL]   = "mil"
};



KARO_DEF void karoStartupMath() {
  for(size_t i = 0; i < KARO_CIRCLE_SUBDIVISIONS; ++i) {
    karo_sin[i] = naSin((NA_PI2 / (double)KARO_CIRCLE_SUBDIVISIONS) * (double)i);
    karo_cos[i] = naCos((NA_PI2 / (double)KARO_CIRCLE_SUBDIVISIONS) * (double)i);
  }
}



KARO_DEF void karoShutdownMath() {
  // nothing to do
}



KARO_DEF double karoSin(int64 index) {
  index %= KARO_CIRCLE_SUBDIVISIONS;
  if(index < 0) {index += KARO_CIRCLE_SUBDIVISIONS;}
  #ifndef NDEBUG
    if(index < 0 || index >= KARO_CIRCLE_SUBDIVISIONS)
      karoCrash("index out of range");
  #endif
  return karo_sin[index];
}



KARO_DEF double karoCos(int64 index) {
  index %= KARO_CIRCLE_SUBDIVISIONS;
  if(index < 0) {index += KARO_CIRCLE_SUBDIVISIONS;}
  #ifndef NDEBUG
    if(index < 0 || index >= KARO_CIRCLE_SUBDIVISIONS)
      karoCrash("index out of range");
  #endif
  return karo_cos[index];
}



KARO_DEF double karoPtToMM(double pt) {
  return pt * 25.4 / 72.;
}
KARO_DEF double karoMMToPt(double mm) {
  return mm * 72. / 25.4;
}
KARO_DEF double karoPtToMil(double pt) {
  return pt * 1000. / 72;
}
KARO_DEF double karoMilToPt(double mil) {
  return mil * 72 / 1000.;
}



KARO_DEF double karoPtToUnit(double value, KaroLengthUnit unit) {
  switch(unit) {
  case KARO_LENGTH_UNIT_POINT:
    return value;
  case KARO_LENGTH_UNIT_MM:
    return karoPtToMM(value);
  case KARO_LENGTH_UNIT_MIL:
    return karoPtToMil(value);
  default:
    return value;
  }
}



KARO_DEF double karoUnitToPt(double value, KaroLengthUnit unit) {
  switch(unit) {
  case KARO_LENGTH_UNIT_POINT:
    return value;
  case KARO_LENGTH_UNIT_MM:
    return karoMMToPt(value);
  case KARO_LENGTH_UNIT_MIL:
    return karoMilToPt(value);
  default:
    return value;
  }
}



double karoDistancePosPos(NAPos p1, NAPos p2) {
  double diffx = p2.x - p1.x;
  double diffy = p2.y - p1.y;
  return naSqrt(diffx * diffx + diffy * diffy);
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
