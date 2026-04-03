//-----------------------------------------------------------------------------
// Copyright 2026, Jessa Gillespie, all rights reserved.
//----------------------------------------------------------------------------- 

#include "MathEngine.h"

namespace mathLib
{
	namespace
	{
		constexpr int kDp4 = 0xFF;
	}

	Scale::Scale()
	{
		this->_m0 = 1.0f;
		this->_m5 = 1.0f;
		this->_m10 = 1.0f;
		this->_m15 = 1.0f;

		this->privSetScaleHint();
	}

	Scale::Scale(const float sx, const float sy, const float sz)
	{
		this->_m0 = sx;
		this->_m5 = sy;
		this->_m10 = sz;
		this->_m15 = 1.0f;

		this->privSetScaleHint();
	}
	Scale::Scale(const Vec3& vScale)
	{
		this->_m0 = vScale.x();
		this->_m5 = vScale.y();
		this->_m10 = vScale.z();
		this->_m15 = 1.0f;

		this->privSetScaleHint();
	}


	void Scale::set(const float sx, const float sy, const float sz)
	{
		this->_m0 = sx;
		this->_m5 = sy;
		this->_m10 = sz;
		this->_m15 = 1.0f;

		this->privSetScaleHint();
	}
	void Scale::set(const Vec3& vScale)
	{
		this->_m0 = vScale.x();
		this->_m5 = vScale.y();
		this->_m10 = vScale.z();
		this->_m15 = 1.0f;

		this->privSetScaleHint();
	}

	//MULTIPLY OVERLOADS
	Mat4 Scale::operator * (const Mat4& A) const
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
		//	scalar 4x4 multiply (16 dot products)

		temp.privSetNewHint(hint, hintA);

		return temp;
	}

	Mat4 Scale::operator * (const Quat& q) const
	{
		Hint hint = this->privGetHint();
		Hint hintA = Hint::Rot;

		//	Rotation from Mat4(const Quat&); scale rows: (S * R) row i = s_i * R row i (same idea as Scale * Rot).
		Mat4 temp(q);

		const __m128 s0 = _mm_set1_ps(this->_m0);
		const __m128 s1 = _mm_set1_ps(this->_m5);
		const __m128 s2 = _mm_set1_ps(this->_m10);
		temp._v0._mv = _mm_mul_ps(temp._v0._mv, s0);
		temp._v1._mv = _mm_mul_ps(temp._v1._mv, s1);
		temp._v2._mv = _mm_mul_ps(temp._v2._mv, s2);
		//	Mat4 temp;
		//	temp._m0 = this->_m0 * (1.0f - 2.0f * q.qy() * q.qy() - 2.0f * q.qz() * q.qz());
		//	temp._m1 = this->_m0 * (2.0f * q.qx() * q.qy() + 2.0f * q.real() * q.qz());
		//	temp._m2 = this->_m0 * (2.0f * q.qx() * q.qz() - 2.0f * q.real () * q.qy());
		//	temp._m3 = 0.0f;
		//	temp._m4 = this->_m5 * (2.0f * q.qx() * q.qy() - 2.0f * q.real() * q.qz());
		//	temp._m5 = this->_m5 * (1.0f - 2.0f * q.qx() * q.qx() - 2.0f * q.qz() * q.qz());
		//	temp._m6 = this->_m5 * (2.0f * q.qy() * q.qz() + 2.0f * q.real() * q.qx());
		//	temp._m7 = 0.0f;
		//	temp._m8 = this->_m10 * (2.0f * q.qx() * q.qz() + 2.0f * q.real() * q.qy());
		//	temp._m9 = this->_m10 * (2.0f * q.qy() * q.qz() - 2.0f * q.real() * q.qx());
		//	temp._m10 = this->_m10 * (1.0f - 2.0f * q.qx() * q.qx() - 2.0f * q.qy() * q.qy());
		//	temp._m11 = 0.0f;
		//	temp._m12 = 0.0f;
		//	temp._m13 = 0.0f;
		//	temp._m14 = 0.0f;
		//	temp._m15 = 1.0f;

		temp.privSetNewHint(hint, hintA);

		return temp;
	}


	Scale Scale::operator * (const Scale& A) const
	{
		Scale temp(*this);
		temp *= A;
		return temp;
	}
	Scale& Scale::operator *= (const Scale& A)
	{
		const __m128 cur = _mm_set_ps(1.0f, this->_m10, this->_m5, this->_m0);
		const __m128 oth = _mm_set_ps(1.0f, A._m10, A._m5, A._m0);
		const __m128 r   = _mm_mul_ps(cur, oth);
	
		alignas(16) float d[4];
		_mm_store_ps(d, r);
	
		this->_m0  = d[0];
		this->_m5  = d[1];
		this->_m10 = d[2];
		this->_m15 = d[3];
	
		this->privSetScaleHint();
		return *this;
		//	this->_m0 *= A._m0;
		//	this->_m5 *= A._m5;
		//	this->_m10 *= A._m10;
	}

	Mat4 Scale::operator * (const Rot& A) const
	{
		Hint hint = this->privGetHint();
		Hint hintA = A.privGetHint();

		Mat4 tmp;

		const __m128 s0 = _mm_set1_ps(this->_m0);
		const __m128 s1 = _mm_set1_ps(this->_m5);
		const __m128 s2 = _mm_set1_ps(this->_m10);
		tmp._v0._mv = _mm_mul_ps(A._v0._mv, s0);
		tmp._v1._mv = _mm_mul_ps(A._v1._mv, s1);
		tmp._v2._mv = _mm_mul_ps(A._v2._mv, s2);
		tmp._v3._mv = A._v3._mv;
		//	tmp._m0 = this->_m0 * A._m0;
		//	... scalar row scaling ...

		tmp.privSetNewHint(hint, hintA);

		return tmp;
	}
	Mat4 Scale::operator * (const Trans& A) const
	{
		Hint hint = this->privGetHint();
		Hint hintA = A.privGetHint();

		Mat4 temp;

		temp._v0._mv = this->_v0._mv;
		temp._v1._mv = this->_v1._mv;
		temp._v2._mv = this->_v2._mv;
		//	S * T: upper 3x3 is diag(sx,sy,sz); last row is T's last row 
		temp._v3._mv = A._v3._mv;
		//	temp._m12 = this->_m12 + A._m12;
		//	temp._m13 = this->_m13 + A._m13;
		//	temp._m14 = this->_m14 + A._m14;
		//	temp._m15 = this->_m15;

		temp.privSetNewHint(hint, hintA);

		return temp;
	}

}

// ---  End of File ---
