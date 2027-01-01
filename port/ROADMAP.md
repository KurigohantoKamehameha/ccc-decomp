# Plan for the port

What the owner wants from the port and in which order. Read this before starting on anything in `port/`, and claim a part with the
owner first. Tick a box only when it works in the running program.

**Ask the owner before adding a feature or an option that is not listed here.**

## Rules for all of it

- Lightweight and portable. The 32-bit PC version is the base of every later port, older consoles included. It stays beside the 64-bit one,
  from the same source.
- Operating system and library code only in `platform/<name>/`, behind `platform.h`. A platform that lacks something (a keyboard, a second
  monitor, a renderer) says so, and the option is greyed out or left away.
- The PSP build stays byte-identical. Changes in `src/` go behind `CCC_PORT`.
- Settings are saved in a file of their own, not in the game's saves, and without assuming a byte order.
- No game data in the repository, and none in a program that is handed out.

## Made to run everywhere

The 64-bit step stays late in the order, but nothing new may make it harder. For all new code from now on:

- **Pointers:** never keep one in an `int`. The game's 32-bit addresses change to pointers and back only in `psp/address.h`.
- **Check:** `python3 port/tools/check_portable.py BUILD_FOLDER` compiles the port's own code for 64 bit and must report 0 places. With
  `--bytes` it also lists where numbers are read straight from memory; that list may only get shorter.
- **Files:** saves and settings have one format on every system, built from bytes, without addresses and with a version number, so that they
  can be carried from one machine to another. Old versions stay readable.
- **Processor:** no assembly and nothing that only x86 has. Faster versions for one processor are extra and optional, with the plain C one
  always there. Never rely on `char` being signed, on reading unaligned numbers, or on the size of `long`.
- **Same results everywhere:** no `-ffast-math`, and the game's own random numbers and vector code.
- **Compilers:** GCC and Clang, which Macs, phones and newer consoles use. Both are tested with every change.
- **Everything optional can be missing:** FFmpeg, online achievements, vibration, keyboard, mouse, a second monitor, a graphics card.

Still to do:

- [x] Clang: builds the whole game and draws the same pictures. An attribute keeps private helpers with the same name apart.
- [x] A test that compares the sizes and places of the game's structures with the PSP's (`-t layout`). 32-bit PCs need `-malign-double` for
      them, and ARM processors need `-fsigned-char`. On a 64-bit system it names every structure that has to change: half of them.
- [ ] Big-endian processors, with the PS3 as the aim: taken by lepoissonauchocolat since 2027-01-01, so ask there before working on it. First
      step: `linux-ppc-test` runs the game in QEMU like the PC test builds. New code does not assume a byte order, and that preset has to go on
      compiling. For a port, the numbers in the executable's tables and in the game's files would have to be turned while loading, and
      `ge.c`, `vertex.c`, `texture.c` and `raster.c` would have to read numbers byte by byte.
  - [x] `linux-ppc-test` compiles and starts in QEMU, and the structures have the sizes of the PSP
  - [x] Numbers in the tables of the executable
  - [x] The archive and its file system, and the numbers in its files. The title screen is the same as on a PC, picture for picture
  - [x] Colours that are read as bytes, and flags that are also bit fields
  - [x] Saves: the same file on every machine
  - [x] Fields, battles, effects, sound and movies compared with a PC: 22 areas, battles with all four servants, menus, the shop, one movie and
        two scenes of the story have the same pictures in QEMU, and the same sound where it was recorded. Installing writes the same files
  - [ ] The rest of the story, which was not compared scene by scene
  - [ ] A real machine: nothing has run outside QEMU yet. It needs a folder in `platform/` and a renderer behind `platform/graphics.h`
- [x] Files of the game that hold 4-byte pointers: they stay as they are, because stored pointers have 4 bytes
- [x] Pointers kept in `int` in `src/`, as native 64-bit code, no translated or emulated program. `include/game/addr.h` has `Addr`, a number that
      can hold a pointer and stays an `int` on the PSP.
  - [x] Casts, arguments, results and variables
  - [x] Pointers stored in structures, in tables of the executable and in the numbers of scripts
    - The game's memory is a fixed block inside the program, so everything the game points at (that memory, tables, texts, functions) is less
      than 2 GB away from one place in it. A stored pointer is the 4-byte distance from there, on 64-bit systems only. Structures keep the
      sizes of the PSP, and with them the game's files and every size that is written out in the code.
    - Fields of structures become `REF(T) name`, which is `T *name` on the PSP and on 32-bit systems, and otherwise a small class that turns
      into a real pointer when it is read. In calculations and arguments pointers have 8 bytes as usual.
    - For that the 64-bit version compiles the C files as C++.
    - [x] All 721 C files of the game are valid as 64-bit C++
    - [x] Fields in the headers (about 550), then those in the sources, folder by folder, each tested with the 32-bit version
    - [x] Addresses kept in `int` fields and globals (about 180), tables of the executable, scripts
    - [x] Compared with the 32-bit version on Windows and Linux: pictures, sound, saves and installation are the same
    - [x] A start other than 0 for stored pointers, for systems without low addresses such as macOS on ARM
