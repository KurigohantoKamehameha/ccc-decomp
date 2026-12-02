# Permuter on a Linux PC (native, no WSL)

1. Get SNC (`pspsnc.exe` and its files; decompme/compilers `psp/snc`) and wibo
   (github.com/decompals/wibo releases). Point the scripts at them:
   `export CCC_SNC=~/ccc-tools/snc CCC_WIBO=~/ccc-tools/wibo`
2. `bash setup.sh` (clones decomp-permuter into ~/ccc-perm, makes a venv, finds or unpacks
   MIPS binutils, test-compiles with SNC). It prints `setup OK`.
3. Unpack the jobs bundle (made here with `permbundle.py`) and run
   `bash run_all.sh ~/ccc-jobs 6 900` (6 permuters at once, 15 minutes per function,
   smallest diff first). Use about one permuter per physical core.
4. `bash collect.sh ~/ccc-jobs` copies every match to `~/ccc-jobs/results/` and writes the
   best score per function. Hand that folder back to be checked and saved into src/.

Jobs whose draft uses C++ features are not included (the permuter parses plain C);
compile.sh still builds every candidate as .cpp, which is what the game's matches need.
