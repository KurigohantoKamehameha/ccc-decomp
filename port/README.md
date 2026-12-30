# The port

Builds the decompiled game for other machines than the PSP. It compiles the same sources as the matching build; nothing in `src/` is
copied. Everything the game shipped with is compiled too, including its graphics, file and sound libraries, so only the PSP's
system calls have to be replaced.

**State:** on 32-bit Linux the game starts from the disc image and shows its logos and title screen, drawn in software. There is no
window, sound or input yet. Calls that nobody has written log their name and return 0.

## Layers

```
src/                 the game, gu, CRI and sound libraries, shared with the PSP build
port/compat/         what other compilers lack: vector unit, C++ runtime differences, a few C functions
port/psp/            the PSP's system calls (kernel, display lists, audio, files, ...), the same for every platform
port/platform/       what a machine has to provide: window, input, sound output, files, threads (platform.h)
port/platform/null/  a platform that does nothing; copy it to start a new one
port/platform/common/ files, threads and memory for POSIX systems, shared by platforms
port/cmake/          one toolchain file per target
port/tools/          generators and checks
```

Three rules keep it portable:

- Only `platform/<name>/` may include headers of an operating system or a library such as SDL.
- `psp/` talks to the machine through `platform.h` only.
- Differences in `src/` go behind `CCC_PORT`, and the PSP build must stay identical.

## Building

You need CMake 3.20, Ninja, Python 3, GCC, and your own `bin/jp_dump.bin`.

```
cd port
cmake --preset compile-only && cmake --build --preset compile-only    # no 32-bit system libraries needed
cmake --preset linux-x86 && cmake --build --preset linux-x86          # needs gcc-multilib g++-multilib
cmake --preset windows-x86 && cmake --build --preset windows-x86      # needs MinGW-w64 (i686)
```

Run it with your own disc image. The null platform has its own clock, so a run is always the same and faster than real time:

```
build/port/linux-x86/ccc --disc game.iso --frames 3000
build/port/linux-x86/ccc --disc game.iso --frames 3000 --pictures 100    # saves every 100th picture as picture-NNNNN.ppm
```

`GAME.DNS` on the image must not be encrypted. The original Japanese disc has it encrypted; the English patch does not.

- `cmake --build --preset compile-only -t report` lists what the compiled code still needs from outside.
- `python3 port/tools/test_vfpu.py` checks the translated vector code against plain mathematics.
- `python3 port/tools/check_calls.py build/port/linux-x86` finds calls that only work with the PSP's argument registers. Run it after
  changing declarations. What it still lists is harmless.
- The build folder contains the game's own data (`generated/data.s`). Never commit or share it, or a program built from it.

## Adding a platform

1. Copy `platform/null` to `platform/<name>` and fill in the functions of `platform.h`.
2. Add a toolchain file in `cmake/` and a preset with `CCC_PLATFORM` set to the folder's name.

A desktop platform on SDL can serve Windows, Linux and others at once. The remaining functions of `platform.h` can be left out of a
new platform until something in `psp/` calls them.

## How the PSP parts are handled

- **Data.** `gen_data.py` takes tables, strings and variables from your executable. Its relocation table says which words are
  pointers, so they become symbols. The order stays the same, because some code reads from one table into the next.
- **Vector unit.** `gen_vfpu.py` translates the instructions in `src/vfpu` to C at build time.
- **Virtual functions and method pointers.** The game's tables have the layout of the original compiler.
  `include/game/dispatch.h` reads them by hand. New code must use its macros, never a bare `virtual` or `->*`.
- **Private names.** Many files have their own class or inline helper with the same name. `-fno-weak` keeps them apart; without it the
  linker keeps one of them and uses it everywhere.
- **Threads.** The PSP has one processor. `psp/kernel.c` lets one thread run at a time, by the PSP's priorities, and switches only
  inside system calls. The game relies on that, so do not call it from threads of the platform.
- **Memory.** Graphics commands hold 28-bit addresses. The heaps and video memory lie at fixed places below 256 MB.
- **`new` can return null** and the code expects that, hence `-fcheck-new`.
- **`rand`** is the original generator, because results depend on it.

## Known limits

- **32-bit only.** The game keeps pointers in `int`, and structs in its files hold 4-byte pointers. 64-bit targets (macOS, current
  phones and consoles) need those places changed first.
- **Little-endian only**, like the game's files.
- **GCC only** for now, because of `-fno-weak` and `-fcheck-new`. Clang needs another way to keep private names apart.

## Next

1. A desktop platform on SDL3: window, buttons, sound output.
2. The rest of the game's pictures: compare fields, battles and models with the original.
3. Sound: the mixer (`__sceSas...`) and ATRAC3 decoding.
4. System dialogs with saves, then movies.
5. `platform/common/` for Windows.
6. A renderer for graphics cards. It replaces `psp/raster.c` only; `ge.c` and `vertex.c` stay.

`psp/imports.txt` has all 170 system calls by service. A call counts as written as soon as a file in `psp/` defines it.
