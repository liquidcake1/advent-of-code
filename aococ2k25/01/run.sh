#!/bin/bash
set -e
gcc -g "$1" -o "${1%.c}"
./"${1%.c}" "$2"
