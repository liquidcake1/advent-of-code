#!/bin/bash

exec <"$1"
read _ seed
read _ _ pass_start
read _ _ pass_len
init_len=${#seed}
# round n len = init_len + 1 + ... + n = init_len + n * (n + 1) / 2
# 0 = 0.5 * n^2 + 0.5 * n + init_len - idx
# n = -0.5 +- sqrt(0.25 - 4 * (init_len - idx) * 0.5)
# fix off by one: n = 0.5 +- sqrt(0.25 - 4 * (init_len - idx + 1) * 0.5)
recurse() {
	local inside_sqrt
	local pred 
	local start
	local offset
	((inside_sqrt = 1 - 4 * (init_len - $1 + 1) * 2 ))
	pred=$(echo "(sqrt($inside_sqrt) + 1) / 2" | bc)
	((start=init_len + pred * (pred - 1) / 2))
	((offset=$1-start))
	echo debug: $1 $pred $offset >&2
	echo $pred $((pred - offset))
}

off=100000000000000
for ((x=pass_start + off; x<pass_start + pass_len + off; x++)); do
	((iter_x=x))
	echo init: $x
	while (( iter_x > init_len )); do 
		read pred nx < <(recurse $iter_x)
		((iter_x=pred + nx))
		echo iter: $iter_x $pred $nx
	done
	ans=$ans${seed:iter_x-1:1}
done
echo $ans

#1 2 3 4 5|1|3 2|5 4 3|3 1 5 4|5 2 3 1 5
#                                    ^ iter 5
#				      char 5 + ?

i=1
while ((${#seed} < pass_start + pass_len)); do
	old_size=${#seed}
	seed="$seed$(echo ${seed:i-1:i} | grep -o . | tac | tr -d '\n')"
	((i++))
done
echo part 1: ${seed:pass_start-1:pass_len}
echo $((100000000000000+pass_start))
