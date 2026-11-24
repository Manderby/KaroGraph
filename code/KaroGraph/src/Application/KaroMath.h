
#ifndef KARO_MATH_INCLUDED
#define KARO_MATH_INCLUDED

#include "KaroCommon.h"



#define KARO_CIRCLE_SUBDIVISIONS 72

typedef enum{
  KARO_LENGTH_UNIT_POINT,
  KARO_LENGTH_UNIT_MM,
  KARO_LENGTH_UNIT_MIL,
  KARO_LENGTH_UNIT_COUNT
} KaroLengthUnit;

extern const char* karo_unit_length_titles[KARO_LENGTH_UNIT_COUNT];

KARO_API void karoStartupMath(void);
KARO_API void karoShutdownMath(void);

KARO_API double karoSin(int64 index);
KARO_API double karoCos(int64 index);

KARO_API double karoPtToMM(double pt);
KARO_API double karoMMToPt(double mm);
KARO_API double karoPtToMil(double pt);
KARO_API double karoMilToPt(double mil);
KARO_API double karoPtToUnit(double value, KaroLengthUnit unit);
KARO_API double karoUnitToPt(double value, KaroLengthUnit unit);

double karoDistancePosPos(NAPos p1, NAPos p2);

#define karoMakePosi64WithPosRound(p) \
  naMakePosi64((int64)naRound((p).x), (int64)naRound((p).y))

#define karoMakePosi64WithPos(p) \
 naMakePosi64((int64)(p).x, (int64)(p).y)

#define karoMakePosWithPosi64(p) \
 naMakePos((double)(p).x, (double)(p).y)

#define karoMakePosWithSubPos(p) \
  naMakePos(naRound((p).x), naRound((p).y))

#define karoMakeRecti64WithRect(r) \
  naMakeRecti64Combination(karoMakePosi64WithPosRound((r).pos), karoMakePosi64WithPosRound(naGetRectEnd(r)))

#define karoMakeRectWithRecti64(r) \
  naMakeRectS((double)(r).pos.x, (double)(r).pos.y, (double)(r).size.width, (double)(r).size.height)

//// The Integer variant assumes pos to only contain integers, hence using a
//// more advanced and quicker conversion. But pos must be integral to work.
#define karoMakePosi64WithIntegerPos(p) \
  naMakePosi64((int64)naGetDoubleInteger((p).x), (int64)naGetDoubleInteger((p).y))


// BEZIER_CIRCLE_FACTOR
// The bezier circle factor denotes the distance of a handle point to its
// primary point so that the resulting curve approximates a unit circle.
// With that distance being gamma, the coefficients of the bezier curve are
// as follows:
// a_x = (2-gamma, gamma-3, 0, 1) 
// a_y = (-2+gamma, 3-2*gamma, gamma, 0)
// when setting the constraint that the curve at t=0.5 shall be at sin(45)
// or cos(45) respectively, one finds the following constant:
// ( (4./3.) * (sqrt(2.) - 1.))

#define BEZIER_CIRCLE_FACTOR 0.552284749830793398402251632279597438092895833835930764235572983987643304616

// Another way to compute the value above is by the formula
// ********
// factor = 4/3 * tan(alpha / 4) / tan(alpha / 2)
// ********
// where alpha is the angle between the difference of the two helper points
// to the two anchor points (whereas the second pair is inverted). Inserting
// 90 degrees into the formula returns the exact same value.
// But that formula (which took me 2 years to find!) works for every angle,
// as long as the two helper points lie exactly on the middle line of the two
// anchor points. 

// By the way, just for reference. Here are the matrix A and A^-1:
//     ( 1 1 1 1 )     ( p2 )           ( -2  2  1  1 )
// A = ( 0 0 0 1 ) b = ( p1 )    A^-1 = (  3 -3 -1 -2 )
//     ( 3 2 1 0 )     ( p2-q2 )        (  0  0  0  1 )
//     ( 0 0 1 0 )     ( q1-p1 )        (  0  1  0  0 )
//
// and multiplying the vector results in:
//  -p2 +p1 -q2 +q1
//  2p2 -p1 +q2 -2q1
//  q1 -p1
//  p1


#endif // KARO_MATH_INCLUDED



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
