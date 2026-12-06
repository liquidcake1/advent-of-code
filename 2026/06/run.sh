#!/bin/bash
sed 's/%INPUT%/'$2'/g' "$1" > tmp.psql
psql -f tmp.psql
