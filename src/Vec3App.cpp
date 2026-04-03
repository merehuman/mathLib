//-----------------------------------------------------------------------------
// Copyright 2026, Jessa Gillespie, all rights reserved.
//----------------------------------------------------------------------------- 

#include "MathEngine.h"
#include "MathApp.h"

//----------------------------------------------------------------------------- 
//  LERP - linear interpolation
// 
//  This function returns a point on a line segment given in parametric form. 
//  Where the inputs are point A (starting point), point B (ending point) of  
//  the line segment and the parametric variable t.  If t is in the range of  
//  ranging from t=0.0 to 1.0, this function returns a point on the line      
//  segment. If t=0.0 this function returns point A, if t=1.0 this returns    
//  point B.  Values of t<0.0 return points on the infinite line defined      
//  before point A. Values of t>1.0 returns points on the infinite line       
//  defined after point B.                                                    
// 
//  inputs:
// 		a - point A
// 		b - point B
// 		t - parametric t
// 
//  @return Vector (point) linearly interpolated based on parametric t
// 
//  Example:
// 
//      Vect   v1(1.0f, 2.0f, 3.0f);   // create v1=[1,2,3,1]
//      Vect   v2(-5.0f, 2.0f, 7.0f);  // create v2=[-5,2,7,1]
//      Vect   out;                    // create out vector
// 
//      out =	lineParametric (v1, v2, 0.4f );  // t = 0.4f
// 
//----------------------------------------------------------------------------- 

namespace mathLib
{
	namespace
	{
		// SIMD/Vect_LERP_SIMD.cpp: a + (b - a) * t ; w lane cleared for Vec3.
		inline __m128 Vec3_lerp_mv(const __m128& a, const __m128& b, const float t)
		{
			const __m128 tV = _mm_set1_ps(t);
			const __m128 sum = _mm_add_ps(a, _mm_mul_ps(_mm_sub_ps(b, a), tV));
			return _mm_blend_ps(sum, _mm_setzero_ps(), 0x8);
		}
	}

	void Vec3App::Lerp(Vec3& out, const Vec3& a, const Vec3& b, const float t)
	{
		out._mv = Vec3_lerp_mv(a._mv, b._mv, t);
		//	out = a + (b - a) * t;
	}

	void Vec3App::LerpArray(Vec3* out, const Vec3* a, const Vec3* b, const float t, const int numVects)
	{
		for (int i = 0; i < numVects; i++)
		{
			Lerp(out[i], a[i], b[i], t);
		}
	}
}

// ---  End of File ---------------
