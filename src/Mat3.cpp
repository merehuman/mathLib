//-----------------------------------------------------------------------------
// Copyright 2026, Jessa Gillespie, all rights reserved.
//----------------------------------------------------------------------------- 

#include "MathEngine.h"

namespace mathLib
{
	namespace
	{
		constexpr int kDp3Mask = 0x77;
	}

	//----------------BIG 4--------------------
	Mat3::Mat3() :
		_v0(), _v1(), _v2(), _v3() {}
	// Mat3::Mat3() :
	//	_m0(0.0f), _m1(0.0f), _m2(0.0f), _m3(0.0f),
	//	_m4(0.0f), _m5(0.0f), _m6(0.0f), _m7(0.0f),
	//	_m8(0.0f), _m9(0.0f), _m10(0.0f), _m11(0.0f),
	//	_m12(0.0f), _m13(0.0f), _m14(0.0f), _m15(0.0f) {};

	Mat3::Mat3(const Mat3& inM) :
		_v0(inM._v0), _v1(inM._v1), _v2(inM._v2), _v3(inM._v3) {}
	// Mat3::Mat3(const Mat3& inM) :
	//	_m0(inM._m0), _m1(inM._m1), _m2(inM._m2), _m3(inM._m3),
	//	_m4(inM._m4), _m5(inM._m5), _m6(inM._m6), _m7(inM._m7),
	//	_m8(inM._m8), _m9(inM._m9), _m10(inM._m10), _m11(inM._m11),
	//	_m12(inM._m12), _m13(inM._m13), _m14(inM._m14), _m15(inM._m15) {};

	Mat3& Mat3::operator = (const Mat3& inM)
	{
		this->_v0._mv = inM._v0._mv;
		this->_v1._mv = inM._v1._mv;
		this->_v2._mv = inM._v2._mv;
		this->_v3._mv = inM._v3._mv;
		//	this->_m0 = inM._m0;
		//	this->_m1 = inM._m1;
		//	this->_m2 = inM._m2;
		//	this->_m3 = inM._m3;
		//	this->_m4 = inM._m4;
		//	this->_m5 = inM._m5;
		//	this->_m6 = inM._m6;
		//	this->_m7 = inM._m7;
		//	this->_m8 = inM._m8;
		//	this->_m9 = inM._m9;
		//	this->_m10 = inM._m10;
		//	this->_m11 = inM._m11;
		//	this->_m12 = inM._m12;
		//	this->_m13 = inM._m13;
		//	this->_m14 = inM._m14;
		//	this->_m15 = inM._m15;
		return *this;
	};

	Mat3::~Mat3() {};

	//----------------BIG 6------------------
	Mat3::Mat3(const Vec3& tV0, const Vec3& tV1, const Vec3& tV2) :
		_v0(), _v1(), _v2(), _v3()
	{
		this->_v0._mv = _mm_blend_ps(tV0._mv, _mm_setzero_ps(), 0x8);
		this->_v1._mv = _mm_blend_ps(tV1._mv, _mm_setzero_ps(), 0x8);
		this->_v2._mv = _mm_blend_ps(tV2._mv, _mm_setzero_ps(), 0x8);
		this->_v3._mv = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
		//	_m0(tV0.x()), _m1(tV0.y()), _m2(tV0.z()), _m3(0.0f),
		//	_m4(tV1.x()), _m5(tV1.y()), _m6(tV1.z()), _m7(0.0f),
		//	_m8(tV2.x()), _m9(tV2.y()), _m10(tV2.z()), _m11(0.0f),
		//	_m12(0.0f), _m13(0.0f), _m14(0.0f), _m15(1.0f) {}
	}

	Mat3::Mat3(const Mat4& m) :
		_v0(), _v1(), _v2(), _v3()
	{
		this->_v0._mv = _mm_blend_ps(m._v0._mv, _mm_setzero_ps(), 0x8);
		this->_v1._mv = _mm_blend_ps(m._v1._mv, _mm_setzero_ps(), 0x8);
		this->_v2._mv = _mm_blend_ps(m._v2._mv, _mm_setzero_ps(), 0x8);
		this->_v3._mv = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
		//	_m0(m._m0), _m1(m._m1), _m2(m._m2), _m3(0.0f),
		//	_m4(m._m4), _m5(m._m5), _m6(m._m6), _m7(0.0f),
		//	_m8(m._m8), _m9(m._m9), _m10(m._m10), _m11(0.0f),
		//	_m12(0.0f), _m13(0.0f), _m14(0.0f), _m15(1.0f) {}
	}

