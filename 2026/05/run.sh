rsync -r "$@" vm2:
# apt install nix libunwind-dev libbacktrace-dev
# Don't know how stable the nix paths are (some files even have multiple copies in there...), but this works.
ssh -t vm2 bash -c "$(printf "%q" 'rm -f foo.c; nix run --extra-experimental-features nix-command --extra-experimental-features flakes github:kast-lang/kast -- compile --target c --output foo.c '$1' > out 2>&1 ; if ! [ -s foo.c ]; then cat out; false; else gcc -g foo.c -I/nix/store/5mhbbdra538g6sadj3d5pbslcakyjns2-c-runtime/include/  -L/nix/store/019rxbcy02x38chml4dc4awibdg10fnc-Kast-c-runtime/lib -lkast -lunwind -lbacktrace -o foo && ./foo '$2'; fi')"
