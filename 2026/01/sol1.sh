# Plan: Use regex.
# * sort, by apply regexp until stable (or 63 times??)
SORT_RES=()
for i in {0..8}; do
	echo "s/\<\\(\\([^:]*\\)[$((i+1))-9][^:]*\\):\\(\\2[0-$i][^:]*\\):/\\3:\\1:/g"
done > tmp.sed
echo "${SORT_RES[@]}"
(tr '\n' ':' < "$1"; echo ) > tmp
count=0
while true; do
	count=$((count+1))
	sha256sum tmp > tmp.sum
	sed -i -f tmp.sed tmp
	if sha256sum --check tmp.sum --status; then
		break
	fi
	echo "$count"
done
# * switch "XX:XX" -> "XX XX"
cat tmp
sed -i 's/\<\([^: ]*\):\1/\1 \1/g' tmp
cat tmp
sed -i 's/\<\([^: ]*\):\1/\1 \1/g' tmp
cat tmp
sed -i 's/^/:/' tmp
cp tmp tmp2
# * repeatedly eliminate first on each line, delete blanks until 3 lines
while true; do
	sed -i 's/\<[0-9]*:/:/g' tmp
	sed -i 's/ \?::*/:/g' tmp
	if grep -q '^:[^:]*:[^:]*:[^:]*:$' tmp; then
		echo -n Part 1:\ 
		sed 's/\<[0-9]* //g;s/^:\|:$//g;y/:/*/' < tmp | bc
		break
	fi
done
mv tmp2 tmp
cat tmp
while true; do
	sed -i 's/:\<[0-9]* /:/g' tmp
	if sed 's/:/::/g' tmp | grep -q ':[0-9][0-9]*:.*:[0-9][0-9]*:.*:[0-9][0-9]*:'; then
		echo -n Part 2:\ 
		sed 's/:/::/g' tmp | grep -o ':[0-9][0-9]*:' | tr -d : | tr '\n' '*' | sed 's/\*$/\n/' | bc
		break
	fi
done