	Mat3::Mat3(const Identity_enum type) :
		_m0(0.0f), _m1(0.0f), _m2(0.0f), _m3(0.0f),
		_m4(0.0f), _m5(0.0f), _m6(0.0f), _m7(0.0f),
		_m8(0.0f), _m9(0.0f), _m10(0.0f), _m11(0.0f),
		_m12(0.0f), _m13(0.0f), _m14(0.0f), _m15(0.0f)
	{
		switch (type)
		{
		case Identity_enum::Identity:
			_m0 = 1.0f;
			_m1 = 0.0f;
			_m2 = 0.0f;
			_m3 = 0.0f;
			_m4 = 0.0f;
			_m5 = 1.0f;
			_m6 = 0.0f;
			_m8 = 0.0f;
			_m9 = 0.0f;
			_m10 = 1.0f;
			_m11 = 0.0f;
			_m12 = 0.0f;
			_m13 = 0.0f;
			_m14 = 0.0f;
			_m15 = 1.0f;

			break;
		default:
			assert(0);
			break;
		}
	}

	//-----------------GETTERS-----------------
	Vec3 Mat3::get(const Row3 row) const
	{
		if (row == Row3::i0)
		{
			return Vec3(_m0, _m1, _m2);
		}
		else if (row == Row3::i1)
		{
			return Vec3(_m4, _m5, _m6);
		}
		else if (row == Row3::i2)
		{
			return Vec3(_m8, _m9, _m10);
		}
		else
		{
			assert(0);
			return Vec3();
		}
	}

	//-----------------SETTERS-----------------
	void Mat3::set(const Mat3& mIn)
	{
		this->_v0._mv = mIn._v0._mv;
		this->_v1._mv = mIn._v1._mv;
		this->_v2._mv = mIn._v2._mv;
		this->_v3._mv = mIn._v3._mv;
		//	this->_m0 = mIn._m0;
		//	this->_m1 = mIn._m1;
		//	this->_m2 = mIn._m2;
		//	this->_m3 = mIn._m3;
		//	this->_m4 = mIn._m4;
		//	this->_m5 = mIn._m5;
		//	this->_m6 = mIn._m6;
		//	this->_m7 = mIn._m7;
		//	this->_m8 = mIn._m8;
		//	this->_m9 = mIn._m9;
		//	this->_m10 = mIn._m10;
		//	this->_m11 = mIn._m11;
		//	this->_m12 = mIn._m12;
		//	this->_m13 = mIn._m13;
		//	this->_m14 = mIn._m14;
		//	this->_m15 = mIn._m15;
	}

	void Mat3::set(const Identity_enum type)
	{
		switch (type)
		{
		case Identity_enum::Identity:
			_m0 = 1.0f;
			_m1 = 0.0f;
			_m2 = 0.0f;
			_m3 = 0.0f;
			_m4 = 0.0f;
			_m5 = 1.0f;
			_m6 = 0.0f;
			_m8 = 0.0f;
			_m9 = 0.0f;
			_m10 = 1.0f;
			_m11 = 0.0f;
			_m12 = 0.0f;
			_m13 = 0.0f;
			_m14 = 0.0f;
			_m15 = 1.0f;
			break;
		default:
			assert(0);
			break;
		}
	}

	void Mat3::set(const Row3 type, const Vec3& V)
	{
		if (type == Row3::i0)
		{
			_m0 = V.x();
			_m1 = V.y();
			_m2 = V.z();
		}
		else if (type == Row3::i1)
		{
			_m4 = V.x();
			_m5 = V.y();
			_m6 = V.z();
		}
		else if (type == Row3::i2)
		{
			_m8 = V.x();
			_m9 = V.y();
			_m10 = V.z();
		}
		else
		{
			assert(0);
		}
	}

	void Mat3::set(const Vec3& tV0, const Vec3& tV1, const Vec3& tV2)
	{
		this->_v0._mv = _mm_blend_ps(tV0._mv, _mm_setzero_ps(), 0x8);
		this->_v1._mv = _mm_blend_ps(tV1._mv, _mm_setzero_ps(), 0x8);
		this->_v2._mv = _mm_blend_ps(tV2._mv, _mm_setzero_ps(), 0x8);
		this->_v3._mv = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
		// _m0 = tV0.x(); _m1 = tV0.y(); _m2 = tV0.z(); _m3 = 0.0f;
		// _m4 = tV1.x(); _m5 = tV1.y(); _m6 = tV1.z(); _m7 = 0.0f;
		// _m8 = tV2.x(); _m9 = tV2.y(); _m10 = tV2.z(); _m11 = 0.0f;
		// _m12 = 0.0f; _m13 = 0.0f; _m14 = 0.0f; _m15 = 1.0f;
	}

