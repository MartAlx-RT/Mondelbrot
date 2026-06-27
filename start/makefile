CC = clang
CFLAGS = -Wall -Wextra -lraylib -march=native 
AVXFLAGS = -mavx2
SSEFLAGS = -msse -msse2 -msse3 -mssse3 -msse4 -msse4.1 -msse4.2

OLVL ?= 3
PROG ?= avx2

all:	not_optimized arrays avx2 sse4

build:
	$(CC) ../src/$(PROG).c start.c -o $(PROG) $(CFLAGS) -O$(OLVL)

not_optimized:	PROG = not_optimized
not_optimized:	build

arrays:	PROG = arrays
arrays:	build

avx2:	PROG = avx2
avx2:	CFLAGS += $(AVXFLAGS)
avx2:	build

sse4:	PROG = sse4
sse4:	CFLAGS += $(SSEFLAGS)
sse4:	build
