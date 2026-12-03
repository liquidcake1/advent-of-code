rsync -r Project.toml input sample-* vm2:aoc-2026-03/
rsync -r sol/. vm2:aoc-2026-03/compiler
ssh vm2 bash -c "$(printf "%q" 'cd aoc-2026-03 && rm -rf cel && ../celes/celes-bootstrap/build/celes-bootstrap build && echo Built. && cd cel && gcc -g $(find . -name "*.c" ) -o test && ./test')"
