#!/bin/bash
set -o pipefail
set -o errexit
sed '
    s/#.*//g
    s/\<r0\>/32768,/g
    s/\<r1\>/32769,/g
    s/\<r2\>/32770,/g
    s/\<r3\>/32771,/g
    s/\<r4\>/32772,/g
    s/\<r5\>/32773,/g
    s/\<r6\>/32774,/g
    s/\<r7\>/32775,/g
    s/\<halt\>/0,/g
    s/\<set\>/1,/g
    s/\<push\>/2,/g
    s/\<pop\>/3,/g
    s/\<eq\>/4,/g
    s/\<gt\>/5,/g
    s/\<jmp\>/6,/g
    s/\<jt\>/7,/g
    s/\<jf\>/8,/g
    s/\<add\>/9,/g
    s/\<mult\>/10,/g
    s/\<mod\>/11,/g
    s/\<and\>/12,/g
    s/\<or\>/13,/g
    s/\<not\>/14,/g
    s/\<rmem\>/15,/g
    s/\<wmem\>/16,/g
    s/\<call\>/17,/g
    s/\<ret\>/18,/g
    s/\<out\>/19,/g
    s/\<in\>/20,/g
    s/\<noop\>/21,/g
    ' "$1" | tr ',' '\n' | tr -d ' \t' | grep . | (cat; echo -n 0) > tmp
<tmp tail +2 | grep -n . | grep -o '^[0-9]*:.*:' | tr : ' ' > labels
while read n label; do
	sed -i "s/<$label>/$n/" tmp
done < labels
<tmp sed 's/.*://' | python3 -c 'import struct, sys;
for x in [x for y in sys.stdin for x in y.split(",")]: sys.stdout.buffer.write(struct.pack("<H", int(x)))'
