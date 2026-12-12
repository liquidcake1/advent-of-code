#!/bin/bash

rustc -O "$1" && ./${1%.rs} "$2"