- [ ] Renderer behind a small interface, with a simple one for old graphics chips and today's software renderer always as a fallback.
      Shaders in one source for all.
- [ ] Budgets for memory and processor time, measured now and then, for small machines; settings for texture size and effects to reach them
  - Measured on 2026-12-31, one core of an i7-12650H, for one of the game's 30 pictures per second: the game itself takes 0.7 to 0.9 ms and
    30 to 35 MB of memory. The software renderer takes 8 to 14 ms more in full scenes at the PSP's size, which its threads share. It took twice as
    long before it drew eight pixels at a time, with the vector types that GCC and Clang have for every processor.
- [x] Folders where each system expects them, names in UTF-8 and in the exact case, and a portable mode with everything next to the program
- [x] Every action possible with a gamepad alone and with the keyboard alone
- [ ] Every action possible with touch, once there is a system that needs it
- [x] Texts, buttons and margins that also fit small screens and televisions. Texts are as large as on the PSP, whose screen was smaller than
      any of today's. For televisions that cut off the edges there is a margin (PC Settings, Display).
- [x] Runs with the sanitizers of the compiler, which find mistakes that only show on other machines
- [ ] Automatic builds for each system. Nothing in the build needs the game any more.
  - [x] Linux, without window and sound, with the check for portable code
  - [x] The Windows program with all its libraries
  - [x] Windows and Linux programs ready to download, with every change, and as a draft of a release with a tag such as `port-0.1`

## Order

1. [x] The whole Japanese game playable from start to finish
2. [x] Renderer for graphics cards: Vulkan, Direct3D 12, OpenGL, smooth motion and texture packs
3. [x] Keyboard, mouse and text input; button symbols
4. [ ] PC Settings
5. [ ] Better 2D pictures, font and movies
6. [x] English and Chinese, and changing the language in the game. [ ] The Chinese texts of the port read by a native speaker
7. [x] An installer: the program shows its own window at the first start, the same on every system, for the language, the disc image, the English
   patch with its options, a texture pack, a shortcut and, under "Advanced", the files for modding. [x] Game data out of the executable
8. [x] 64-bit. [x] macOS, drawn with Metal. Played on a MacBook Air M5; GitHub starts it on macOS 15 and 26
9. [ ] Last polish: achievements. [x] On a Steam Deck the first start chooses the full screen and its aspect ratio (not tested on one yet)

Parts of 3 to 6 can be done side by side. PC Settings gets each option when the feature behind it works; there are no options without effect.

## Input

- [x] Proper keyboard and mouse control everywhere: the field, menus, battles, dungeons, dialogs.
- [x] Mouse in menus: pointing selects, left click confirms, right click goes back, the wheel scrolls. Prompts, tabs, the gallery and the
      floors of the dungeon can be clicked.
- [x] In battles everything on the dial can be clicked, at every aspect ratio, and quick clicks all count.
- [x] Typing with the system's own input methods (Windows IME and Japanese keyboards, and every other layout) wherever the game asks for text.
      The Japanese input method is the default while the game is in Japanese, the Chinese one in Chinese, plain Latin letters while it is in English.
- [x] English names as in the English patch, together with the English game: up to 11 letters of one byte in each of the three names, 7 points
      apart, the second name 85 points after the first, the given name first, and Hakuno, Kishinami and Hakunon as the automatic names.
- [x] The on-screen keyboard depends on the device in use: with a keyboard the player types and it does not appear, with a controller it
      appears as in the original.
- [x] Button symbols for PlayStation, Xbox, and mouse and keyboard. They follow the device used last, also inside texts and tutorials.

## Picture

- [x] 3D drawn at the output resolution, 4K included.
- [ ] 2D pictures enlarged:
  - [x] a light filter for everyone, which smooths the steps of drawings and letters ("Sharp text and 2D", off by default)
  - [ ] replacement pictures made beforehand by an optional AI step in the installer