	//-----------------BRACKET OPERATORS-----------------
	float& Mat3::operator[] (const m0_enum) { return this->_m0; }
	float& Mat3::operator[] (const m1_enum) { return this->_m1; }
	float& Mat3::operator[] (const m2_enum) { return this->_m2; }

	float& Mat3::operator[] (const m4_enum) { return this->_m4; }
	float& Mat3::operator[] (const m5_enum) { return this->_m5; }
	float& Mat3::operator[] (const m6_enum) { return this->_m6; }

	float& Mat3::operator[] (const m8_enum) { return this->_m8; }
	float& Mat3::operator[] (const m9_enum) { return this->_m9; }
	float& Mat3::operator[] (const m10_enum) { return this->_m10; }

	float Mat3::operator[] (const m0_enum) const { return this->_m0; }
	float Mat3::operator[] (const m1_enum) const { return this->_m1; }
	float Mat3::operator[] (const m2_enum) const { return this->_m2; }

	float Mat3::operator[] (const m4_enum) const { return this->_m4; }
	float Mat3::operator[] (const m5_enum) const { return this->_m5; }
	float Mat3::operator[] (const m6_enum) const { return this->_m6; }

	float Mat3::operator[] (const m8_enum) const { return this->_m8; }
	float Mat3::operator[] (const m9_enum) const { return this->_m9; }
	float Mat3::operator[] (const m10_enum) const { return this->_m10; }

	//-----------------ACCESSORS-----------------
	void Mat3::m0(const float val) { this->_m0 = val; }
	void Mat3::m1(const float val) { this->_m1 = val; }
	void Mat3::m2(const float val) { this->_m2 = val; }

	void Mat3::m4(const float val) { this->_m4 = val; }
	void Mat3::m5(const float val) { this->_m5 = val; }
	void Mat3::m6(const float val) { this->_m6 = val; }

	void Mat3::m8(const float val) { this->_m8 = val; }
	void Mat3::m9(const float val) { this->_m9 = val; }
	void Mat3::m10(const float val) { this->_m10 = val; }

	float Mat3::m0() const { return this->_m0; }
	float Mat3::m1() const { return this->_m1; }
	float Mat3::m2() const { return this->_m2; }

	float Mat3::m4() const { return this->_m4; }
	float Mat3::m5() const { return this->_m5; }
	float Mat3::m6() const { return this->_m6; }

	float Mat3::m8() const { return this->_m8; }
	float Mat3::m9() const { return this->_m9; }
	float Mat3::m10() const { return this->_m10; }

	//-----------------DETERMINANT-----------------
	float Mat3::det() const
	{
		//	return
		//		_m0 * (_m5 * _m10 - _m6 * _m9) -
		//		_m1 * (_m4 * _m10 - _m6 * _m8) +
		//		_m2 * (_m4 * _m9 - _m5 * _m8);

		const Vec3 r0(this->_m0, this->_m1, this->_m2);
		const Vec3 r1(this->_m4, this->_m5, this->_m6);
		const Vec3 r2(this->_m8, this->_m9, this->_m10);
		return r0.dot(r1.cross(r2));
	}

	//-----------------TRANSPOSE-----------------
	Mat3& Mat3::T(void)
	{
		//	float tmp = _m1;
		//	_m1 = _m4;
		//	_m4 = tmp;
		//
		//	tmp = _m2;
		//	_m2 = _m8;
		//	_m8 = tmp;
		//
		//	tmp = _m6;
		//	_m6 = _m9;
		//	_m9 = tmp;
		//
		//	return *this;

		//	Must build all three rows before any write: storing _v0 clobbers _m0.._m3.
		const __m128 t0 = _mm_set_ps(this->_m3, this->_m8, this->_m4, this->_m0);
		const __m128 t1 = _mm_set_ps(this->_m7, this->_m9, this->_m5, this->_m1);
		const __m128 t2 = _mm_set_ps(this->_m11, this->_m10, this->_m6, this->_m2);
		this->_v0._mv = t0;
		this->_v1._mv = t1;
		this->_v2._mv = t2;
		return *this;
	}

