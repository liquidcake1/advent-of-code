#!/bin/bash

gcc -g -Werror -Wpedantic -Wall "$1" -o sol && ./sol "$2"
