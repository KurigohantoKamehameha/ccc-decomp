# Setup and tools

## Setup

You need Python 3, `mips-linux-gnu` binutils and your own decrypted Japanese EBOOT
(in PPSSPP: *Developer tools -> Dump decrypted EBOOT.BIN on game boot*).

```
pip install "splat64[mips]" rabbitizer
mkdir bin && cp <your NPJH50505_EBOOT.BIN> bin/jp_dump.bin   # sha1 ea74f1ccea0b42c416930a92781ad42ae6603a99
sh tools/split.sh                                # relocate and split into asm/ (about 30 s)
python3 tools/build.py --eboot build/EBOOT.BIN   # assemble, link, compare; prints OK
```

This rebuilds the EBOOT from the split assembly. It does not compile the C sources: the matching tools below do that, and
they also need the compilers. Copy `tools/sncenv.example.sh`, fill in your paths and point `CCC_SNCENV` at the copy.

## Compilers

None of these are distributed here.

| Code | Compiler | Flags |
|---|---|---|
| Game code | SN Systems SNC 1.2.7503.0 (`pspsnc.exe`, run with [wibo](https://github.com/decompals/wibo)) | `-O2` as C, `-O2` as C++, or `-O2 -Xc=cp` (older C++ dialect) |
| CRI middleware | Sony psp-gcc 1.3.1 / 1.7.1 (GCC 3.3.3), or the open GCC 3.3.3 build in `tools/gcc33` | `-O2 -G0` |
| libc, libm, libgu and other SDK code | SNC or GCC, per library (see [NOTES.md](NOTES.md)) | |

`symbols/matches.tsv` records the address, compiler and flags of every matched function; a file with several functions has one line for each.

## Folders

| Path | Contents |
|---|---|
| `src/` | Matched sources. Game code has one folder per system (`actor`, `battle`, `menu`, ...) and one file per module, its functions in address order; a function that only matches alone has its own file next to it. Libraries are in `cri`, `libc`, `libgcc`, `gu` and `libs`, functions using the vector unit in `vfpu` |
| `include/game/` | Shared headers. Unknown fields keep their offset as name (`f324`) until they are identified |
| `symbols/` | Names, merged function tails, module evidence and `matches.tsv` |
| `ccc.yaml` | [splat](https://github.com/ethteck/splat) configuration of the game module |
| `tools/`, `docs/` | Tools and documentation |

## Building and checking

| Tool | Use |
|---|---|
| `split.sh`, `relocate.py`, `fix_asm.py` | Split the EBOOT into assembly |
| `build.py` | Assemble, link and compare with the original |
| `verify_changed.py` | Recompile the changed sources and everything that includes a changed header, and compare code, jump tables and constants; `--since REF` for more commits, `--all` for all game code |
| `verify_src.py` | Recompile the sources with one set of flags |
| `adopt_decls.py game/X_funcs.h --base game/X.h` | Replaces the prototypes declared inside sources by a shared function header, adjusts definitions and casts, and writes only exact matches |
| `name_constants.py game/X.h PATTERN` | Replace numbers by the names in a header of `#define`s, only at the places the pattern points at |
| `format.py FILES` or `--range LO HI` | Format with clang-format (`pip install clang-format`), writing only exact matches; `--check` only reports |
| `name_locals.py` | Name one-letter pointers after their type or the field they come from, where it still matches; `--list` shows the rest |
| `string_literals.py` | Replace strings declared by address (`extern char D_08A1D950[];`) by the text itself, read from the game image |
| `readability.py` | Count what still makes the sources hard to read, per folder or with `--by file` per file |
| `draft_funcs.py X --base game/x.h` | Draft the shared function header of a module, with the versions its callers declare |
| `rewrite.py DRAFTS` | Replace functions by new versions (`//== FunctionName`, with `<<<a\|\|\|b>>>` variants), only where they still match |
| `tryfn.py DRAFTS` | Try new versions of single functions and judge each alone (`//== FunctionName`, choices as `{{name:a\|b}}`, `{{name}}` repeats one); `--diff N` shows what differs, `--keep` writes the closest |
| `join_module.py --again MODULE` | Add functions that have their own file to the file of their module, where they match there; folders and file names are in `symbols/folders.tsv` |
| `split_long.py --save DIR Function ...` | Move blocks of a long function into inline helpers, wherever it still matches; then fill in the names in DIR/names.txt and run `--apply DIR` |
| `drop_casts.py FILES` | Remove casts that change nothing, wherever the function still matches |
| `drop_unused.py FILES` | Remove inline helpers and private types that nothing in their file uses |
| `insdiff.py NAME FILE C\|CPP` | Like `sdiff.py`, but aligned: shows only the instructions that really differ |
| `verify_headers.py game/X.h` | Recompile every source that includes a header |
| `guard.py` | Reject fake matches, long or block comments and "alloc" names |
| `progress.py --readme` | Refresh the README pictures and [PROGRESS.md](PROGRESS.md) |
| `remaining.py` | Write [REMAINING.md](REMAINING.md), every unmatched function by size |

## Matching

The loop is draft, compile, compare, fix. [MATCHING.md](MATCHING.md) describes it in detail.

| Tool | Use |
|---|---|
| `show.py NAME` | Print the target assembly |
| `pipeline/asmfacts.py NAME` | Signature, call arguments, field types and stack locals from the assembly |
| `one_language.py` | Move sources to plain C++ with `-O2` where they still match |
| `module_headers.py scan write adopt` | Write `include/game/<module>_funcs.h` from the definitions and make the sources use them; writes only exact matches. After changing a definition: `scan write --trust '.'` |
| `call_flow.py` | Which results and arguments are really used, followed through functions that only pass them on |
| `module_globals.py scan write adopt` | Write `include/game/<module>_globals.h` and make the sources use them; choices made by hand are in `symbols/globals.tsv` |
| `m2ctx.py` | Write all shared types to one header for m2c |
| `bt.py FILE` | Test a batch of drafts, with variants |
| `sdiff.py`, `pipeline/sncra.py` | Compare a draft with the target, and show the register allocator's choices |
| `pipeline/climb.py`, `pipeline/variants.py`, `pipeline/mutperm.py` | Search for small rewrites that improve a near miss |
| `gccmatch.py`, `save.py`, `collect.py` | Compile and compare in bulk, then save new matches to `src/` |
| `similar.py`, `fromtemplate.py`, `twins/` | Find look-alikes of matched functions and adapt their source |
| `decompme.py FUNC [SOURCE]` | Prepare a decomp.me scratch |
| `m2c/`, `ghidra/` | Drafts from m2c and Ghidra |
| `gcc33/`, `newlib/` | Library compilers and fingerprinting |

Some scripts in `tools/pipeline/` are research scripts with paths fixed to the workspace they were written in.

### Permuter

`tools/snperm.py SRC FUNC --flags "-O2 CPP" --seconds N --workers N` permutes one source for SNC. For many functions at once,
on Linux or inside WSL:

```
export CCC_SNC=~/ccc-tools/snc CCC_WIBO=~/ccc-tools/wibo
bash tools/permuter/linux/setup.sh                                    # once, prints "setup OK"
python3 tools/permuter/permbundle.py ~/ccc-jobs 40 best*.json         # near misses with at most 40 differences
bash tools/permuter/linux/run_all.sh ~/ccc-jobs $(nproc) 900          # 15 minutes per function
bash tools/permuter/linux/collect.sh ~/ccc-jobs                       # results in ~/ccc-jobs/results/
```

The permuter ignores relocations, so check its results with `gccmatch.py` before saving them. More in
[tools/permuter/linux/README.md](../tools/permuter/linux/README.md).

### Ghidra

```
python3 tools/ghidra/mkinputs.py ghidra_in
CCC_DIR=<workspace> bash tools/ghidra/wsl_ghidra.sh <output folder>
```

This needs `ghidra.zip` (Ghidra 12.2), `allegrex.zip` (ghidra-allegrex for 12.2) and `jdk.tgz` (JDK 25) in `$CCC_DIR/ghidra/`.
It writes one C file per function, using the prototypes of the functions already matched.

## Naming and types

| Tool | Use |
|---|---|
| `rename.py LIST` | Rename symbols everywhere, from lines of `ADDRESS NAME`. Run `split.sh` afterwards |
| `rename_field.py game/X.h TYPE old=new` | Rename a field in a header and in every source that uses it |
| `rename_private.py LIST` | Rename fields of private structs, from lines of `SOURCE STRUCT f1C=name` (SOURCE may be a pattern) |
| `name_evidence.py`, `modules.py` | Collect evidence for names |
| `adopt_types.py`, `adopt_vectors.py`, `adopt_battle.py`, `adopt_layout.py` | Move private structs onto the shared headers |
| `adopt_class.py game/X.h TYPE --prefix Module_` | Move a whole module onto one shared struct (members, casts, methods in `...View` structs); `--list FILE [FROM TO]` (addresses in hex; lines `HEADER TYPE PREFIX GLOBAL`) runs many modules at once, leaves the headers alone and prints why a source was refused. Read the result: the prefix does not prove what the object is |
| `share_types.py` | Replace private copies of small helper types (vectors, `Rng`, `PartId`, method pointers) by the shared ones; `--wide` tries every shared struct and needs a review by hand |
| `use_headers.py`, `share_records.py` | Replace private prototypes and private structs by the shared ones, keeping each step only where the source still matches |
| `chains.py`, `free_methods.py` | Move nested private views onto shared structs by offset, and methods of private views into inline functions |
| `tweak.py`, `cparse.py` | Used by the tools above; nothing to run |
| `adopt_globals.py game/X.h g_Name=TYPE -- files` | Move sources that declare a shared global with a private struct onto the header |
| `tidy.py files` | Lay out generated one-line functions and name their parameters from the code around them |
| `raw_fields.py files` | Turn raw offsets through an untyped first parameter into fields of the module's struct |
| `name_copies.py [--dry] files` | Give private struct copies the shared field names at the same offsets |
| `plain_types.py files` | Replace decompiler type names (`undefined4`, `s32`, `M2C_FIELD`) with plain C types |
| `typemap.py`, `fieldmap.py`, `mkstruct.py`, `vtables.py`, `cstruct.py`, `protos.py`, `retype.py`, `prune.py` | Field maps, header drafts and signatures |

[NAMING.md](NAMING.md) has the rules and who works on what.

## Credits

Tools: [splat](https://github.com/ethteck/splat), [rabbitizer](https://github.com/Decompollaborate/rabbitizer),
[m2c](https://github.com/matt-kempster/m2c), [decomp-permuter](https://github.com/simonlindholm/decomp-permuter),
[wibo](https://github.com/decompals/wibo), [Ghidra](https://github.com/NationalSecurityAgency/ghidra) and
[ghidra-allegrex](https://github.com/kotcrab/ghidra-allegrex). The idea behind `tools/twins/families.py` comes from
[lbp-psp-decomp](https://github.com/Jstar269/lbp-psp-decomp) (CC0). The progress pictures follow the look of
[AnyPS5](https://boykopovar.github.io/AnyPS5/progress.html).

Third-party code: `src/libgcc/` is reconstructed from GCC's `fp-bit.c` (GPL with the GCC runtime library exception),
`src/libc/` from newlib (BSD-style licenses). [pspsdk](https://github.com/pspdev/pspsdk)'s libgu (BSD) was used as a reference
for `src/gu/`.