	Mat3 Mat3::getT(void) const
	{
		Mat3 tmp(*this);
		return tmp.T();
	}

	//-----------------INVERSE-----------------
	Mat3& Mat3::inv(void)
	{
		//	float det = this->det();
		//	assert(fabs(det) > MATH_TOLERANCE);
		//
		//	float invDet = 1.0f / det;
		//
		//	float tmp0 = _m5 * _m10 - _m6 * _m9;
		//	float tmp1 = -(_m4 * _m10 - _m6 * _m8);
		//	float tmp2 = _m4 * _m9 - _m5 * _m8;
		//
		//	float tmp4 = -(_m1 * _m10 - _m2 * _m9);
		//	float tmp5 = _m0 * _m10 - _m2 * _m8;
		//	float tmp6 = -(_m0 * _m9 - _m1 * _m8);
		//
		//	float tmp8 = _m1 * _m6 - _m2 * _m5;
		//	float tmp9 = -(_m0 * _m6 - _m2 * _m4);
		//	float tmp10 = _m0 * _m5 - _m1 * _m4;
		//
		//	_m0 = tmp0 * invDet;
		//	_m1 = tmp4 * invDet;
		//	_m2 = tmp8 * invDet;
		//
		//	_m4 = tmp1 * invDet;
		//	_m5 = tmp5 * invDet;
		//	_m6 = tmp9 * invDet;
		//
		//	_m8 = tmp2 * invDet;
		//	_m9 = tmp6 * invDet;
		//	_m10 = tmp10 * invDet;
		//
		//	return *this;

		const float o3 = this->_m3;
		const float o7 = this->_m7;
		const float o11 = this->_m11;

		const Vec3 r0(this->_m0, this->_m1, this->_m2);
		const Vec3 r1(this->_m4, this->_m5, this->_m6);
		const Vec3 r2(this->_m8, this->_m9, this->_m10);

		const Vec3 c0 = r1.cross(r2);
		const Vec3 c1 = r2.cross(r0);
		const Vec3 c2 = r0.cross(r1);

		const float det = r0.dot(c0);
		assert(fabs(det) > MATH_TOLERANCE);

		const float invDet = 1.0f / det;
		const __m128 invS = _mm_set_ps(1.0f, invDet, invDet, invDet);

		this->_v0._mv = _mm_mul_ps(_mm_set_ps(o3, c2.x(), c1.x(), c0.x()), invS);
		this->_v1._mv = _mm_mul_ps(_mm_set_ps(o7, c2.y(), c1.y(), c0.y()), invS);
		this->_v2._mv = _mm_mul_ps(_mm_set_ps(o11, c2.z(), c1.z(), c0.z()), invS);

		return *this;

	}

	Mat3 Mat3::getInv(void) const
	{
		Mat3 tmp(*this);
		return tmp.inv();
	}

	//-----------------COMPARISON-----------------
	bool Mat3::isEqual(const Mat3& inM, const float epsilon) const
	{
		bool isEqual = true;

		if (fabs(this->_m0 - inM._m0) > epsilon)
		{
			isEqual = false;
		}
		if (fabs(this->_m1 - inM._m1) > epsilon)
		{
			isEqual = false;
		}
		if (fabs(this->_m2 - inM._m2) > epsilon)
		{
			isEqual = false;
		}
		if (fabs(this->_m4 - inM._m4) > epsilon)
		{
			isEqual = false;
		}
		if (fabs(this->_m5 - inM._m5) > epsilon)
		{
			isEqual = false;
		}
		if (fabs(this->_m6 - inM._m6) > epsilon)
		{
			isEqual = false;
		}
		if (fabs(this->_m8 - inM._m8) > epsilon)
		{
			isEqual = false;
		}
		if (fabs(this->_m9 - inM._m9) > epsilon)
		{
			isEqual = false;
		}
		if (fabs(this->_m10 - inM._m10) > epsilon)
		{
			isEqual = false;
		}

		return isEqual;
	}

