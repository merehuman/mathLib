//-----------------------------------------------------------------------------
// Copyright 2026, Jessa Gillespie, all rights reserved.
//----------------------------------------------------------------------------- 

#include "MathEngine.h"

namespace mathLib
{
	namespace
	{
		constexpr int kDp4 = 0xFF;
		constexpr int kDp3 = 0x77;
	}

	Trans::Trans()
	{
		this->_m0 = 1.0f;
		this->_m5 = 1.0f;
		this->_m10 = 1.0f;
		this->_m12 = 0.0f;
		this->_m13 = 0.0f;
		this->_m14 = 0.0f;
		this->_m15 = 1.0f;

		this->privSetTransHint();
	};

	Trans::Trans(const float tx, const float ty, const float tz)
	{
		this->_m0 = 1.0f;
		this->_m5 = 1.0f;
		this->_m10 = 1.0f;
		this->_m12 = tx;
		this->_m13 = ty;
		this->_m14 = tz;
		this->_m15 = 1.0f;

		this->privSetTransHint();
	}
	Trans::Trans(const Vec3& vTrans)
	{
		this->_m0 = 1.0f;
		this->_m5 = 1.0f;
		this->_m10 = 1.0f;
		this->_m12 = vTrans.x();
		this->_m13 = vTrans.y();
		this->_m14 = vTrans.z();
		this->_m15 = 1.0f;

		this->privSetTransHint();
	}

	// Set 
	void Trans::set(const float tx, const float ty, const float tz)
	{
		this->_m12 = tx;
		this->_m13 = ty;
		this->_m14 = tz;

		this->privSetTransHint();
	}
	void Trans::set(const Vec3& vTrans)
	{
		this->_m12 = vTrans.x();
		this->_m13 = vTrans.y();
		this->_m14 = vTrans.z();

		this->privSetTransHint();
	}

	//MULTIPLY OVERLOADS
	//	Scalar reference for full 4x4 row-major multiply C = this * A (matches Mat4.cpp):
	//	C._m0  = this->_m0 * A._m0 + this->_m1 * A._m4 + this->_m2 * A._m8 + this->_m3 * A._m12;
	//	C._m1  = this->_m0 * A._m1 + this->_m1 * A._m5 + this->_m2 * A._m9 + this->_m3 * A._m13;
	//	C._m2  = this->_m0 * A._m2 + this->_m1 * A._m6 + this->_m2 * A._m10 + this->_m3 * A._m14;
	//	C._m3  = this->_m0 * A._m3 + this->_m1 * A._m7 + this->_m2 * A._m11 + this->_m3 * A._m15;
	//	C._m4  = this->_m4 * A._m0 + this->_m5 * A._m4 + this->_m6 * A._m8 + this->_m7 * A._m12;
	//	C._m5  = this->_m4 * A._m1 + this->_m5 * A._m5 + this->_m6 * A._m9 + this->_m7 * A._m13;
	//	C._m6  = this->_m4 * A._m2 + this->_m5 * A._m6 + this->_m6 * A._m10 + this->_m7 * A._m14;
	//	C._m7  = this->_m4 * A._m3 + this->_m5 * A._m7 + this->_m6 * A._m11 + this->_m7 * A._m15;
	//	C._m8  = this->_m8 * A._m0 + this->_m9 * A._m4 + this->_m10 * A._m8 + this->_m11 * A._m12;
	//	C._m9  = this->_m8 * A._m1 + this->_m9 * A._m5 + this->_m10 * A._m9 + this->_m11 * A._m13;
	//	C._m10 = this->_m8 * A._m2 + this->_m9 * A._m6 + this->_m10 * A._m10 + this->_m11 * A._m14;
	//	C._m11 = this->_m8 * A._m3 + this->_m9 * A._m7 + this->_m10 * A._m11 + this->_m11 * A._m15;
	//	C._m12 = this->_m12 * A._m0 + this->_m13 * A._m4 + this->_m14 * A._m8 + this->_m15 * A._m12;
	//	C._m13 = this->_m12 * A._m1 + this->_m13 * A._m5 + this->_m14 * A._m9 + this->_m15 * A._m13;
	//	C._m14 = this->_m12 * A._m2 + this->_m13 * A._m6 + this->_m14 * A._m10 + this->_m15 * A._m14;
	//	C._m15 = this->_m12 * A._m3 + this->_m13 * A._m7 + this->_m14 * A._m11 + this->_m15 * A._m15;

