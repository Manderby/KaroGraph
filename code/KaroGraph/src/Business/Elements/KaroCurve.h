//
//#ifndef KARO_CURVE_DEFINED
//#define KARO_CURVE_DEFINED
//
//
//
//#include "KaroCommon.h"
//#include "KaroColorIds.h"
//#include "KaroObject.h"
//KARO_PROTOTYPE(KaroOutputContext);
//KARO_PROTOTYPE(KaroHandle);
//KARO_PROTOTYPE(KaroJoin);
//
//
//
//typedef struct KaroCurve KaroCurve;
//
//// Creating and referencing curves
//KARO_API KaroCurve* karoCreateCurve(KaroJoin* p1, KaroHandle* q1, KaroHandle* q2, KaroJoin* p2, KaroColorId color, KaroLineThickness thickness, NAInt flags);
//KARO_API void karoGetCurveParameters(const KaroCurve* curve, NAPos p[4]);
//KARO_API void karoFillCurveChunkStack(KaroCurve* curve, NAStack* chunkStack, int16 leafExponent);
//
//// Getting position and distance information of curves
//KARO_API NAPos karoGetCurveAnchorPos(const KaroCurve* curve);
//KARO_API double karoGetCurveDistance(KaroCurve* curve, NAPos coord);
//KARO_API NARecti karoGetCurveBounds(const KaroCurve* curve);
//KARO_API NABool karoIsCurveContainedInRect(const KaroCurve* curve, NARect rect);
//
//// Getting Information about the curve
//KARO_API void karoGetCurveMainJoinsConst(const KaroCurve* curve, const KaroJoin** join1, const KaroJoin** join2);
//KARO_API void karoGetCurveMainJoinsMutable(const KaroCurve* curve, KaroJoin** join1, KaroJoin** join2);
//KARO_API void karoGetCurveMainHandlesConst(const KaroCurve* curve, const KaroHandle** handle1, const KaroHandle** handle2);
//KARO_API KaroColorId karoGetCurveColor(const KaroCurve* curve);
//KARO_API KaroLineThickness karoGetCurveThickness(const KaroCurve* curve);
//KARO_API NAInt karoGetCurveFlags(const KaroCurve* curve);
//
//// Selecting the curve
//KARO_API void karoSelectCurve(KaroCurve* curve, KaroLayer* selection, NARect coverRect, NABool add, NABool recursive);
//
//// Starting and stopping listeing
//KARO_API void karoStartCurveListening(KaroCurve* curve);
//KARO_API void karoStopCurveListening(KaroCurve* curve);
//
//// Drawing the curve
//KARO_API void karoDrawCurve(const KaroCurve* curve, KaroOutputContext* context);
//KARO_API void karoDrawCurveSurrounding(const KaroCurve* curve, KaroOutputContext* context);
//
//
//
//#endif // KARO_CURVE_DEFINED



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
