# Matched sources

The game code has one folder per system (`actor`, `battle`, `menu`, ...) and one file per module, with its functions in address order.
A function that only matches alone has a file of its own next to the module. `symbols/folders.tsv` says what belongs where.

`libc`, `libgcc`, `gu`, `libs` and `cri` are libraries, one function per file. `vfpu` has the functions that use the vector unit.

The compiler and flags that reproduce each function byte for byte are listed in `symbols/matches.tsv`.
