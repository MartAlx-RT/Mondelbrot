CC ?= gcc
CFLAGS ?= -Wall -Wextra -lraylib -mavx2 -march=native
OLVL ?= 3
PROG ?= intrinsics

all:	not_optimized arrays intrinsics

build:
	$(CC) ../src/$(PROG).c start.c -o $(PROG) $(CFLAGS) -O$(OLVL)

not_optimized:	PROG = not_optimized
not_optimized:	build

arrays:	PROG = arrays
arrays:	build

intrinsics:	PROG = intrinsics
intrinsics:	build
