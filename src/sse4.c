#include "../start/mandelbrot.h"
#include <immintrin.h>

void draw(const long x_center, const long y_center, const float scale, Color *pixel)
{
	assert(pixel);

	const __m128 R_MAX = _mm_set1_ps(5.0f);	// TODO create constant
	const __m128i CLR_MAX = _mm_set1_epi32(0xff);
	const __m128i CMP_MASK = _mm_set1_epi32(1);
	const __m128i CLR_MASK = _mm_set1_epi32(0xff000000);
	const __m128 X_SCALE = _mm_set1_ps(4*scale);
	const __m128 Y_SCALE = _mm_set1_ps(scale);
	const __m128 X_START = _mm_set_ps(	scale*(3 - x_center),
						scale*(2 - x_center),
						scale*(1 - x_center),
						scale*(0 - x_center));
	__m128 X0, X, X2;
	__m128 Y0, Y, Y2;
	__m128i CMP, CLR_CMP, CLR;

	Y0 = _mm_set1_ps(scale*(-y_center));
	X0 = X = X2 = Y = Y2 = _mm_set1_ps(0.0f);
	CMP = CLR_CMP = CLR = _mm_set1_epi32(0);

	for(long y_int = 0; y_int < SCRN_H; y_int++)
	{
		X0 = X_START;

		for(long x_int = 0; x_int < SCRN_W; x_int+=4)
		{
			X = X0;
			Y = Y0;
			CLR = _mm_setzero_si128();

			do
			{
				X2 = _mm_mul_ps(X, X);
				Y2 = _mm_mul_ps(Y, Y);

				Y = _mm_mul_ps(X, Y);
				Y = _mm_add_ps(Y, Y);
				Y = _mm_add_ps(Y, Y0);	// Y = 2*X*Y + Y0

				X = _mm_add_ps(X2, X0);
				X = _mm_sub_ps(X, Y2);	// X = X2 + X0 - Y2

				X2 = _mm_add_ps(X2, Y2);	// X2 = X2 + Y2
				CMP = (__m128i)_mm_cmp_ps(X2, R_MAX, _CMP_LE_OS);
				//CMP = _mm_and_si128(CMP, CMP_MASK);

				CLR_CMP = _mm_cmpeq_epi32(CLR_MAX, CLR);
				//CLR_CMP = _mm_and_si128(CLR_CMP, CMP_MASK); // TODO use sub (done)
				CMP = _mm_sub_epi32(CLR_CMP, CMP);

				CLR = _mm_add_epi32(CLR, CMP);
			}
			while(!_mm_testz_si128(CMP, CMP));

			CLR_CMP = _mm_slli_epi32(CLR, 12);
			CLR = _mm_or_si128(CLR, CLR_CMP);
			CLR = _mm_or_si128(CLR, CLR_MASK);

			_mm_storeu_si128((__m128i *)pixel, CLR);
			pixel += 4;

			X0 = _mm_add_ps(X0, X_SCALE);
		}

		Y0 = _mm_add_ps(Y0, Y_SCALE);
	}
}

