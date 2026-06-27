#!/bin/bash

#progs=(not_optimized arrays intrinsics)
progs=(not_optimized arrays sse4)
#olvls=(0 1 2 3)
olvls=(1 2 3)

rm fps.csv cputemp.csv -i

echo 'Testing started...'
for p in ${progs[@]}
do
	echo -e "\ncurrent program is '$p':"
	for o in ${olvls[@]}
	do
		make $p OLVL=$o CC=gcc
		echo 'Testing started (gcc)...'
		./$p --test-fps 2>>fps.csv
		echo 'done. Writing temperature...'
		python cputemp.py >>cputemp.csv
		echo 'done.'

		make $p OLVL=$o CC=clang
		echo 'Testing started (clang)...'
		./$p --test-fps 2>>fps.csv
		echo 'done. Writing temperature...'
		python cputemp.py >>cputemp.csv
		echo 'done. Testing continues'
	done
done
echo 'Testing finished'
