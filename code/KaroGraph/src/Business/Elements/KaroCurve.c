//
//#include "KaroCurve.h"
//#include "NAStack.h"
//#include "NATree.h"
//#include "NAVectorAlgebra.h"
//
//#include "KaroChunk.h"
//#include "KaroOutputContext.h"
//#include "KaroElement.h"
//#include "KaroHandle.h"
//#include "KaroJoin.h"
//
//
//struct KaroCurve{
//  KaroElement elem;
//  KaroJoin* p1;
//  KaroHandle* q1;
//  KaroHandle* q2;
//  KaroJoin* p2;
//  NAPos parameters[4];
//  KaroColorId color;
//  KaroLineThickness thickness;
//  NAInt flags;
//};
//
//void karo_DestructCurve(KaroCurve* curve);
//NA_RUNTIME_TYPE(KaroCurve, karo_DestructCurve, NA_TRUE);
//
//
//
//// sqrt(5)/5 + (1-2*sqrt(2))/3
//#define KARO_MANDBEZIER_LINEAR_FACTOR -0.162262112748772
//// 3*(3*sqrt(5)-5)-3*sqrt(2)
//#define KARO_MANDBEZIER_RECIPROC_FACTOR 0.881971110378822
//
//// -x^2*2/(3*(x+1)^2)+2/3
//// Works perfectly with ( (4./3.) * (sqrt(2.) - 1.))
//
//KARO_HDEF void karoConvertCurveManderToBezier(NAPos* ppos1, NAPos* qpos1, NAPos* qpos2, NAPos* ppos2) {
//  NAVec2d vec2 = {qpos1->x - ppos1->x, qpos1->y - ppos1->y};
//  NAVec2d vec3 = {ppos2->x - qpos2->x, ppos2->y - qpos2->y};
//  double len2 = naLengthV2d(vec2);
//  double len3 = naLengthV2d(vec3);
//  double alpha = NA_PI_HALF;
//  if(len2 != 0. && len3 != 0.) {
//    alpha = acos(-naDotV2d(vec2, vec3) / len2 / len3);
//  }
//  double lengthFactor;
//  if(naAlmost(alpha, NA_PI)) {
//    lengthFactor = 2.;
//  }else if(naAlmost(alpha, 0.)) {
//    lengthFactor = -2. + 6. * BEZIER_CIRCLE_FACTOR;
//  }else if(alpha < NA_PI_HALF) {
//    lengthFactor = -4. * tan(alpha / 4.) / tan(alpha / 2.) + 6. * BEZIER_CIRCLE_FACTOR;
//  }else{
//    lengthFactor = 4. * tan((NA_PI - alpha) / 4.) / tan((NA_PI - alpha) / 2.);
//  }
//  qpos1->x = ppos1->x + vec2[0] * lengthFactor;
//  qpos1->y = ppos1->y + vec2[1] * lengthFactor;
//  qpos2->x = ppos2->x - vec3[0] * lengthFactor;
//  qpos2->y = ppos2->y - vec3[1] * lengthFactor;
//}
//
//
//KARO_DEF KaroCurve* karoCreateCurve(KaroJoin* p1, KaroHandle* q1, KaroHandle* q2, KaroJoin* p2, KaroColorId color, KaroLineThickness thickness, NAInt flags) {
//  KaroCurve* curve = naCreate(KaroCurve);
//  karoInitElement(&curve->elem, KARO_ELEMENT_CURVE);
//  
//  curve->p1 = naRetain(p1);
//  curve->q1 = naRetain(q1);
//  curve->q2 = naRetain(q2);
//  curve->p2 = naRetain(p2);
//
////  const KaroJoin* join1;
////  const KaroHandle* handle1;
////  const KaroHandle* handle2;
////  const KaroJoin* join2;
////  karoGetCurveMainJoinsConst(curve, &join1, &join2);
////  karoGetCurveMainHandlesConst(curve, &handle1, &handle2);
//  NAPos ppos1 = karoGetJoinAnchorPos(p1);
//  NAPos qpos1 = karoGetHandleAnchorPos(q1);
//  NAPos qpos2 = karoGetHandleAnchorPos(q2);
//  NAPos ppos2 = karoGetJoinAnchorPos(p2);
//  
////  NAPos ppos1 = {0, 0};
////  NAPos qpos1 = {0, 10};
////  NAPos qpos2 = {10, 10};
////  NAPos ppos2 = {10, 0};
//
////  NASize hakaSize = karoGetOutputContextHakaSize(context);
////  ppos1 = karoConvertHakaToPointPos(hakaSize, ppos1);
////  qpos1 = karoConvertHakaToPointPos(hakaSize, qpos1);
////  qpos2 = karoConvertHakaToPointPos(hakaSize, qpos2);
////  ppos2 = karoConvertHakaToPointPos(hakaSize, ppos2);
//
//  karoConvertCurveManderToBezier(&ppos1, &qpos1, &qpos2, &ppos2);
//
////  NAPos parameters[4];
//
//  curve->parameters[0].x = ppos1.x + qpos1.x - qpos2.x - ppos2.x;
//  curve->parameters[1].x = -ppos1.x -2 * qpos1.x + qpos2.x + 2 * ppos2.x;
//  curve->parameters[2].x = qpos1.x - ppos1.x;
//  curve->parameters[3].x = ppos1.x;
//  curve->parameters[0].y = ppos1.y + qpos1.y - qpos2.y - ppos2.y;
//  curve->parameters[1].y = -ppos1.y -2 * qpos1.y + qpos2.y + 2 * ppos2.y;
//  curve->parameters[2].y = qpos1.y - ppos1.y;
//  curve->parameters[3].y = ppos1.y;
//
//
//  // be the qpos2 the derivative.
////  curve->parameters[0].x = -3 * ppos2.x + ppos1.x + qpos2.x + qpos1.x;
////  curve->parameters[1].x = 4 * ppos2.x - ppos1.x - qpos2.x -2 * qpos1.x;
////  curve->parameters[2].x = qpos1.x - ppos1.x;
////  curve->parameters[3].x = ppos1.x;
////  curve->parameters[0].y = -3 * ppos2.y + ppos1.y + qpos2.y + qpos1.y;
////  curve->parameters[1].y = 4 * ppos2.y - ppos1.y - qpos2.y -2 * qpos1.y;
////  curve->parameters[2].y = qpos1.y - ppos1.y;
////  curve->parameters[3].y = ppos1.y;
//
//  curve->color = color;
//  curve->thickness = thickness;
//  curve->flags = flags;
//    
//  return curve;
//}
//
//
//
//KARO_HDEF void karo_DestructCurve(KaroCurve* curve) {
//  naRelease(curve->p1);
//  naRelease(curve->q1);
//  naRelease(curve->q2);
//  naRelease(curve->p2);
//}
//
//// ( - b +- sqrt(b^2 - 4ac) ) / 2a 
//
//
//KARO_DEF void karoGetQuadraticExtremes(double a, double b, double c, double* t1, double* t2) {
//  if(naAlmostZero(a)) {
//    if(naAlmostZero(b)) {
//      *t1 = 1.;
//      *t2 = 1.;
//    }else{
//      // linear case
//      *t1 = -c / b;
//      if(*t1 < 0.) {*t1 = 1.;}
//      if(*t1 > 1.) {*t1 = 1.;}
//      *t2 = 1.;
//    }
//  }else{
//    // quadratic case
//    double determinante = b * b - 4. * a * c;
//    if(determinante < 0. || naAlmostZero(a)) {
//      *t1 = 1.;
//      *t2 = 1.;
//    }else if(determinante == 0.) {
//      *t1 = -b / (2 * a);
//      if(*t1 < 0.) {*t1 = 1.;}
//      if(*t1 > 1.) {*t1 = 1.;}
//      *t2 = 1.;
//    }else{
//      double root = naSqrt(determinante);
//      *t1  = (-b - root) / (2 * a);
//      *t2  = (-b + root) / (2 * a);
//      if(*t1 < 0.) {*t1 = 1.;}
//      if(*t1 > 1.) {*t1 = 1.;}
//      if(*t2 < 0.) {*t2 = 1.;}
//      if(*t2 > 1.) {*t2 = 1.;}
//      if(*t2 < *t1) {naSwap(t1, t2);}
//    }
//  }
//}
//
//
//
//KARO_DEF void karoGetCurveExtreme(const KaroCurve* curve, double t[6]) {
//  t[0] = 0.;
//  karoGetQuadraticExtremes(3. * curve->parameters[0].x, 2. * curve->parameters[1].x, 1. * curve->parameters[2].x, &t[1], &t[2]);
//  karoGetQuadraticExtremes(3. * curve->parameters[0].y, 2. * curve->parameters[1].y, 1. * curve->parameters[2].y, &t[3], &t[4]);
//  t[5] = 1.;
//  
//  // Now, we got all potential extremes. Let's sort them.
//  // Note that karoGetQuadraticExtremes ensures that A must be lower than B
//  // and C must be lower than D
//  
//  if(t[4] < t[2]) {
//    // The second x extreme (B) is at the end.
//    if(t[1] < t[3]) {
//      // The first x extreme (A) comes before the first y extreme(C).
//      naSwap64(&t[2], &t[4]); // 0ABCD1 > 0ADCB1
//      naSwap64(&t[2], &t[3]); // 0ADCB1 > 0ACDB1
//    }else if(t[1] < t[4]) {
//      // The first x extreme (A) comes before the second y extreme(D).
//      naSwap64(&t[1], &t[3]); // 0ABCD1 > 0CBAD1
//      naSwap64(&t[2], &t[4]); // 0CBAD1 > 0CDAB1 
//      naSwap64(&t[2], &t[3]); // 0CDAB1 > 0CADB1 
//    }else{
//      // The first x extreme (A) comes after the y extremes (CD).
//      naSwap64(&t[1], &t[3]); // 0ABCD1 > 0CBAD1
//      naSwap64(&t[2], &t[4]); // 0CBAD1 > 0CDAB1
//    }
//  }else{
//    // The second y extreme (D) is at the end.
//    if(t[3] < t[1]) {
//      // The first y extreme (C) comes before the first x extreme(A).
//      naSwap64(&t[1], &t[3]); // 0ABCD1 > 0CBAD1
//      naSwap64(&t[2], &t[3]); // 0CBAD1 > 0CABD1
//    }else if(t[3] < t[2]) {
//      // The first y extreme (C) comes before the second x extreme(B).
//      naSwap64(&t[2], &t[3]); // 0ABCD1 > 0ACBD1
//    }else{
//      // nothing. All elements are in order 0ABCD1 > 0ABCD1
//    }
//  }
//}
//
//
//
//KARO_DEF void karoFillCurveChunkStack(KaroCurve* curve, NAStack* chunkStack, int16 leafExponent) {
//  NA_UNUSED(curve);
//  NA_UNUSED(chunkStack);
//  NA_UNUSED(leafExponent);
//  const KaroJoin* join1;
//  const KaroJoin* join2;
//  karoGetCurveMainJoinsConst(curve, &join1, &join2);
//
//  *(NAPosi64*)naPushStack(chunkStack) = karoMakePosi64WithPosRound(karoGetJoinAnchorPos(curve->p1));
//
//  double t[6];
//  karoGetCurveExtreme(curve, t);
//  
//  NARect chunkRect;
//  NAPos coord = karoGetJoinAnchorPos(join1);
//
//  double leafwidth = naMakeDoubleWithExponent((int32)leafExponent);
//  NASize leafsize = naMakeSize(leafwidth, leafwidth);
//  NARect leafalign = naMakeRect(naMakePos(0, 0), leafsize);
//  chunkRect = naMakeRect(naMakePosWithAlignment(naMakePos(naRound(coord.x), naRound(coord.y)), leafalign), leafsize);
//
//  int l = 0;
//  // We go through all extreme point pairs (l, l+1) until l becomes 1.
//  while(t[l] < 1.) {
////    while(1) {
////      *(NAPosi*)naPushStack(chunkStack) = karoMakePosi64WithPos(chunkRect.pos);
//      
////      double xt = 999;
////      if(xDir == -1) {xt = (chunkRect.pos.x - origin.x) / size.width;}
////      else if(xDir ==  1) {xt = (naGetRectEndX(chunkRect) - origin.x) / size.width;}
////      double yt = 999;
////      if(yDir == -1) {yt = (chunkRect.pos.y - origin.y) / size.height;}
////      else if(yDir ==  1) {yt = (naGetRectEndY(chunkRect) - origin.y) / size.height;}
////      
////      if(xt < yt) {
////        if(xt > 1) {break;}
////        chunkRect.pos.x += xDir * chunkRect.size.width;
////      }else{
////        if(yt > 1) {break;}
////        chunkRect.pos.y += yDir * chunkRect.size.height;
////      }      
////    }
//    l++;
//  }
//  
////  double l = t[0];
////  double m;
////  double r = t[1];
////  NAPos lpos = karoMakePosi64WithPosRound(karoGetJoinAnchorPos(curve->p1));
////  NAPos rpos = karoMakePosi64WithPosRound(karoGetCurvePos(r));
////  NAPos lalignpos = naGetQuadTreeAlignedRect(leafExponent, lpos).pos;
////  NAPos ralignpos = naGetQuadTreeAlignedRect(leafExponent, rpos).pos;
////  
////  NAInt i = 2;
////  while(1) {
////    
////    if(naEqualPos(lalignpos, ralignpos)) {
////      ++i;
////      if(i == 6) {break;}
////    }
////    
////    NAPos pos = naGetCurvePos();
////    NAPos alignpos = naGetQuadTreeAlignedRect(leafExponent, naMakePos(naRound(coord.x), naRound(coord.y))).pos;
////  }
////  NARect chunkRect = naGetQuadTreeAlignedRect(leafExponent, naMakePos(naRound(coord.x), naRound(coord.y)));
//
//    
////  NA_UNUSED(curve);
////  NA_UNUSED(chunkStack);
////  NA_UNUSED(leafExponent);
////  const KaroJoin* join1;
////  const KaroJoin* join2;
////  karoGetEdgeMainJoinsConst(edge, &join1, &join2);
////  NAPos origin = karoGetJoinAnchorPos(join1);
////  NAPos pos2 = karoGetJoinAnchorPos(join2);
////
////  NASize size = naMakeSizeE(pos2.x - origin.x, pos2.y - origin.y);
////  NAInt xDir = (size.width < 0) ? -1 : 1;
////  if(size.width == 0) {xDir = 0;}
////  NAInt yDir = (size.height < 0) ? -1 : 1;
////  if(size.height == 0) {yDir = 0;}
////  
////  // Find all chunks, this edge is overlapping with.
////  NARect chunkRect;
////  NAPos coord = karoGetJoinAnchorPos(join1);
////  chunkRect = naGetQuadTreeAlignedRect(leafExponent, naMakePos(naRound(coord.x), naRound(coord.y)));
////  while(1) {
////    *(NAPosi*)naPushStack(chunkStack) = karoMakePosi64WithPos(chunkRect.pos);
////    
////    double xt = 999;
////    if(xDir == -1) {xt = (chunkRect.pos.x - origin.x) / size.width;}
////    else if(xDir ==  1) {xt = (naGetRectEndX(chunkRect) - origin.x) / size.width;}
////    double yt = 999;
////    if(yDir == -1) {yt = (chunkRect.pos.y - origin.y) / size.height;}
////    else if(yDir ==  1) {yt = (naGetRectEndY(chunkRect) - origin.y) / size.height;}
////    
////    if(xt < yt) {
////      if(xt > 1) {break;}
////      chunkRect.pos.x += xDir * chunkRect.size.width;
////    }else{
////      if(yt > 1) {break;}
////      chunkRect.pos.y += yDir * chunkRect.size.height;
////    }
////    
////  }
//}
//
//
//
//KARO_DEF NAPos karoGetCurveAnchorPos(const KaroCurve* curve) {
//  return karoGetJoinAnchorPos(curve->p1);
//}
//
//
//
//KARO_DEF double karoGetCurveDistance(KaroCurve* curve, NAPos coord) {
//  NA_UNUSED(curve);
//  NA_UNUSED(coord);
//  double dist = 999.;
////  NAPos pos1 = karoGetJoinAnchorPos(edge->p1);
////  NAPos pos2 = karoGetJoinAnchorPos(edge->p2);
////  
////  NAVec2d vec = {pos2.x - pos1.x, pos2.y - pos1.y};
////  double vecdot = naDotV2dS(vec);
////  if(vecdot != 0.) {
////    double t = -(vec[0] * (pos1.x - coord.x) + vec[1] * (pos1.y - coord.y)) / vecdot;
////    if(t < 0.) {t = 0.;}
////    if(t > 1.) {t = 1.;}
////    NAPos desiredpos = naMakePos(pos1.x + t * vec[0], pos1.y + t * vec[1]);
////    dist = naDistancePosPos(coord, desiredpos);
////  }
//  return dist;
//}
//
//
//
//KARO_DEF NARecti karoGetCurveBounds(const KaroCurve* curve) {
//  NA_UNUSED(curve);
////  NAPos pos1 = karoGetJoinAnchorPos(edge->p1);
////  NAPos pos2 = karoGetJoinAnchorPos(edge->p2);
////  return naMakeRecti64WithPosAndPos(
////    karoMakePosi64WithPosRound(pos1),
////    karoMakePosi64WithPosRound(pos2));
//  return naMakeRectiEmpty();
//}
//
//
//
//KARO_DEF NABool karoIsCurveContainedInRect(const KaroCurve* curve, NARect rect) {
//  NA_UNUSED(curve);
//  NA_UNUSED(rect);
////  NAPos pos1 = karoGetJoinAnchorPos(edge->p1);
////  NAPos pos2 = karoGetJoinAnchorPos(edge->p2);
////  return karoClipLine(&pos1, &pos2, &rect, NA_NULL, NA_NULL);
//  return NA_TRUE;
//}
//
//
//
//KARO_DEF void karoGetCurveMainJoinsConst(const KaroCurve* curve, const KaroJoin** join1, const KaroJoin** join2) {
//  *join1 = curve->p1;
//  *join2 = curve->p2;
//}
//
//
//
//KARO_DEF void karoGetCurveMainJoinsMutable(const KaroCurve* curve, KaroJoin** join1, KaroJoin** join2) {
//  *join1 = curve->p1;
//  *join2 = curve->p2;
//}
//
//
//
//KARO_DEF void karoGetCurveMainHandlesConst(const KaroCurve* curve, const KaroHandle** handle1, const KaroHandle** handle2) {
//  *handle1 = curve->q1;
//  *handle2 = curve->q2;
//}
//
//
//
//KARO_DEF void karoGetCurveMainHandlesMutable(const KaroCurve* curve, KaroHandle** handle1, KaroHandle** handle2) {
//  *handle1 = curve->q1;
//  *handle2 = curve->q2;
//}
//
//
//
//KARO_DEF KaroColorId karoGetCurveColor(const KaroCurve* curve) {
//  return curve->color;
//}
//
//
//
//KARO_DEF KaroLineThickness karoGetCurveThickness(const KaroCurve* curve) {
//  return curve->thickness;
//}
//
//
//
//KARO_DEF NAInt karoGetCurveFlags(const KaroCurve* curve) {
//  return curve->flags;
//}
//
//
//
//KARO_DEF void karoSelectCurve(KaroCurve* curve, KaroLayer* selection, NARect coverRect, NABool add, NABool recursive) {
//  NA_UNUSED(curve);
//  NA_UNUSED(selection);
//  NA_UNUSED(coverRect);
//  NA_UNUSED(add);
//  NA_UNUSED(recursive);
////  karoSelectLayerObject(selection, (KaroObject*)edge, add);
////  const KaroJoin* join1;
////  const KaroJoin* join2;
////  karoGetEdgeMainJoinsConst(edge, &join1, &join2);
////  if(recursive) {
////    karoSelectObject((KaroObject*)join1, selection, coverRect, add, recursive);
////    karoSelectObject((KaroObject*)join2, selection, coverRect, add, recursive);
////  }else{
////    NAInt joinCount = 0;
////    if(karoIsObjectContainedInRect((KaroObject*)join1, coverRect)) {
////      joinCount++;
////      karoSelectObject((KaroObject*)join1, selection, coverRect, add, recursive);
////    }
////    if(karoIsObjectContainedInRect((KaroObject*)join2, coverRect)) {
////      joinCount++;
////      karoSelectObject((KaroObject*)join2, selection, coverRect, add, recursive);
////    }
////    if(!joinCount) {
////      karoSelectObject((KaroObject*)join1, selection, coverRect, add, recursive);
////      karoSelectObject((KaroObject*)join2, selection, coverRect, add, recursive);
////    }
////  }
//}
//
//
//
//KARO_DEF void karoStartCurveListening(KaroCurve* curve) {
//  karoListenJoin(curve->p1, (KaroObject*)curve);
//  karoListenHandle(curve->q1, (KaroObject*)curve);
//  karoListenHandle(curve->q2, (KaroObject*)curve);
//  karoListenJoin(curve->p2, (KaroObject*)curve);
//}
//KARO_DEF void karoStopCurveListening(KaroCurve* curve) {
//  karoUnlistenJoin(curve->p1, (KaroObject*)curve);
//  karoUnlistenHandle(curve->q1, (KaroObject*)curve);
//  karoUnlistenHandle(curve->q2, (KaroObject*)curve);
//  karoUnlistenJoin(curve->p2, (KaroObject*)curve);
//}
//
//
//KARO_HDEF NAPos karoGetCurvePosForT(const KaroCurve* curve, double t) {
//  return naMakePos(
//    ((curve->parameters[0].x * t + curve->parameters[1].x) * t + curve->parameters[2].x) * t + curve->parameters[3].x,
//    ((curve->parameters[0].y * t + curve->parameters[1].y) * t + curve->parameters[2].y) * t + curve->parameters[3].y);
//}
//
//
//
//#define KARO_DOTTED_LINE_LEN 2.
//#define KARO_DASHED_LINE_LEN 6.
//
//KARO_DEF void karoDrawCurve(const KaroCurve* curve, KaroOutputContext* context) {
//  NA_UNUSED(curve);
//  NA_UNUSED(context);
//  
////  NAVec2d diff = {pos2.x - pos1.x, pos2.y - pos1.y};
////  double ang = naAtan2(diff[1], diff[0]);
////  double arrowsize;
////
////  KaroLineThickness lineThickness = edge->thickness;
////  if(karoGetOutputContextDrawTarget(context) == KARO_DRAW_TARGET_TXT) {
////    lineThickness = KARO_LINE_THICKNESS_1;
////  }
////
////  switch(lineThickness) {
////  case KARO_LINE_THICKNESS_DOTTED:
////  case KARO_LINE_THICKNESS_DASHED:
////  case KARO_LINE_THICKNESS_1:
////    arrowsize = 9;
////    break;
////  case KARO_LINE_THICKNESS_3:
////    arrowsize = 18;
////    break;
////  case KARO_LINE_THICKNESS_5:
////    arrowsize = 27;
////    break;
////  default:
////    arrowsize = 9;
////    break;
////  }
////
////  NABool drawarrows = NA_FALSE;
////  if(naLengthV2d(diff) != 0.) {
////    naNormalizeV2dS(diff);
////    if(edge->flags & KARO_EDGE_FLAG_ARROW_2_MASK) {
////      pos2.x = pos2.x - diff[0] * arrowsize * .8;
////      pos2.y = pos2.y - diff[1] * arrowsize * .8;
////    }
////    if(edge->flags & KARO_EDGE_FLAG_ARROW_1_MASK) {
////      pos1.x = pos1.x + diff[0] * arrowsize * .8;
////      pos1.y = pos1.y + diff[1] * arrowsize * .8;
////    }
////    drawarrows = NA_TRUE;
////  }
////
////  double zoom = karoGetOutputContextZoom(context);
//  karoSetOutputContextStrokeColorId(context, curve->color);
//  karoSetOutputContextFillColorId(context, curve->color);
//  
////  switch(lineThickness) {
////  case KARO_LINE_THICKNESS_DOTTED:
////    {
////      double dashlen = KARO_DOTTED_LINE_LEN;
////      NAVec2d size = {pos2.x - pos1.x, pos2.y - pos1.y};
////      if(size[0] != 0 || size[1] != 0) {
////        if(zoom < .5) {
////          karoSetOutputContextLineWidth(context, 1.);
////          karoDrawLine(context, pos1, pos2);
////        }else{
////          double len = naNormalizeV2dS(size);
////          int segment = 0;
////          karoSetOutputContextStrokeColorId(context, KARO_COLOR_TRANSPARENT);
////          karoSetOutputContextFillColorId(context, edge->color);
////          while((segment * dashlen) <= len) {
////            NAVec2d start = {pos1.x, pos1.y};
////            naMadV2dS(start, size, segment * dashlen);
////            karoDrawCircle(context, naMakePos(start[0], start[1]), 1., 0., 0.);
////            segment += 2;
////          }
////        }
////      }
////      break;
////    }
////  case KARO_LINE_THICKNESS_DASHED:
////    {
////      karoSetOutputContextLineWidth(context, 1.);
////      double dashlen = KARO_DASHED_LINE_LEN;
////      NAVec2d size = {pos2.x - pos1.x, pos2.y - pos1.y};
////      if(size[0] != 0 || size[1] != 0) {
////        double len = naNormalizeV2dS(size);
////        int segment = 0;
////        while((segment * dashlen) <= len) {
////          NAVec2d start = {pos1.x, pos1.y};
////          NAVec2d end = {pos1.x, pos1.y};
////          naMadV2dS(start, size, (segment + 0) * dashlen);
////          if(((segment + 1) * dashlen) > len) {
////            naFillV2d(end, pos2.x, pos2.y);
////          }else{
////            naMadV2dS(end, size, (segment + 1) * dashlen);
////          }
////          karoDrawLine(context, naMakePos(start[0], start[1]), naMakePos(end[0], end[1]));
////          segment += 2;
////        }
////      }
////      break;
////    }
////  case KARO_LINE_THICKNESS_1:
//    karoSetOutputContextLineWidth(context, 1.);
//    karoDrawHakaCubicBezier(context, curve->parameters);
//    
//    double t[6];
//    karoGetCurveExtreme(curve, t);
////    karoDrawHakaLine(context, karoGetCurvePosForT(curve, t[0]), karoGetCurvePosForT(curve, t[1]));
////    karoDrawHakaLine(context, karoGetCurvePosForT(curve, t[1]), karoGetCurvePosForT(curve, t[2]));
////    karoDrawHakaLine(context, karoGetCurvePosForT(curve, t[2]), karoGetCurvePosForT(curve, t[3]));
////    karoDrawHakaLine(context, karoGetCurvePosForT(curve, t[3]), karoGetCurvePosForT(curve, t[4]));
////    karoDrawHakaLine(context, karoGetCurvePosForT(curve, t[4]), karoGetCurvePosForT(curve, t[5]));
//
////    break;
////  case KARO_LINE_THICKNESS_3:
////    karoSetOutputContextLineWidth(context, 3.);
////    karoDrawLine(context, pos1, pos2);
////    break;
////  case KARO_LINE_THICKNESS_5:
////    karoSetOutputContextLineWidth(context, 5.);
////    karoDrawLine(context, pos1, pos2);
////    break;
////  default: break;
////  }
////
////  if(drawarrows) {
////
////    karoSetOutputContextLineWidth(context, 0.);
////    if((edge->flags & KARO_EDGE_FLAG_ARROW_1_MASK) == KARO_EDGE_FLAG_ARROW_1_OUT) {
////      NAVec2d anchor = {pos1.x + (arrowsize * .2) * naCos(ang), pos1.y + (arrowsize * .2) * naSin(ang)};
////      NAPos tip = naMakePos(anchor[0] - (arrowsize) * naCos(ang), anchor[1] - (arrowsize) * naSin(ang));
////      NAPos corner1 = naMakePos(anchor[0] + (arrowsize * .4) * naSin(ang), anchor[1] - (arrowsize * .4) * naCos(ang));
////      NAPos corner2 = naMakePos(anchor[0] - (arrowsize * .4) * naSin(ang), anchor[1] + (arrowsize * .4) * naCos(ang));
////      karoDrawTriangle(context, tip, corner1, corner2);
////    }else if((edge->flags & KARO_EDGE_FLAG_ARROW_1_MASK) == KARO_EDGE_FLAG_ARROW_1_IN) {
////      NAVec2d anchor = {pos1.x - (arrowsize * .8) * naCos(ang), pos1.y - (arrowsize * .8) * naSin(ang)};
////      NAPos tip = naMakePos(anchor[0] + (arrowsize) * naCos(ang), anchor[1] + (arrowsize) * naSin(ang));
////      NAPos corner1 = naMakePos(anchor[0] + (arrowsize * .4) * naSin(ang), anchor[1] - (arrowsize * .4) * naCos(ang));
////      NAPos corner2 = naMakePos(anchor[0] - (arrowsize * .4) * naSin(ang), anchor[1] + (arrowsize * .4) * naCos(ang));
////      karoDrawTriangle(context, tip, corner1, corner2);
////    }
////    if((edge->flags & KARO_EDGE_FLAG_ARROW_2_MASK) == KARO_EDGE_FLAG_ARROW_2_OUT) {
////      NAVec2d anchor = {pos2.x - (arrowsize * .2) * naCos(ang), pos2.y - (arrowsize * .2) * naSin(ang)};
////      NAPos tip = naMakePos(anchor[0] + (arrowsize) * naCos(ang), anchor[1] + (arrowsize) * naSin(ang));
////      NAPos corner1 = naMakePos(anchor[0] + (arrowsize * .4) * naSin(ang), anchor[1] - (arrowsize * .4) * naCos(ang));
////      NAPos corner2 = naMakePos(anchor[0] - (arrowsize * .4) * naSin(ang), anchor[1] + (arrowsize * .4) * naCos(ang));
////      karoDrawTriangle(context, tip, corner1, corner2);
////    }else if((edge->flags & KARO_EDGE_FLAG_ARROW_2_MASK) == KARO_EDGE_FLAG_ARROW_2_IN) {
////      NAVec2d anchor = {pos2.x + (arrowsize * .8) * naCos(ang), pos2.y + (arrowsize * .8) * naSin(ang)};
////      NAPos tip = naMakePos(anchor[0] - (arrowsize) * naCos(ang), anchor[1] - (arrowsize) * naSin(ang));
////      NAPos corner1 = naMakePos(anchor[0] + (arrowsize * .4) * naSin(ang), anchor[1] - (arrowsize * .4) * naCos(ang));
////      NAPos corner2 = naMakePos(anchor[0] - (arrowsize * .4) * naSin(ang), anchor[1] + (arrowsize * .4) * naCos(ang));
////      karoDrawTriangle(context, tip, corner1, corner2);
////    }
////  }
//}
//
//
//
//KARO_DEF void karoDrawCurveSurrounding(const KaroCurve* curve, KaroOutputContext* context) {
//  NA_UNUSED(curve);
//  NA_UNUSED(context);
////  NAPos pos1 = karoGetJoinAnchorPos(edge->p1);
////  NAPos pos2 = karoGetJoinAnchorPos(edge->p2);
////
////  double lineWidth;
////  switch(edge->thickness) {
////  case KARO_LINE_THICKNESS_DOTTED: lineWidth = 7.; break;
////  case KARO_LINE_THICKNESS_DASHED: lineWidth = 5.; break;
////  case KARO_LINE_THICKNESS_1: lineWidth = 5.; break;
////  case KARO_LINE_THICKNESS_3: lineWidth = 9.; break;
////  case KARO_LINE_THICKNESS_5: lineWidth = 11.; break;
////  default:
////    lineWidth = 1.;
////    #ifndef NDEBUG
////      karoError("karoDrawEdgeSurrounding", "Invalid edge thickness");
////    #endif
////  break;
////  }
////  
////  karoSetOutputContextLineWidth(context, lineWidth);
////  karoDrawHakaLine(context, pos1, pos2);
//}
//

int futureButtonInt;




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