	bool Mat3::isIdentity(const float epsilon) const
	{
		bool isIdentity = true;

		if (fabs(this->_m0 - 1.0f) > epsilon)
		{
			isIdentity = false;
		}
		if (fabs(this->_m1) > epsilon)
		{
			isIdentity = false;
		}
		if (fabs(this->_m2) > epsilon)
		{
			isIdentity = false;
		}
		if (fabs(this->_m4) > epsilon)
		{
			isIdentity = false;
		}
		if (fabs(this->_m5 - 1.0f) > epsilon)
		{
			isIdentity = false;
		}
		if (fabs(this->_m6) > epsilon)
		{
			isIdentity = false;
		}
		if (fabs(this->_m8) > epsilon)
		{
			isIdentity = false;
		}
		if (fabs(this->_m9) > epsilon)
		{
			isIdentity = false;
		}
		if (fabs(this->_m10 - 1.0f) > epsilon)
		{
			isIdentity = false;
		}

		return isIdentity;
	}

	//-----------------ADD OPERATORS-----------------
	Mat3 Mat3::operator + (void) const
	{
		return *this;
	}

	Mat3 Mat3::operator + (const Mat3& A) const
	{
		//	return Mat3(
		//		Vec3(this->_m0 + A._m0, this->_m1 + A._m1, this->_m2 + A._m2),
		//		Vec3(this->_m4 + A._m4, this->_m5 + A._m5, this->_m6 + A._m6),
		//		Vec3(this->_m8 + A._m8, this->_m9 + A._m9, this->_m10 + A._m10));

		Mat3 r;
		const __m128 s0 = _mm_add_ps(
			_mm_set_ps(0.0f, this->_m2, this->_m1, this->_m0),
			_mm_set_ps(0.0f, A._m2, A._m1, A._m0));
		const __m128 s1 = _mm_add_ps(
			_mm_set_ps(0.0f, this->_m6, this->_m5, this->_m4),
			_mm_set_ps(0.0f, A._m6, A._m5, A._m4));
		const __m128 s2 = _mm_add_ps(
			_mm_set_ps(0.0f, this->_m10, this->_m9, this->_m8),
			_mm_set_ps(0.0f, A._m10, A._m9, A._m8));
		r._v0._mv = _mm_blend_ps(s0, _mm_setzero_ps(), 0x8);
		r._v1._mv = _mm_blend_ps(s1, _mm_setzero_ps(), 0x8);
		r._v2._mv = _mm_blend_ps(s2, _mm_setzero_ps(), 0x8);
		r._v3._mv = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
		return r;
	}

	Mat3& Mat3::operator += (const Mat3& A)
	{
		const __m128 s0 = _mm_add_ps(
			_mm_set_ps(0.0f, this->_m2, this->_m1, this->_m0),
			_mm_set_ps(0.0f, A._m2, A._m1, A._m0));
		const __m128 s1 = _mm_add_ps(
			_mm_set_ps(0.0f, this->_m6, this->_m5, this->_m4),
			_mm_set_ps(0.0f, A._m6, A._m5, A._m4));
		const __m128 s2 = _mm_add_ps(
			_mm_set_ps(0.0f, this->_m10, this->_m9, this->_m8),
			_mm_set_ps(0.0f, A._m10, A._m9, A._m8));
		_mm_store_ps(&this->_m0, s0);
		_mm_store_ps(&this->_m4, s1);
		_mm_store_ps(&this->_m8, s2);
		//	this->_m0 += A._m0;
		//	this->_m1 += A._m1;
		//	this->_m2 += A._m2;
		//	this->_m4 += A._m4;
		//	this->_m5 += A._m5;
		//	this->_m6 += A._m6;
		//	this->_m8 += A._m8;
		//	this->_m9 += A._m9;
		//	this->_m10 += A._m10;
		return *this;
	}

	//-----------------SUBTRACT OPERATORS-----------------
	Mat3 Mat3::operator - (void) const
	{
		const __m128 z = _mm_setzero_ps();
		const __m128 n0 = _mm_sub_ps(z, _mm_set_ps(0.0f, this->_m2, this->_m1, this->_m0));
		const __m128 n1 = _mm_sub_ps(z, _mm_set_ps(0.0f, this->_m6, this->_m5, this->_m4));
		const __m128 n2 = _mm_sub_ps(z, _mm_set_ps(0.0f, this->_m10, this->_m9, this->_m8));
		Mat3 r;
		_mm_store_ps(&r._m0, n0);
		_mm_store_ps(&r._m4, n1);
		_mm_store_ps(&r._m8, n2);
		r._v3._mv = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
		//	return Mat3(
		//		Vec3(-this->_m0, -this->_m1, -this->_m2),
		//		Vec3(-this->_m4, -this->_m5, -this->_m6),
		//		Vec3(-this->_m8, -this->_m9, -this->_m10));
		return r;
	}