	Mat4 Trans::operator * (const Mat4& A) const
	{
		Hint hint = this->privGetHint();
		Hint hintA = A.privGetHint();

		Mat4 temp(A);

		const __m128 t = _mm_set_ps(1.0f, this->_m14, this->_m13, this->_m12);
		const __m128 c0 = _mm_set_ps(A._m12, A._m8, A._m4, A._m0);
		const __m128 c1 = _mm_set_ps(A._m13, A._m9, A._m5, A._m1);
		const __m128 c2 = _mm_set_ps(A._m14, A._m10, A._m6, A._m2);
		const __m128 c3 = _mm_set_ps(A._m15, A._m11, A._m7, A._m3);

		temp._m12 = _mm_cvtss_f32(_mm_dp_ps(t, c0, kDp4));
		temp._m13 = _mm_cvtss_f32(_mm_dp_ps(t, c1, kDp4));
		temp._m14 = _mm_cvtss_f32(_mm_dp_ps(t, c2, kDp4));
		temp._m15 = _mm_cvtss_f32(_mm_dp_ps(t, c3, kDp4));
		//	Mat4 temp(A);
		//	temp._m0 = A._m0;
		//	temp._m1 = A._m1;
		//	... rows 0-2 unchanged ...
		//	temp._m12 = A._m0 * this->_m12 + A._m4 * this->_m13 + A._m8 * this->_m14 + A._m12;
		//	temp._m13 = A._m1 * this->_m12 + A._m5 * this->_m13 + A._m9 * this->_m14 + A._m13;
		//	temp._m14 = A._m2 * this->_m12 + A._m6 * this->_m13 + A._m10 * this->_m14 + A._m14;
		//	temp._m15 = A._m3 * this->_m12 + A._m7 * this->_m13 + A._m11 * this->_m14 + A._m15;

		temp.privSetNewHint(hint, hintA);

		return temp;
	}

	Mat4 Trans::operator * (const Quat& q) const
	{
		Hint hint = this->privGetHint();
		Hint hintA = Hint::Rot;

		//	Rotation: Mat4(const Quat&) path (xx/yy/zz, xy, xz, yz, wx, wy, wz).
		Mat4 temp(q);

		//	Last row of T*R: t dot each column of R (SIMD dp_ps on xyz).
		const __m128 t = _mm_set_ps(0.0f, this->_m14, this->_m13, this->_m12);
		const __m128 col0 = _mm_set_ps(0.0f, temp._m8, temp._m4, temp._m0);
		const __m128 col1 = _mm_set_ps(0.0f, temp._m9, temp._m5, temp._m1);
		const __m128 col2 = _mm_set_ps(0.0f, temp._m10, temp._m6, temp._m2);
		temp._m12 = _mm_cvtss_f32(_mm_dp_ps(t, col0, kDp3));
		temp._m13 = _mm_cvtss_f32(_mm_dp_ps(t, col1, kDp3));
		temp._m14 = _mm_cvtss_f32(_mm_dp_ps(t, col2, kDp3));
		//	temp._m12 = this->_m12 * temp._m0 + this->_m13 * temp._m4 + this->_m14 * temp._m8;
		//	temp._m13 = this->_m12 * temp._m1 + this->_m13 * temp._m5 + this->_m14 * temp._m9;
		//	temp._m14 = this->_m12 * temp._m2 + this->_m13 * temp._m6 + this->_m14 * temp._m10;
		//	temp._m15 unchanged (1.0f from Mat4(q))

		temp.privSetNewHint(hint, hintA);

		return temp;
	}


