#!/bin/bash

exec <"$1"
read _ seed
read _ _ pass_start
read _ _ pass_len
init_len=${#seed}

i=1
while ((${#seed} < pass_start + pass_len)); do
	old_size=${#seed}
	seed="$seed$(echo ${seed:i-1:i} | grep -o . | tac | tr -d '\n')"
	((i++))
done

echo part 1: ${seed:pass_start-1:pass_len}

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
	echo $pred $((pred - offset))
}
get() {
	local x=$1
	while (( x > init_len )); do 
		local pred
		local nx
		read pred nx < <(recurse $x)
		((x=pred + nx))
	done
	echo $x
}
solve() {
	local x
	local start=$1
	local len=$2
	local ans
	for ((x=start; x<start + len; x++)); do
		ans=$ans${seed:$(get $x)-1:1}
	done
	echo $ans
}
echo part 1 using part 2: $(solve $pass_start $pass_len)
off=100000000000000
echo part 2: $(solve $((pass_start + off)) $pass_len)
