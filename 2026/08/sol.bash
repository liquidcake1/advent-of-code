#!/bin/bash

exec <"$1"
read _ seed
read _ _ pass_start
read _ _ pass_len

i=1
while ((${#seed} < pass_start + pass_len)); do
	seed="$seed$(echo ${seed:i-1:i} | grep -o . | tac | tr -d '\n')"
	echo $seed ${#seed}
	((i++))
done
echo part 1: ${seed:pass_start-1:pass_len}
