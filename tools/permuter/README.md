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

## permrun.py (driver with stall detection and verification)

`python3 tools/permuter/permrun.py run JOBS [-n N] [--max-start 5] [--stall 600] [--limit 3600] [--acc DIR]`
runs every job in JOBS/index.txt whose function is not matched yet and whose draft starts at most
`--max-start` instructions off, N at a time (default: all cores but one, `nice -n 10`). It continues from the
best output of earlier runs, passes `--best-only --quiet` to the permuter, stops a job when its best score
has not improved for `--stall` seconds, and runs every zero through tools/bt.py. A zero that only holds with
branch targets ignored (the permuter's default) is retried once with `--no-ignore-branch-targets`. Verified
matches go to `--acc` with a matches.tsv, ready for tools/collect.py. State is kept in JOBS/permrun.json;
`--again` retries jobs that stalled before. Write a number to JOBS/permrun.n to change the number of
parallel jobs while it runs.

`python3 tools/permuter/permrun.py add NEAR_MISSES.c JOBS` makes jobs from a tools/bt.py batch file (first
variant of each section; C++-only sources are skipped because the permuter parses C).

Jobs use `linux/compile_fast.sh`: no helper processes, a fixed tmpfs folder per job, wibo writing the object
straight to the permuter's path. 14 ms per compile instead of 24 ms with the old script.
