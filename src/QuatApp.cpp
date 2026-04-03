//-----------------------------------------------------------------------------
// Copyright 2026, Jessa Gillespie, all rights reserved.
//----------------------------------------------------------------------------- 

#include "MathEngine.h"
#include "MathApp.h"

//----------------------------------------------------------------------------- 
// Mutates result to be a slerp between the source and target by the
// specified factor.
// For a factor of 0.0, result == source.
// For a factor of 1.0, result == target.
//----------------------------------------------------------------------------- 

namespace mathLib
{
	namespace
	{
		constexpr int kDp4 = 0xFF;
	}

	void QuatApp::Slerp(Quat& result, const Quat& source, const Quat& target, const float slerpFactor)
	{
		float dot = _mm_cvtss_f32(_mm_dp_ps(source._mq, target._mq, kDp4));
		//	float dot = source.dot(target);

		Quat q1;
		q1._mq = target._mq;
		//	Quat q1 = target;

		if (dot < 0.0f)
		{
			dot = -dot;
			q1._mq = _mm_xor_ps(q1._mq, _mm_set1_ps(-0.0f));
			//	q1[x] = -target.qx();
			//	q1[y] = -target.qy();
			//	q1[z] = -target.qz();
			//	q1[w] = -target.real();
		}

		if (dot > 0.9995f)
		{
			result._mq = _mm_add_ps(source._mq, _mm_mul_ps(_mm_sub_ps(q1._mq, source._mq), _mm_set1_ps(slerpFactor)));
			result.norm();
			//	result = source + slerpFactor * (q1 - source);
			//	result.norm();
			return;
		}

		const float phi = acosf(dot);
		const float sin_phi = sinf(phi);

		const float weight_src = sinf((1.0f - slerpFactor) * phi) / sin_phi;
		const float weight_tar = sinf(slerpFactor * phi) / sin_phi;

		result._mq = _mm_add_ps(
			_mm_mul_ps(source._mq, _mm_set1_ps(weight_src)),
			_mm_mul_ps(q1._mq, _mm_set1_ps(weight_tar)));
		//	result[x] = weight_src * source[x] + weight_tar * q1[x];
		//	result[y] = weight_src * source[y] + weight_tar * q1[y];
		//	result[z] = weight_src * source[z] + weight_tar * q1[z];
		//	result[w] = weight_src * source[w] + weight_tar * q1[w];
	}

	void QuatApp::SlerpArray(Quat* result, const Quat* source, const Quat* target, const float slerpFactor, const int numQuats)
	{
		for (int i = 0; i < numQuats; ++i)
		{
			Slerp(result[i], source[i], target[i], slerpFactor);
		}
	}
}

// ---  End of File ---------------
