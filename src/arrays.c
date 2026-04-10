#include "../start/mandelbrot.h"

#define SQ(x)		((x)*(x))

#define CALC_X(i)				\
	if(CMP[i])				\
		X[i] = X2[i] - Y2[i] + X0[i]

#define CALC_Y(i)				\
	if(CMP[i])				\
		Y[i] = X[i]*Y[i] + X[i]*Y[i] + y0

#define SET_CMP(i)	\
	if(X2[i] + Y2[i] > SQ(R_MAX) || N[i] == CLR_MAX)	\
		CMP[i] = 0;					\
	else	CMP[i] = 1

#define REP8i	for(uint64_t i=0; i<8; i++)

void draw(const long x_center, const long y_center, const float scale, Color *pixel)
{
	assert(pixel);

	uint32_t N[8]={}, CMP[8]={};
	float X0[8]={}, X[8]={}, X2[8]={}, Y[8]={}, Y2[8]={}, y0 = 0;

	for(long y_int = 0; y_int < SCRN_H; y_int++)
	{
		y0 = scale*(y_int-y_center);
		for(long i=0; i<8; i++)
			X[i] = X0[i] = scale*(i - x_center);

		for(long x_int = 0; x_int < SCRN_W; x_int+=8)
		{
			REP8i	N[i] = 0;
			REP8i	CMP[i] = 1;

			do
			{
				REP8i	X2[i] = SQ(X[i]);
				REP8i	Y2[i] = SQ(Y[i]);

				REP8i	CALC_Y(i);
				REP8i	CALC_X(i);

				REP8i	SET_CMP(i);

				REP8i	N[i] += CMP[i];
			}
			while(	CMP[0] ||
				CMP[1] ||
				CMP[2] ||
				CMP[3] ||
				CMP[4] ||
				CMP[5] ||
				CMP[6] ||
				CMP[7]	);

			REP8i	pixel[y_int*SCRN_W + x_int + i] = (Color){.a = 0xff, .r = N[i], .g = N[i]<<4, .b = N[i]>>4};

			REP8i	X[i] = X0[i] = X0[i] + 8*scale;
			REP8i	Y[i] = y0;
		}
	}
}

