#!/bin/bash

gcc -g -O3 -Werror -Wpedantic -Wall "$1" -o sol && ./sol "$2"
