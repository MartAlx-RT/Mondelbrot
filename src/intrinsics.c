#include "../start/mandelbrot.h"
#include <immintrin.h>

void draw(const long x_center, const long y_center, const float scale, Color *pixel)
{
	assert(pixel);

	const __m256 R_MAX = _mm256_set1_ps(5.0f);	// TODO create constant
	const __m256i CLR_MAX = _mm256_set1_epi32(0xff);
	const __m256i CMP_MASK = _mm256_set1_epi32(1);
	const __m256i CLR_MASK = _mm256_set1_epi32(0xff000000);
	const __m256 X_SCALE = _mm256_set1_ps(8*scale);
	const __m256 Y_SCALE = _mm256_set1_ps(scale);
	const __m256 X_START = _mm256_set_ps(	scale*(7 - x_center),
						scale*(6 - x_center),
						scale*(5 - x_center),
						scale*(4 - x_center),
						scale*(3 - x_center),
						scale*(2 - x_center),
						scale*(1 - x_center),
						scale*(0 - x_center));
	__m256 X0, X, X2;
	__m256 Y0, Y, Y2;
	__m256i CMP, CLR_CMP, CLR;

	Y0 = _mm256_set1_ps(scale*(-y_center));
	X0 = X = X2 = Y = Y2 = _mm256_set1_ps(0.0f);
	CMP = CLR_CMP = CLR = _mm256_set1_epi32(0);

	for(long y_int = 0; y_int < SCRN_H; y_int++)
	{
		X0 = X_START;

		for(long x_int = 0; x_int < SCRN_W; x_int+=8)
		{
			X = X0;
			Y = Y0;
			CLR = _mm256_setzero_si256();

			do
			{
				X2 = _mm256_mul_ps(X, X);
				Y2 = _mm256_mul_ps(Y, Y);

				Y = _mm256_mul_ps(X, Y);
				Y = _mm256_add_ps(Y, Y);
				Y = _mm256_add_ps(Y, Y0);	// Y = 2*X*Y + Y0

				X = _mm256_add_ps(X2, X0);
				X = _mm256_sub_ps(X, Y2);	// X = X2 + X0 - Y2

				X2 = _mm256_add_ps(X2, Y2);	// X2 = X2 + Y2
				CMP = (__m256i)_mm256_cmp_ps(X2, R_MAX, _CMP_LE_OS);
				//CMP = _mm256_and_si256(CMP, CMP_MASK);

				CLR_CMP = _mm256_cmpeq_epi32(CLR_MAX, CLR);
				//CLR_CMP = _mm256_and_si256(CLR_CMP, CMP_MASK); // TODO use sub (done)
				CMP = _mm256_sub_epi32(CLR_CMP, CMP);

				CLR = _mm256_add_epi32(CLR, CMP);
			}
			while(!_mm256_testz_si256(CMP, CMP));

			CLR_CMP = _mm256_slli_epi32(CLR, 12);
			CLR = _mm256_or_si256(CLR, CLR_CMP);
			CLR = _mm256_or_si256(CLR, CLR_MASK);

			_mm256_storeu_si256((__m256i *)pixel, CLR);
			pixel += 8;

			X0 = _mm256_add_ps(X0, X_SCALE);
		}

		Y0 = _mm256_add_ps(Y0, Y_SCALE);
	}
}

