# Permuter setup (runs on the machine with the compiler)

Uses [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) with SNC under wibo.
Copy these scripts to the tools folder next to `snc/` and `wibo` (here D:\CCC\tools):

- `permsetup.sh` — clones the permuter, unpacks MIPS binutils (objdump/as) and installs the
  Python modules into the VM home; safe to run again.
- `perm_compile.sh` — the permuter's compile script: wraps the plain-C candidate in
  `extern "C" {}` and compiles it as C++ (`-O2 -Xc=cp`).
- `perm.sh DIR [args]` — assembles `DIR/target.s` into target.o and runs the permuter on DIR.

Make a DIR with `python3 tools/permprep.py FUNC candidate.cpp OUTDIR` (base.c, target.s,
settings.toml). Example: `bash perm.sh D:/CCC/perm/func_088E4048 --stop-on-zero -j4`.
Results land in `$HOME/w/run/FUNC/output-*`.
