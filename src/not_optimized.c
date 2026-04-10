#include "../start/mandelbrot.h"

#define SQ(x)		((x)*(x))

uint8_t calc_point(float X, float Y)
{
	uint8_t cnt = 0;
	float x = X, y = Y;
	float old_x = X, old_y = Y;

	while(SQ(x) + SQ(y) <= SQ(R_MAX) && cnt < CLR_MAX)
	{
		x = SQ(old_x) - SQ(old_y) + X;
		y = 2*old_x*old_y + Y;

		old_x = x;	old_y = y;
		cnt++;
	}

	return cnt;
}

void draw(const long x_center, const long y_center, const float scale, Color *pix)
{
	assert(pix);

	uint8_t cnt = 0;

	for(long y = 0; y < SCRN_H; y++)
	{
		for(long x = 0; x < SCRN_W; x++)
		{
			cnt = calc_point((x-x_center)*scale,
					(y-y_center)*scale);

			pix[y*SCRN_W + x] = (Color){.r = cnt, .g = cnt<<4, .b = cnt>>4, .a = 0xff};
		}
	}
}

