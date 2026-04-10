#ifndef MANDELBROT_H
#define MANDELBROT_H

#include <emmintrin.h>
#include <string.h>
#include <x86intrin.h>
#include <immintrin.h>
#include <raylib.h>
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#include <malloc.h>
#include <stdio.h>

#define MIN(x, y)	((x<y)? (x):(y))

static const uint64_t CPU_CLK = 4800000000;	// cpu clock
static const uint64_t N_CYCLES = 1e2;		// number of cycles in each test
static const uint64_t N_TESTS = 10;		// number of tests

static const long SCRN_W = 1280;		// window width
static const long SCRN_H = 720;			// window height
static const long CLR_MAX = 0xff;
static const long MOVE_STEP = 10;
static const float SCALE_STEP = 0.9f;
static const float R_MAX = 2.0f;
static const float SCALE_MIN = 1e-8;
static const float SCALE_MAX = 1e-2;

void init(Texture2D *txr, Color *pixel[]);
void deinit(Texture2D txr, Color *pixel);
uint8_t calc_point(float X, float Y);
void draw(const long x_center, const long y_center, const float scale, Color *pixel);
void kbd_move(long *x_center, long *y_center, float *scale);

#endif /* MANDELBROT_H */