	Mat3 Mat3::operator - (const Mat3& A) const
	{
		//	return Mat3(
		//		Vec3(this->_m0 - A._m0, this->_m1 - A._m1, this->_m2 - A._m2),
		//		Vec3(this->_m4 - A._m4, this->_m5 - A._m5, this->_m6 - A._m6),
		//		Vec3(this->_m8 - A._m8, this->_m9 - A._m9, this->_m10 - A._m10));

		Mat3 r;
		const __m128 s0 = _mm_sub_ps(
			_mm_set_ps(0.0f, this->_m2, this->_m1, this->_m0),
			_mm_set_ps(0.0f, A._m2, A._m1, A._m0));
		const __m128 s1 = _mm_sub_ps(
			_mm_set_ps(0.0f, this->_m6, this->_m5, this->_m4),
			_mm_set_ps(0.0f, A._m6, A._m5, A._m4));
		const __m128 s2 = _mm_sub_ps(
			_mm_set_ps(0.0f, this->_m10, this->_m9, this->_m8),
			_mm_set_ps(0.0f, A._m10, A._m9, A._m8));
		r._v0._mv = _mm_blend_ps(s0, _mm_setzero_ps(), 0x8);
		r._v1._mv = _mm_blend_ps(s1, _mm_setzero_ps(), 0x8);
		r._v2._mv = _mm_blend_ps(s2, _mm_setzero_ps(), 0x8);
		r._v3._mv = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
		return r;
	}

	Mat3& Mat3::operator -= (const Mat3& A)
	{
		const __m128 s0 = _mm_sub_ps(
			_mm_set_ps(0.0f, this->_m2, this->_m1, this->_m0),
			_mm_set_ps(0.0f, A._m2, A._m1, A._m0));
		const __m128 s1 = _mm_sub_ps(
			_mm_set_ps(0.0f, this->_m6, this->_m5, this->_m4),
			_mm_set_ps(0.0f, A._m6, A._m5, A._m4));
		const __m128 s2 = _mm_sub_ps(
			_mm_set_ps(0.0f, this->_m10, this->_m9, this->_m8),
			_mm_set_ps(0.0f, A._m10, A._m9, A._m8));
		_mm_store_ps(&this->_m0, s0);
		_mm_store_ps(&this->_m4, s1);
		_mm_store_ps(&this->_m8, s2);
		//	this->_m0 -= A._m0;
		//	this->_m1 -= A._m1;
		//	this->_m2 -= A._m2;
		//	this->_m4 -= A._m4;
		//	this->_m5 -= A._m5;
		//	this->_m6 -= A._m6;
		//	this->_m8 -= A._m8;
		//	this->_m9 -= A._m9;
		//	this->_m10 -= A._m10;
		return *this;
	}

	//-----------------SCALE OPERATORS-----------------
	Mat3 Mat3::operator * (const float s) const
	{
		const __m128 sv = _mm_set1_ps(s);
		const __m128 p0 = _mm_mul_ps(_mm_set_ps(0.0f, this->_m2, this->_m1, this->_m0), sv);
		const __m128 p1 = _mm_mul_ps(_mm_set_ps(0.0f, this->_m6, this->_m5, this->_m4), sv);
		const __m128 p2 = _mm_mul_ps(_mm_set_ps(0.0f, this->_m10, this->_m9, this->_m8), sv);
		Mat3 r;
		_mm_store_ps(&r._m0, p0);
		_mm_store_ps(&r._m4, p1);
		_mm_store_ps(&r._m8, p2);
		r._v3._mv = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
		//	return Mat3(
		//		Vec3(this->_m0 * s, this->_m1 * s, this->_m2 * s),
		//		Vec3(this->_m4 * s, this->_m5 * s, this->_m6 * s),
		//		Vec3(this->_m8 * s, this->_m9 * s, this->_m10 * s));
		return r;
	}

	Mat3 operator *(const float scale, const Mat3& A)
	{
		return A * scale;
	}


