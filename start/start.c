#include "mandelbrot.h"
#include <stdint.h>
#include <stdio.h>
#include <sys/types.h>
#include <time.h>
#include <string.h>

void test_fps(void);
void do_graphics(short need_fps);

int main(int argc, char *argv[])
{
	short need_graphics = 0, need_fps = 0;

	if(argc == 1)	need_graphics = 1;
	else if(argc == 2)
	{
		if(!strcmp(argv[1], "--test-fps"))
			need_graphics = 0;
		else if(!strcmp(argv[1], "--show-fps"))
			need_graphics = need_fps = 1;
	}
	else
		return fprintf(stderr, "usage:\t%s [--test-fps | --show-fps]\n", argv[0]);

	if(need_graphics)	do_graphics(need_fps);
	else			test_fps();

	return 0;
}



void do_graphics(short need_fps)
{
	long x_center = SCRN_W/2, y_center = SCRN_H/2;
	float scale = 2/(float)MIN(SCRN_W, SCRN_H);
	Texture2D txr = {};
	Color *pixel = NULL;
	init(&txr, &pixel);

	uint64_t i = 0;
	clock_t t = clock();
	while(!WindowShouldClose())
	{
		draw(x_center, y_center, scale, pixel);
		UpdateTexture(txr, pixel);

		BeginDrawing();
			ClearBackground(RAYWHITE);
			DrawTexture(txr, 0, 0, WHITE);
		EndDrawing();

		kbd_move(&x_center, &y_center, &scale);

		if(need_fps && ++i % N_CYCLES == 0)
		{
			t = clock() - t;
			fprintf(stderr, "fps = %.2f\n", (double)N_CYCLES*CLOCKS_PER_SEC/t);
			t = clock();
		}
	}

	deinit(txr, pixel);
}

void test_fps(void)
{
	Color *pixel = (Color *)calloc(SCRN_H*SCRN_W, sizeof(Color));
	assert(pixel);

	volatile float scale = 2/(float)MIN(SCRN_W, SCRN_H);

	fprintf(stderr, "TEST,FPS\n");

	clock_t t = clock();
	for(volatile uint64_t i=0; i<N_TESTS; i++)
	{
		for(volatile uint64_t cycle=0; cycle<N_CYCLES; cycle++)
			draw(SCRN_W/2, SCRN_H/2, scale, pixel);

		t = clock() - t;
		fprintf(stderr, "%lu,%.2f\n", i+1, (double)N_CYCLES*CLOCKS_PER_SEC/t);
		t = clock();
	}

	fprintf(stderr, "\nFINISHED!\n");
}

void init(Texture2D *txr, Color *pixel[])
{
	assert(pixel);
	assert(txr);

	InitWindow(SCRN_W, SCRN_H, "Mandelbrot");
	ClearBackground(RAYWHITE);

	*pixel = (Color *)calloc(SCRN_H*SCRN_W, sizeof(Color));
	assert(*pixel);

	Image img =
	{
	    .data = *pixel,
	    .width = SCRN_W,
	    .height = SCRN_H,
	    .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8,
	    .mipmaps = 1
	};

	*txr = LoadTextureFromImage(img);
}

void deinit(Texture2D txr, Color *pixel)
{
	UnloadTexture(txr);
	CloseWindow();

	free(pixel);
}

void kbd_move(long *x_center, long *y_center, float *scale)
{
	assert(x_center); assert(y_center); assert(scale);

	if(IsKeyDown(KEY_UP))		*y_center += MOVE_STEP;
	if(IsKeyDown(KEY_DOWN))		*y_center -= MOVE_STEP;
	if(IsKeyDown(KEY_RIGHT))	*x_center -= MOVE_STEP;
	if(IsKeyDown(KEY_LEFT))		*x_center += MOVE_STEP;
	if(IsKeyDown(KEY_I) && *scale > SCALE_MIN)
	{
		*x_center = *x_center * (1/SCALE_STEP) - (1/SCALE_STEP-1) * SCRN_W/2;
		*y_center = *y_center * (1/SCALE_STEP) - (1/SCALE_STEP-1) * SCRN_H/2;

		*scale *= SCALE_STEP;
	}
	if(IsKeyDown(KEY_D) && *scale < SCALE_MAX)
	{
		*x_center = *x_center * SCALE_STEP - (SCALE_STEP-1) * SCRN_W/2;
		*y_center = *y_center * SCALE_STEP - (SCALE_STEP-1) * SCRN_H/2;

		*scale *= 1/SCALE_STEP;
	}
}

