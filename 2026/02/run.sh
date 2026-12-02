#!/bin/bash
"$1" "$2" > "$2".synacor && /home/liquidcake/src/synacore_challenge/vm${DEBUG+-debug} "$2".synacor < "$3"
echo