	Mat3& Mat3::operator *= (const float s)
	{
		const __m128 sv = _mm_set1_ps(s);
		const __m128 p0 = _mm_mul_ps(_mm_set_ps(0.0f, this->_m2, this->_m1, this->_m0), sv);
		const __m128 p1 = _mm_mul_ps(_mm_set_ps(0.0f, this->_m6, this->_m5, this->_m4), sv);
		const __m128 p2 = _mm_mul_ps(_mm_set_ps(0.0f, this->_m10, this->_m9, this->_m8), sv);
		_mm_store_ps(&this->_m0, p0);
		_mm_store_ps(&this->_m4, p1);
		_mm_store_ps(&this->_m8, p2);
		//	this->_m0 *= s;
		//	this->_m1 *= s;
		//	this->_m2 *= s;
		//	this->_m4 *= s;
		//	this->_m5 *= s;
		//	this->_m6 *= s;
		//	this->_m8 *= s;
		//	this->_m9 *= s;
		//	this->_m10 *= s;
		return *this;
	}

	//-----------------MATRIX MULTIPLICATION-----------------
	Mat3 Mat3::operator * (const Mat3& A) const
	{
		const __m128 r0 = _mm_set_ps(0.0f, this->_m2, this->_m1, this->_m0);
		const __m128 r1 = _mm_set_ps(0.0f, this->_m6, this->_m5, this->_m4);
		const __m128 r2 = _mm_set_ps(0.0f, this->_m10, this->_m9, this->_m8);
		const __m128 c0 = _mm_set_ps(0.0f, A._m8, A._m4, A._m0);
		const __m128 c1 = _mm_set_ps(0.0f, A._m9, A._m5, A._m1);
		const __m128 c2 = _mm_set_ps(0.0f, A._m10, A._m6, A._m2);

		const float o00 = _mm_cvtss_f32(_mm_dp_ps(r0, c0, kDp3Mask));
		const float o01 = _mm_cvtss_f32(_mm_dp_ps(r0, c1, kDp3Mask));
		const float o02 = _mm_cvtss_f32(_mm_dp_ps(r0, c2, kDp3Mask));
		const float o10 = _mm_cvtss_f32(_mm_dp_ps(r1, c0, kDp3Mask));
		const float o11 = _mm_cvtss_f32(_mm_dp_ps(r1, c1, kDp3Mask));
		const float o12 = _mm_cvtss_f32(_mm_dp_ps(r1, c2, kDp3Mask));
		const float o20 = _mm_cvtss_f32(_mm_dp_ps(r2, c0, kDp3Mask));
		const float o21 = _mm_cvtss_f32(_mm_dp_ps(r2, c1, kDp3Mask));
		const float o22 = _mm_cvtss_f32(_mm_dp_ps(r2, c2, kDp3Mask));

		//	return Mat3(
		//		Vec3(
		//			this->_m0 * A._m0 + this->_m1 * A._m4 + this->_m2 * A._m8,
		//			this->_m0 * A._m1 + this->_m1 * A._m5 + this->_m2 * A._m9,
		//			this->_m0 * A._m2 + this->_m1 * A._m6 + this->_m2 * A._m10),
		//		Vec3(
		//			this->_m4 * A._m0 + this->_m5 * A._m4 + this->_m6 * A._m8,
		//			this->_m4 * A._m1 + this->_m5 * A._m5 + this->_m6 * A._m9,
		//			this->_m4 * A._m2 + this->_m5 * A._m6 + this->_m6 * A._m10),
		//		Vec3(
		//			this->_m8 * A._m0 + this->_m9 * A._m4 + this->_m10 * A._m8,
		//			this->_m8 * A._m1 + this->_m9 * A._m5 + this->_m10 * A._m9,
		//			this->_m8 * A._m2 + this->_m9 * A._m6 + this->_m10 * A._m10));
		return Mat3(Vec3(o00, o01, o02), Vec3(o10, o11, o12), Vec3(o20, o21, o22));
	}

	Mat3& Mat3::operator *= (const Mat3& A)
	{
		//	Mat3 tmp(*this);
		//	*this = tmp * A;
		*this = *this * A;
		return *this;
	}

	//-----------------PRINTING-----------------
	void Mat3::Print(const char* pName) const
	{
		Trace::out("%s: \n", pName);
		Trace::out("| %f %f %f |\n", this->_m0, this->_m1, this->_m2);
		Trace::out("| %f %f %f |\n", this->_m4, this->_m5, this->_m6);
		Trace::out("| %f %f %f |\n", this->_m8, this->_m9, this->_m10);
		Trace::out("\n");
	}


}

// ---  End of File ---