	Mat4 Trans::operator * (const Scale& A) const
	{
		Hint hint = this->privGetHint();
		Hint hintA = A.privGetHint();

		Mat4 temp;

		const __m128 diag = _mm_set_ps(1.0f, A._m10, A._m5, A._m0);
		temp._v0._mv = _mm_mul_ps(this->_v0._mv, diag);
		temp._v1._mv = _mm_mul_ps(this->_v1._mv, diag);
		temp._v2._mv = _mm_mul_ps(this->_v2._mv, diag);
		temp._v3._mv = _mm_mul_ps(this->_v3._mv, diag);
		//	temp._m0 = this->_m0 * A._m0;
		//	temp._m1 = this->_m1 * A._m5;
		//	temp._m2 = this->_m2 * A._m10;
		//	... rows 1-3 similarly ...

		temp.privSetNewHint(hint, hintA);

		return temp;
	}
	Mat4 Trans::operator * (const Rot& A) const
	{
		Hint hint = this->privGetHint();
		Hint hintA = A.privGetHint();

		Mat4 temp;

		const __m128 c0 = _mm_set_ps(A._m12, A._m8, A._m4, A._m0);
		const __m128 c1 = _mm_set_ps(A._m13, A._m9, A._m5, A._m1);
		const __m128 c2 = _mm_set_ps(A._m14, A._m10, A._m6, A._m2);
		const __m128 c3 = _mm_set_ps(A._m15, A._m11, A._m7, A._m3);

		const float r00 = _mm_cvtss_f32(_mm_dp_ps(this->_v0._mv, c0, kDp4));
		const float r01 = _mm_cvtss_f32(_mm_dp_ps(this->_v0._mv, c1, kDp4));
		const float r02 = _mm_cvtss_f32(_mm_dp_ps(this->_v0._mv, c2, kDp4));
		const float r03 = _mm_cvtss_f32(_mm_dp_ps(this->_v0._mv, c3, kDp4));
		temp._v0._mv = _mm_set_ps(r03, r02, r01, r00);

		const float r10 = _mm_cvtss_f32(_mm_dp_ps(this->_v1._mv, c0, kDp4));
		const float r11 = _mm_cvtss_f32(_mm_dp_ps(this->_v1._mv, c1, kDp4));
		const float r12 = _mm_cvtss_f32(_mm_dp_ps(this->_v1._mv, c2, kDp4));
		const float r13 = _mm_cvtss_f32(_mm_dp_ps(this->_v1._mv, c3, kDp4));
		temp._v1._mv = _mm_set_ps(r13, r12, r11, r10);

		const float r20 = _mm_cvtss_f32(_mm_dp_ps(this->_v2._mv, c0, kDp4));
		const float r21 = _mm_cvtss_f32(_mm_dp_ps(this->_v2._mv, c1, kDp4));
		const float r22 = _mm_cvtss_f32(_mm_dp_ps(this->_v2._mv, c2, kDp4));
		const float r23 = _mm_cvtss_f32(_mm_dp_ps(this->_v2._mv, c3, kDp4));
		temp._v2._mv = _mm_set_ps(r23, r22, r21, r20);

		const float r30 = _mm_cvtss_f32(_mm_dp_ps(this->_v3._mv, c0, kDp4));
		const float r31 = _mm_cvtss_f32(_mm_dp_ps(this->_v3._mv, c1, kDp4));
		const float r32 = _mm_cvtss_f32(_mm_dp_ps(this->_v3._mv, c2, kDp4));
		const float r33 = _mm_cvtss_f32(_mm_dp_ps(this->_v3._mv, c3, kDp4));
		temp._v3._mv = _mm_set_ps(r33, r32, r31, r30);
		//	scalar row*column multiply (16 accumulators)

		temp.privSetNewHint(hint, hintA);

		return temp;
	}
	Trans Trans::operator * (const Trans& A) const
	{
		Trans temp(*this);

		//	T_left * T_right: upper 3x3 is identity, so translation composes by addition.
		const __m128 pa = _mm_set_ps(0.0f, this->_m14, this->_m13, this->_m12);
		const __m128 pb = _mm_set_ps(0.0f, A._m14, A._m13, A._m12);
		const __m128 ps = _mm_add_ps(pa, pb);
		alignas(16) float tr[4];
		_mm_store_ps(tr, ps);
		temp._m12 = tr[0];
		temp._m13 = tr[1];
		temp._m14 = tr[2];
		//	Do not write tr[3]: w stays 1.0f from copy (add in w would be 0+0).
		//	temp._m12 = this->_m12 + A._m12;
		//	temp._m13 = this->_m13 + A._m13;
		//	temp._m14 = this->_m14 + A._m14;

		return temp;
	}
	Trans& Trans::operator *= (const Trans& A)
	{
		*this = *this * A;

		this->privSetTransHint();

		return *this;
	}



}

// ---  End of File ---
