# The port

Builds the decompiled game for other machines than the PSP. It compiles the same sources as the matching build; nothing in `src/` is
copied. Everything the game shipped with is compiled too, including its graphics, file and sound libraries, so only the PSP's
system calls have to be replaced.

**State:** on Windows and Linux, with 32 and with 64 bits, the game installs its data from a disc image once and then runs without it in a window, shows its logos and title screen and can be
played into the prologue. Sound, movies and saves work. Every scene, dungeon and boss was run by the test build; nobody has played it from
start to finish yet. What comes next is in [ROADMAP.md](ROADMAP.md).

## Layers

```
src/                 the game, gu, CRI and sound libraries, shared with the PSP build
port/compat/         what other compilers lack: vector unit, C++ runtime differences, a few C functions
port/psp/            the PSP's system calls (kernel, display lists, audio, files, ...), the same for every platform
port/install/        copies the game's data from a disc image and applies translations
port/setup/          the window of the installation, with its own letters and texts in all languages
port/codec/          decoders for music, voices and movies, through a small FFmpeg or none at all
port/dialog/         the system's own windows: list of saves and messages, and the save files
port/language.h      which language is on; it can change while the game runs
port/platform/       what a machine has to provide: window, input, sound output, files, threads (platform.h)
port/platform/sdl/   Windows, Linux and macOS with window, keyboard and gamepad, on SDL3
port/platform/null/  a platform that does nothing; copy it to start a new one
port/shaders/        what the graphics card runs; tools/build_shaders.py compiles it, only needed after a change
port/platform/common/ files, threads and memory for POSIX systems, shared by platforms
port/cmake/          one toolchain file per target
port/tools/          generators and checks
```

Smooth motion (`psp/motion.c`): the renderer keeps what the game drew for its last two pictures, finds every draw command of one in the
other, and draws pictures between them. `compat/label.h` lets the game's code say which spark is which, or that it cut a shape itself.
When something flickers or tears only above 30 pictures per second (`--rate 30` turns it off), look there first. The test build shows it
with `--rate 60 --pictures 1 --pictures-from N`: every second picture is one of the game's own.

Three rules keep it portable:

- Only `platform/<name>/` may include headers of an operating system or a library such as SDL.
- `psp/` talks to the machine through `platform.h` only.
- Port code that reads or writes files does not assume a byte order: numbers are put together from bytes, lowest first, as in
  `dialog/save_file.c`. Ports to older consoles may follow, and some of them store the highest byte first.
- Differences in `src/` go behind `CCC_PORT`, and the PSP build must stay identical.

## Building

You need CMake 3.20, Ninja, Python 3 and GCC or Clang. No file of the game is needed to build it.

```
cd port
cmake --preset compile-only && cmake --build --preset compile-only    # no 32-bit system libraries needed
cmake --preset linux-x86-test && cmake --build --preset linux-x86-test  # needs gcc-multilib g++-multilib
cmake --preset linux-x86-clang && cmake --build --preset linux-x86-clang  # the same with Clang
cmake --preset linux-x86 && cmake --build --preset linux-x86          # and the 32-bit SDL3
cmake --preset windows-x86 && cmake --build --preset windows-x86      # needs MinGW-w64 (i686) and SDL3 built with it
```

`linux-x64-test`, `linux-x64` and `windows-x64` are the same with 64 bits, from the same sources, and need the 64-bit libraries.
`linux-arm64-test` needs Clang and the libraries of 64-bit ARM; an emulator (`qemu-aarch64`) runs it on a PC.

`macos-arm64` needs a Mac with an Apple processor, macOS 11 or later and Xcode's command line tools. macOS draws with Metal. The port is
tested there only by the automatic builds so far, and only without the game's data.

`platform_test` (`cmake --build ... -t platform_test`, with a window system) tries a new system or graphics card without the game: memory, threads,
and a picture with every kind of blending and texture, which can be compared between renderers.

Point `SDL3_DIR` at SDL3's `cmake` folder when CMake does not find it. `port/tools/build_sdl.sh` builds it as a part of the
program. `port/tools/package.py` makes what players get: for Windows a single file of about 9 MB, for Linux a small archive. The guide and the
licences of everything (`tools/player_files.py`) are inside the Windows program, which writes them into its folder. The automatic builds on GitHub do all
of this for Windows and Linux with every change; the packages are at the end of each run. A tag such as `port-0.1` puts them into a draft of a
release, if `version.h` has the same number. `newest.txt` gets it once the release is public: that is where players see that it is out.

