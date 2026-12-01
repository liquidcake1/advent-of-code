# Plan: Use regex.
# * sort, by apply regexp until stable (or 63 times??)
SORT_RES=()
for i in {0..8}; do
	SORT_RES+=("\<\\(\\([^:]*\\)[$((i+1))-9][^:]*\\):\\(\\2[0-$i][^:]*\\):")
done
echo "${SORT_RES[@]}"
(tr '\n' ':' < "$1"; echo ) > tmp
count=0
while true; do
	count=$((count+1))
	sha256sum tmp > tmp.sum
	for SORT_RE in "${SORT_RES[@]}"; do
		sed -i "s/$SORT_RE/\\3:\\1:/g" tmp
	done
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
cat tmp
# * repeatedly eliminate first on each line, delete blanks until 3 lines
while true; do
	sed -i 's/\<[0-9]*:/:/g' tmp
	sed -i 's/ \?::*/:/g' tmp
	cat tmp
	if grep -q '^:[^:]*:[^:]*:[^:]*:$' tmp; then
		break
	fi
done
sed -i 's/\<[0-9]* //g;s/^:\|:$//g;y/:/*/' tmp
< tmp bc