- [x] HD texture packs made for PPSSPP (`textures.ini` with KTX2 pictures) can be put into the mods folder, as a ZIP
      file or unpacked. They are optional, come from the player and are never part of the port. A picture is found by the same fingerprint as in
      PPSSPP.
  - All pieces of a large drawing are replaced together or not at all, and the pieces keep an edge so that no lines show between them.
  - [x] They can be chosen in the installer, or dropped on the program later.
  - [x] Packs with PNG pictures, also in compressed ZIP files.
- [x] Anime4K for movies ("Redrawn movies", off by default): one of its networks cleans the picture and another one doubles its points.
- [ ] A font drawn larger if the filter is not enough for the letters.
- [x] Any resolution. It follows the monitor by itself and can be changed.
- [x] Any aspect ratio: 16:9, 16:10, 4:3, 3:2, ultrawide and others. 16:9 is the original, comes first in the list, is the recommended one
      and the default; "Automatic" follows the window. Black bars fill the rest where picture and monitor differ. When the monitor is not
      16:9, the first start asks once: keep 16:9 (recommended) or fill the screen. Only for graphics cards, not in the software renderer.
- [x] 60 frames per second (`--rate`, 60 by default). The software renderer stays at 30.
- [x] Choice of renderer: Vulkan, Direct3D 12, OpenGL and software.
- [ ] Choice of graphics card in PC Settings, for computers with more than one, such as laptops: Automatic (default), and each one by its
      name. Until then the start option `--low-power` takes the power-saving one.

Things to know:

- The PSP's screen has 480x272 points, which is 30:17 and slightly narrower than 16:9.
- The game draws every second refresh, 30 pictures per second, and counts time in pictures. **Decided: interpolation, not delta time.**
  The game's own steps stay at 30 per second, and the port draws pictures between the last two steps. Objects are labelled where the
  game draws them, so that both steps can be matched; what cannot be matched stays at 30, and camera cuts are never blended.
- Blur, glow and other effects that read the screen back were made for the small picture and need their own scale.
- Menus are built from pieces laid edge to edge. Enlarged one by one they show thin lines between them.
- Wider pictures show parts of a scene that were never meant to be seen, and full-screen 2D pictures do not fill them.

### Aspect ratio

Characters and drawn pictures are never stretched; only backgrounds, bars and lines are. The picture is laid out for the chosen shape before it is drawn:

- **3D:** a wider picture shows more at the sides with the same height, a narrower one shows more above and below with the same width, so
  nothing of the original view is cut off. Whatever the game leaves out because it lies outside the view has to follow the new view.
- **2D goes by what it is**, known from the code that draws it:

| Kind | Place |
|---|---|
| Backdrops, fades, tints, flashes | cover the whole picture |
| Copies of the drawn picture (blur, narration background) | cover exactly what they were copied from |
| Dialogue box | portrait, name and words at the left edge, pattern and arrow at the right one, the green over the whole width |
| Narration | at the left edge; a sentence that was broken for the PSP's width is joined where that saves a line |
| Choices | the bars over the whole width, the words in the middle |
| Tiles that break up the picture before a battle | as many as the picture needs |
| "Now Loading" | the lower right corner |
| Display of the dungeon: health, floor, map, next goal | each at its own edge or corner |
| Battle display | in one piece, because its parts touch each other |
| Full menus and shop | background, bars and lists over the whole width; words at the left edge, hints, amounts and characters at the right one; boxes in the middle |
| Options, PC Settings | names at the left edge, their values in the middle of the room beside them, the table of buttons in the middle |
| Secret Garden, list of saves | in the middle, with the background and the bars carried on to the edges |
| Markers and names above things in the world | follow the 3D view |

- **Movies and full-screen drawings (CGs)** keep their shape and are never cropped or stretched. The rest of the screen shows the grid of the
  battles as a frame instead of black bars:
  - drawn from plain lines at the full resolution, so that no picture of it is needed
  - dark and calm, darker towards the outer edge, with a soft shadow where it meets the picture; it moves very slowly or not at all
  - fades in and out together with the movie or drawing, and is black while the picture itself is black
  - [x] the same frame can fill the sides when 16:9 is kept on another monitor
  - an option in PC Settings under Display: grid (default) or black
- [ ] Scenes that show something unbuilt in a wide picture get a limit of their own, as with the free camera.

