# Permuter on a Linux PC (native, no WSL)

## Quick start (long unattended run)

1. Tools, once: `bash get_tools.sh /path/to/ProDGforPSPv1_4_1.exe`
   (needs 7z and curl). It unpacks SNC from the ProDG installer into `~/ccc-tools/snc` and
   downloads wibo into `~/ccc-tools/wibo`.
2. Unpack the job bundle (made with `permbundle.py`, e.g. `ccc-jobs.tar.gz`) into `~/ccc-jobs`.
3. Start: `nohup bash run_long.sh ~/ccc-jobs > ~/ccc-run.log 2>&1 &`
   It runs `setup.sh` (decomp-permuter, venv, MIPS binutils), then rounds of 10 min, 30 min,
   1 h, 2 h and 4 h per function, each round only on the functions still unsolved, using all
   cores but one (second argument changes that). `tail -f ~/ccc-run.log` shows the rounds.
   Safe to stop and start again: solved functions are skipped.
4. Hand back `~/ccc-jobs/results/` (zip it): every match and the best score per function.
   Matches are checked against the original binary before they go into src/.

## By hand

1. `export CCC_SNC=~/ccc-tools/snc CCC_WIBO=~/ccc-tools/wibo` then `bash setup.sh`
   (prints `setup OK`).
2. `bash run_all.sh ~/ccc-jobs 6 900` (6 permuters at once, 15 minutes per function,
   smallest diff first).
3. `bash collect.sh ~/ccc-jobs` copies every match to `~/ccc-jobs/results/`.

Jobs whose draft uses C++ classes are not included (the permuter parses plain C);
compile.sh builds each candidate with the flags in its flags.txt (`CPP` means a .cpp file).