Music and voices are stored as ATRAC3plus, the movies as H.264. The port decodes them with FFmpeg 7.1 (LGPL 2.1 or later), cut down to these decoders without
processor-specific code; it adds less than 1 MB. Without it everything still builds and runs, only silent in those places.

```
git clone --depth 1 -b n7.1 https://github.com/FFmpeg/FFmpeg.git ffmpeg
port/tools/build_ffmpeg.sh ffmpeg windows-x86 ffmpeg-windows    # or linux-x86
cmake --preset windows-x86 -DFFMPEG_DIR=/path/to/ffmpeg-windows
```

The pictures of texture packs are decoded with Basis Universal (Apache License 2.0) and the Zstandard decoder it contains (BSD license). It is
optional as well; without it only packs with PNG pictures work.

```
git clone --depth 1 https://github.com/BinomialLLC/basis_universal.git basis
port/tools/build_basis.sh basis windows-x86 basis-windows       # or linux-x86
cmake --preset windows-x86 -DBASIS_DIR=/path/to/basis-windows
```

The letters of the PC settings in English are drawn from Open Sans (SIL Open Font License 1.1) by `tools/make_letters.py`.
The option to redraw movies uses two networks of [Anime4K](https://github.com/bloc97/Anime4K) (MIT license), which are part of the shaders here.

## Installing the game's data

At its first start the program shows its own window for this, which looks the same on every system and works with mouse, keyboard and gamepad
(`setup/`). It asks for the language and for your own disc image (`.iso`), by a button or by dropping the file on it, and copies the three files
the game reads, about 1 GB, into `data/` next to itself. Started in a folder with other files, such as the downloads, the Windows program
makes a folder `Fate Extra CCC` there for everything. The image is not needed after that. Then it depends on the image:

- **The Japanese game** needs nothing else. The program opens the two encrypted files, `EBOOT.BIN` and `GAME.DNS`, by itself
  (`install/game_cipher.c`), for the disc and for the PlayStation Store version. It knows only the keys of these files and checks that they are
  unchanged. If the executable is another one, a decrypted `EBOOT.BIN` from PPSSPP can be chosen (Developer tools: Dump decrypted EBOOT.BIN on
  game boot).
- **The English patch** (version 1.0, by its team, not part of this project) can be applied right there: choose the ZIP file as its team hands it
  out, and its three options: Praetor or Maestro, Meltlilith or Meltryllis, and the small letters made for a real PSP. It keeps what differs from
  the Japanese disc, about 130 MB, in `data/english/`. Dropping the ZIP file on the program later adds it, or changes its options. It only fits
  the disc version: the executable of the PlayStation Store version is encrypted in another way.
- A disc image that has the patch already works as it is, alone or beside the Japanese game.
- **The Chinese version** by 月海原外语研究社 (not part of this project) is a whole disc image. It works alone, or beside the Japanese game, and then
  only what differs is kept, about 130 MB, in `data/chinese/`. The program knows it by the texts alone, so later versions of it should work too.

With more than one language, the PC Settings change between them (System); the game starts again and goes on in the same place. Saves work in all
of them. As on the English PSP, × means yes and ○ means no then on the controller. Names with simplified letters stay readable in Japanese and
English as long as the Chinese version is installed, because its letters are added to the font (`psp/letters.h`).

The Chinese texts of the port itself have not been read by a native speaker yet; corrections are welcome.

`ccc --install FILE` installs a file without questions, and `--english patch.zip --english-options maestro,meltryllis,small-ruby` the patch. The
environment variables `CCC_DATA_FOLDER` and `CCC_SAVE_FOLDER` choose other folders. To remove the game, delete its folder; the saves are in it.

All of it stays next to the program, so its folder can be moved as a whole. Only where the program may not write, such as in `Program Files` or in a
Linux package, does it use the player's own folder: `%APPDATA%\fate-extra-ccc` or `~/.local/share/fate-extra-ccc`.

The options of the game have a row for the settings of the PC version: window, renderer, frame rate, sound, controller and more. They are kept in
`save/settings.ini`; without the file everything has its default. Start options such as `--renderer` count for one run only.

Each save is one file in `save/`, named after its place in the list (`NPJH50505DATA00.sav`). The three
saves before it are in `save/backup/`; when a save is damaged, the newest good one of them is used. For the bonus of a finished Fate/Extra, copy its
save folder from the PSP (`NPJH50247DATA00`, or `ULUS10576DATA00` of the American version) into `save/`.

PSP saves can be brought over in the PC Settings (System, Saves and pictures). Import takes the folders in `save/psp/import/` to free places and replaces
nothing; export writes all saves to `save/psp/export/`. Saves of PPSSPP and of a PSP can be put there
as they are: the import decrypts them. What the port exports is not encrypted. PPSSPP reads that, and its next save of the game is one for a real PSP.

| Keyboard | PSP |
|---|---|
| Arrow keys, W A S D | D-pad, stick |
| Space or left mouse button | Circle: confirm |
| C, Escape or right mouse button | Cross: back, jump |
| Tab | Triangle: main menu |
| R or B | Square: skills and items in battle, items in the dungeon, the log in scenes |
| M | Select: map of the dungeon |
| Enter | Start: skips a scene, shows hints |
| pointing with the mouse | chooses a row, an answer or a battle command; a click beside the rows does nothing |
| clicking a prompt, a tab or a picture | what it says: `□ > HELP`, the pages of the information matrix, the gallery, a floor of the dungeon |
| Mouse wheel | up, down |
| Q, E | L, R: tabs, camera |
| hold F, or the right trigger of a gamepad | runs scenes of the story and battles four times as fast, without sound, and turns the pages up to the next choice |
| T, or the left trigger of a gamepad | auto mode on or off: dialogues turn their pages when the voice has ended |
| Left, right, confirm or a click in the backlog | chooses a line with a voice and plays it again |
| F5, F9 | quick save, quick load; only where the player can walk around |
| F11 or Alt+Enter, F12 | full screen, save a picture into `pictures/` |
| H, or pressing the left stick of a gamepad | hide or show the interface; in a scene any button brings it back |
| P, or pressing the right stick | photo mode (experimental): the game stands still, mouse or right stick look around, L and R or the wheel zoom, ○ takes a picture, × goes back |

Keys and buttons can be changed in the PC Settings. Space, Escape, B and the mouse keep working next to the chosen ones.

In dungeons the right stick or the mouse turns the camera. The pointer comes back as soon as a menu opens.

The controllers of the PlayStation 4 and 5 can do more: the light has the colour of the Servant, the touchpad works like a mouse, and with "Motion
camera" the camera follows the hands. The triggers of the PlayStation 5's push back where they count as pressed. The page "Controller" of the PC
Settings switches each of these off.

A gamepad vibrates whenever the camera of the game shakes, such as with every heavy hit. The one of the PlayStation 5 also lets the hands feel
how sound effects begin, on their own side, when it is connected with a cable (`platform/common/haptic_mix.c`).

Names are typed. The game's table of characters only appears for a gamepad. In Japanese the port turns on the Japanese input method of Windows, if
it is installed, and gives back the keyboard in use before. Only characters the game itself offers can be part of a name.

The graphics card draws the game, at about the resolution of the screen. Until there are settings, start options change that:
`--renderer automatic`, `vulkan`, `direct3d12`, `opengl` (2.1, for old cards) or `software` (the slow and exact one, also used when there is no suitable card), and
`--scale N` for N times the points of the PSP's screen. `--low-power` takes the power-saving chip of computers with two.

Texture packs made for PPSSPP work when their pictures are KTX2 or PNG files. The pack stays as it was downloaded: choose the ZIP file during
the installation, drop it on the program at any time, put it as `textures.zip`, or its unpacked contents as the folder `textures`, into a folder `mods` next to the program, or name its place with `--textures PATH`. Packs are
not part of this project, and the software renderer does not use them.
In English the letters stay those of the English patch, only smoother; everything else comes from the pack.

The pictures of the game show the buttons of the device that was used last; PC Settings can also keep one kind. They are found by checksum
(`psp/symbol_places.h`, made by `tools/find_symbols.py`) and painted over by `psp/symbols.c`. Test builds choose them with `--labels N`.
Dialogues that name a button follow as well (`compat/button_names.cpp`).

The icon of the window is a letter of the title picture in the installed data (`modding/game_icon.c`). Before the installation, and for the
program file, it is an own one that `tools/make_icon.py` draws.

Mods replace files of the game without changing the installed data. Every folder and every ZIP file in `mods` is one mod and holds files under
the names the game uses, such as `mods/My music/sound/bgm/M01.wav`. A folder named like a pack replaces single files in that pack, such as
`mods/My texts/pack/title.pak/interface/title/msg.bin`. If two mods have the same file, the later one in the alphabet counts.

Music and voices can be 16-bit WAV files: `M01.wav` stands for `M01.at3`. Music repeats from its start, or between the loop points of a `smpl`
part that lies before the sound in the file.

To make a mod, choose "Advanced..." during the installation, or start the program with `--unpack pictures`, `music`, `voices` or `files`.
It writes ZIP files into the folder `modding`: pictures as PNG, music and voices as WAV (with their loop points), and all other files as they
are. Change what you like and put only the changed files, with their folders, into a mod. A picture has to keep its size. Most textures have a
table of 16 or 256 colours; if a changed picture has more, the closest ones are taken. Pictures inside models and effects are not among them yet;
an HD texture pack can replace those.

`python3 port/tools/unpack_files.py GAME.DNS` lists the names, and with a folder behind it unpacks all files or the ones that match a
pattern, as a mod has to have them. Packs (`.pak` and the compressed `.cmp`) become folders. These files belong to the game, so please
only share what you made yourself.

A gamepad works too. The test build has no window and its own clock, so a run is always the same and as fast as the machine allows:

```
build/port/linux-x86-test/ccc --install game.iso --frames 3000 --pictures 100    # saves every 100th picture as picture-NNNNN.ppm
build/port/linux-x86-test/ccc --press 1500:8,1700:2000        # Start at frame 1500, Circle at frame 1700
```

The window of the installation can be tested the same way. Every different picture of it becomes `window-NNNNN.ppm`:

```
build/port/linux-x86-test/ccc --window 960x544 --drop 60:game.iso,120:patch.zip --press 30:2000,80:40,90:2000 --frames 200
```

Its texts are in `setup/texts.c`. After a change, `tools/check_installer_texts.py` looks for missing ones and `tools/make_installer_letters.py`
takes the letters out of the three fonts, M PLUS 1p, Orbitron and Noto Sans SC. In the game only the letters of the Chinese version's own font
can be used.

- `cmake --build --preset compile-only -t layout` compares the sizes of the game's structures with the PSP's. After a change in `include/game`,
  `tools/struct_layout.py` writes the numbers again; it needs the original compiler.
- `cmake --build --preset compile-only -t report` lists what the compiled code still needs from outside.
- `python3 port/tools/test_vfpu.py` checks the translated vector code against plain mathematics.
- `python3 port/tools/check_calls.py build/port/linux-x86-test` finds calls that only work with the PSP's argument registers. Run it after
  changing declarations. What it still lists is harmless.
- `python3 port/tools/check_portable.py build/port/linux-x86-test` compiles the port's own code for 64 bit. It has to report 0 places.
  With `--game` it counts the places in the game's own code instead, by folder.
- `python3 port/tools/check_stack_calls.py build/port/linux-arm64-test` finds calls that go wrong on Apple's processors, where a declaration
  with other sizes than the function's own is not forgiven. It has to report 0 problems. Any 64-bit build with Clang will do.
- The 64-bit test programs stop with a message where a pointer that needs 8 bytes is about to be kept in 4.
- `python3 port/tests/names.py build/port/linux-x86-clang` finds private classes with the same name but another body, which other compilers than GCC
  mix up. It has to report 0.
- `cmake --preset linux-x86-test -DCCC_SANITIZE=ON` builds the port's own code with the compiler's sanitizers, which report every wrong use of memory.
  Start it with `ASAN_OPTIONS=detect_leaks=0`. With `--check 60` it also plays the pictures of the graphics card renderer, at 60 per second, on a
  stand-in that draws nothing and logs what no real card could do. `-DCCC_SANITIZE_GAME=ON` checks the game's own code too: the original
  sometimes relies on which variables are neighbours on the PSP's stack, and other compilers place them differently.
- `python3 port/tools/check_returns.py` finds functions that are declared with a struct result in one file and without in another.
- Neither the build folder nor the program contains data of the game: `generated/data.s` has only names and places.

## Adding a platform

1. Copy `platform/null` to `platform/<name>` and fill in the functions of `platform.h`.
2. Add a toolchain file in `cmake/` and a preset with `CCC_PLATFORM` set to the folder's name.

A desktop platform on SDL can serve Windows, Linux and others at once. The remaining functions of `platform.h` can be left out of a
new platform until something in `psp/` calls them.

## How the PSP parts are handled

- **Data.** The tables, strings and variables of the original executable are only empty places in the program. `psp/game_data.c` fills them
  at every start from the player's own decrypted `EBOOT.BIN` in the data folder. That file's relocation table says which words are
  pointers; those get the addresses of this program. `gen_data.py` writes the names and places at build time, and
  `tools/pointed_functions.txt` lists the functions the data points to. The order stays the same, because some code reads from one table
  into the next.
- **Byte order of the tables.** On big-endian machines `psp/game_data.c` turns the numbers in them after loading. `psp/number_places.h` has
  their places and sizes; `tools/find_numbers.py` writes it from the debug information of a `linux-ppc-test` build. Run it again when the type
  of a table in `src/` changes.
- **Byte order of the files.** On big-endian machines `psp/turn.c` and the `turn_*.c` next to it turn the numbers of every file once, right after
  loading, so the code that reads them stays as it is. The extension says what is in a file, and packs are followed inside.
  `tools/check_turn.c` lists what it does not know, on any machine.
- **Vector unit.** `gen_vfpu.py` translates the instructions in `src/vfpu` to C at build time.
- **Virtual functions and method pointers.** The game's tables have the layout of the original compiler.
  `include/game/dispatch.h` reads them by hand. New code must use its macros, never a bare `virtual` or `->*`.
- **Private names.** Many files have their own class or inline helper with the same name. With GCC `-fno-weak` keeps them apart, with
  Clang an attribute in `compat/compat.h`; otherwise the linker keeps one of them and uses it everywhere.
- **Threads.** The PSP has one processor. `psp/kernel.c` lets one thread run at a time, by the PSP's priorities, and switches only
  inside system calls. The game relies on that, so do not call it from threads of the platform.
- **Memory.** Graphics commands hold 28-bit addresses. The heaps and video memory lie at fixed places below 256 MB.
- **64 bits.** Calculations, arguments and results use the system's own pointers. A pointer that lies in the game's memory is a `REF(T)`
  (`include/game/ref.h`) with 4 bytes, because files and sizes count on it. So the game's memory, its tables and the stacks of its threads lie
  at low addresses. Everything else may lie anywhere; what the game shall keep the address of comes from `Platform_NewLowMemory`.
- **`new` can return null** and the code expects that, hence `-fcheck-new`.
- **`rand`** is the original generator, because results depend on it.

## Known limits

- **Low addresses.** The 64-bit version needs its own data at places that fit into 4 bytes. macOS on ARM processors does not allow that; there
  the addresses count from 4 GB (`CCC_ADDRESS_START` in `psp/address.h`). `linux-x64-high-test` is built the same way, so what forgets it
  crashes in a test. In the game's code `AS_POINTER(number)` makes a pointer of a number, and `Addr` is the number that holds a whole one.
- **Little-endian only**, like the game's files. In the port's own code two places still depend on it: `psp/vertex.c`, `raster.c` and
  `ge.c` read numbers straight from game memory, and the data in a save is the game's memory as it is.
- **GCC or Clang.** Other compilers have no `-fcheck-new` and no way to keep private names apart.

## Next

The plan, with everything the owner has asked for, is in [ROADMAP.md](ROADMAP.md). A renderer for graphics cards replaces `psp/raster.c`
only; `ge.c` and `vertex.c` stay.

`psp/imports.txt` has all 170 system calls by service. A call counts as written as soon as a file in `psp/` defines it.