The places come from marks in the game's code: `WidePlace` around whatever draws (`compat/wide.h`), which the renderer reads as `LabelPlace`
(`compat/label.h`). What has no mark stays in the middle.

An earlier 4:3 change of the PSP version had to guess the kind of every drawing from its size and position, and flickered when a guess changed
from one frame to the next. The port must not guess: the game's own code says what it draws.

## PC Settings

An entry "PC Settings" in the game's own Options menu, drawn by the game itself, so that it looks as if the original developers had made it.

- [x] It opens a list of categories: Display, Graphics, Performance, Audio, Controls, Buttons and keys, System. Each opens its own page.
      It stands in the row about copying data to the memory stick, which has no use here.
- [x] It reuses the game's menu pages, fonts, cursor, animations, sounds and button prompts.
- [x] Kinds of entries: on/off, choices, sliders, section headers, greyed-out options, long scrolling lists, reset to default, and
      changing buttons and keys.
- [ ] It works with controller, keyboard and mouse. Left click confirms, right click goes back, and the prompts on the screen match the
      device in use.

Done so far: window, monitor, resolution, aspect ratio, frame, VSync, brightness; renderer, power-saving card, 3D resolution, smooth edges and distance, sharp text and 2D, redrawn movies, texture pack;
presets, frame rate, frame counter; free camera with speeds, less shaking, less flashing; volume, volume of movies, output device, mute in the background; swapped confirm, vibration, dead zone, every key and button; auto mode, autosave, pause in the background, both folders. The pages are tables in `compat/pc_settings.cpp`,
the values live in `settings.c`.

Options asked for:

| Category | Options |
|---|---|
| Display | monitor; resolution; aspect ratio; windowed, borderless or full screen; VSync; brightness |
| Graphics | renderer (Vulkan, OpenGL, ...); graphics card; 3D resolution; enlarging of 2D pictures; smooth edges (anti-aliasing); sharper textures at a distance; reduce flashing and screen shake (off by default) |
| Performance | 30 or 60 frames per second; frame counter; presets Low, Medium, High and Ultra |
| Audio | output device; separate volume for music, voices, effects and movies, where the game has none of its own; mute while the window is in the background |
| Controls | button symbols: automatic, PlayStation, Xbox, keyboard and mouse; swap confirm and back; vibration; dead zone and sensitivity of the sticks; camera on the right stick or the mouse |
| Buttons and keys | changing every button and key, those for fast-forward, quick save and quick load included |
| System | language (the game starts again by itself and goes on in the same place); text size (the speed is in the game's own options, "instant" included); auto mode; autosave when changing areas; pause when the window loses focus; open the folders of saves and screenshots; import and export PSP saves |

Blur and glow need no switch: of the 197 settings for places only two have the glow on, and there it is fully transparent. The blur behind
narration belongs to the text.

Colour-blind help is not needed either: the battle shows every command in black and white, as a symbol of its own shape and as a word, and names
the result of each exchange.

Features these need, besides the ones under Input and Picture:

- [x] Fast-forward while a button is held: scenes of the story and battles run four times as fast, with an effect on the screen. It is silent, turns the pages of dialogues and stops at choices.
- [x] Quick save (F5) and quick load (F9), wherever the game allows saves
- [x] Autosave when changing areas, in a place of its own so that it never replaces a save of the player
- [x] Vibration, which follows the shakes of the camera in the game
- [ ] DualSense. The game has no data for any of this, so the effects are the port's own. Each part can be switched off.
  - [x] The light bar has the colour of the Servant and breathes when that one is nearly defeated (also DualShock 4 and others with a light)
  - [x] The touchpad works as a mouse, and turns the free camera
  - [x] Turning the controller turns the free camera (off by default)
  - [x] Triggers push back at the point where they count as pressed
  - [x] Real haptic feedback instead of plain vibration, made from the sound effects and the shakes of the camera. It is played like sound
        and only works over a cable; without one it stays ordinary vibration.
  - All of it is only tested with a simulated controller so far, not with a real one.
- [x] A free camera on the right stick or the mouse, in dungeons and wherever else the game lets L and R turn it. Rooms with a fixed view,
      scenes and battles keep theirs. The mouse turns it directly, the stick has a curve and starts and stops softly. It turns all the way
      round like the game's own, and tilts within limits: above the horizon only in dungeons, never far enough to see what was not built.
  - [x] Turning in every picture and not only in every step of the game, so that the hand feels no delay (above 30 pictures per second)
- [x] Auto mode (T, or the left trigger of a gamepad), which turns the page when the voice line has ended
- [x] Hearing the voice of a line again from the backlog
- [x] Hiding the interface (H), and a photo mode, still experimental, with the free camera (P, or a click on the right stick), within the same limits per area.
      Views the game fixes can be zoomed, and moved within what they show.
- [x] A small picture of the location in every save. The game has 100 places, so more are not needed.
- [x] Backups of older saves, so that a damaged file never costs progress
- [x] A folder for mods, which can replace every file of the game, also single files inside packs
- [x] A tool that unpacks every file of the game for making mods (`port/tools/unpack_files.py`), compressed packs included, in the folders a mod
  has to have. The unpacked files stay on the computer of the player.
- [x] The program itself writes files for modding, under "Advanced" at the end of the installation or with `--unpack`: ZIP files with pictures as
      PNG, music and voices as WAV. Changed files work under the same names, and a mod can be a ZIP file.
  - [ ] Pictures inside models and effects as PNG
  - [ ] Banks of sound effects (`.phd` and `.pbd`) as WAV
  - [x] Music and voices as WAV files, because hardly any program writes the ATRAC3 of the game
- [x] Import and export of PSP saves (PC Settings, System). Encrypted ones are decrypted on the way in with
      code and constants of `dialog/save_cipher.c`, the only ones of the PSP here (decided by the owner on 2026-12-31).
- [x] "Report a problem" in PC Settings, System: writes one file with the log, the graphics card, the version and the settings, and opens the folder
      and the page for reports. It holds nothing of the game and nothing personal, such as names in paths. Nothing is sent by itself.
      The installer offers it too when an installation fails.
- [x] A notice when a newer version is out. It can be switched off, a missing connection is no error and causes no wait, and the program
      only asks for the number of the newest version. It downloads and installs nothing by itself. It is on by default; the first installation has
      a line for it, where it can be switched off, and so do the PC settings. On the title screen it stays until a button is pressed.
- [x] One file for Windows instead of a ZIP: SDL, the short guide and the licences are inside the program, which writes the texts into its folder.
      In a folder with other files, such as the downloads, it makes one of its own.
- [x] "Check for updates" in PC Settings, System, Updates and help. It asks at once, also when the notice above is off, and says whether this is
      the newest version, a newer one is out, or there is no connection. With a newer one it opens the download page.
- [ ] Updating by itself. Not before the owner says so.
- [ ] Later, with the first console version: an installer of its own for consoles, such as the Switch and the PS5. It runs on Windows, Linux and
      macOS and prepares the files for the console there. The installer of the PC version stays as it is and does not ask for a platform.

The original menu is in `src/menu/OptionMenu.cpp` and `src/menu/OptionConfig.cpp`. The language has its hooks in `language.h`.

## Achievements

- [ ] RetroAchievements for players with an account, with the set that exists for this game (number 18760 on the site), as an optional library
- [ ] Achievements without an account, kept on the player's machine

RetroAchievements has [rules for recompilations and decompilations](https://docs.retroachievements.org/general/recomps-and-decomps):

- Casual mode only, no hardcore unlocks and no leaderboards. That needs no approval, but the port's name has to be registered with them.
- Use the existing set as it is, through their library rcheevos (MIT), and never write its conditions into the port. For the same reason the
  set cannot simply be copied for players without an account: that needs their permission and that of its authors, or a set of our own.
- The set reads the PSP's memory by address. The port answers those reads with its own variables: `symbols/` has the original address of each,
  and the heap needs a translation of its own.
- The game is recognised by the MD5 of `PARAM.SFO` followed by `EBOOT.BIN`, both as they are on the player's own disc, so the installer has
  to work it out. The set accepts two versions, and the original Japanese disc is not one of them. It has to be added on their side:

| Version | Hash | In the set |
|---|---|---|
| English patch v1.0 | `ac9f138b450a32db802abcc1f135265a` | yes |
| Japanese, PlayStation Store | `e51ae343bc32cfe2b7ff2a0857cc1083` | yes |
| Japanese, disc | `429ad8ef6f592f365dab508551701405` | no |

The programs of the disc and of the English patch have the same size in memory and the same addresses; 1,202 of 714,708 words differ. So the
set's fixed addresses should fit the disc as well. In the set's forum topic many players cannot make an image that matches: the installer
should show the hash it found and say whether the set knows it.
