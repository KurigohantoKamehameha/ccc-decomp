# Fate/Extra CCC decompilation and PC port

**English** | [日本語](README.ja.md) | [简体中文](README.zh.md)

![The title screen in 21:9](docs/pictures/title-21-9.webp)

This project has two parts:

- **A decompilation** of **Fate/Extra CCC** for the PSP (Japanese release, NPJH50505). Every function is rewritten in C or C++
  that compiles, with the game's original compiler, to exactly the original machine code. All of the game's own code is done.
- **A native port** made from that code. It is not an emulator: the game runs as an ordinary program on Windows and Linux.

## The port

**[Download version 0.1.3](https://github.com/KurigohantoKamehameha/ccc-decomp/releases)** for Windows and Linux. You need your own disc image (`.iso`) of the game; the program asks for it at the first
start. This is an early version, so please keep more than one save and [report bugs](#found-a-bug).

The program is not signed, so Windows may say "Windows protected your PC" at the first start: click **More info**, then **Run anyway**. The
checksums on the download page show whether your file is the real one.

**macOS:** a version for Macs with Apple's processors (M1 and later) is being tested and is not among the downloads yet. It will be a single app: drag it into
Applications. It is not signed either, so macOS refuses the first start. Open **System Settings**, then **Privacy & Security**, and click **Open Anyway** at the
bottom. This is needed only once.

### Picture

The PSP's own resolution on the left, the port on the right:

![The same place at the PSP's resolution and in the port](docs/pictures/resolution.webp)

30 and 60 frames per second:

![The camera turning at 30 and at 60 frames per second](docs/pictures/smooth-60-fps.webp)

- **Any resolution**, 4K included. Everything in 3D is drawn at the resolution of the screen.
- **60 frames per second**, or the original 30. The speed of the game stays the same; the pictures in between are worked out from its movements.
- **Vulkan, Direct3D 12 and OpenGL**, and an exact software renderer. The graphics card can be chosen.
- Optional: smoother edges, sharper textures at a distance, sharper text and 2D pictures, and movies redrawn with Anime4K.
- **HD texture packs** made for PPSSPP work. They are not part of this project.

### Any aspect ratio

16:9 is the original and the default. Other shapes show more of the place instead of stretching it, and the menus, dialogues and signs use the
whole width. Drawings and movies keep their shape, with the grid of the game's battles as a frame around them.

| 4:3 | 16:10 |
|---|---|
| ![The school in 4:3](docs/pictures/field-4-3.webp) | ![The school in 16:10](docs/pictures/field-16-10.webp) |

| 16:9 | 21:9 |
|---|---|
| ![The school in 16:9](docs/pictures/field-16-9.webp) | ![The school in 21:9](docs/pictures/field-21-9.webp) |

32:9:

![The school in 32:9](docs/pictures/field-32-9.webp)

In battles the health and the commands go to the edges of the picture:

| 4:3 | 16:10 |
|---|---|
| ![A battle in 4:3](docs/pictures/battle-4-3.webp) | ![A battle in 16:10](docs/pictures/battle-16-10.webp) |

| 16:9 | 21:9 |
|---|---|
| ![A battle in 16:9](docs/pictures/battle-16-9.webp) | ![A battle in 21:9](docs/pictures/battle-21-9.webp) |

32:9:

![A battle in 32:9](docs/pictures/battle-32-9.webp)

Long sentences in dialogues use the extra width:

| 4:3 | 16:10 |
|---|---|
| ![A dialogue in 4:3](docs/pictures/dialogue-4-3.webp) | ![A dialogue in 16:10](docs/pictures/dialogue-16-10.webp) |

| 16:9 | 21:9 |
|---|---|
| ![A dialogue in 16:9](docs/pictures/dialogue-16-9.webp) | ![A dialogue in 21:9](docs/pictures/dialogue-21-9.webp) |

32:9:

![A dialogue in 32:9](docs/pictures/dialogue-32-9.webp)

### Battles, dungeons and menus

![One exchange of a battle](docs/pictures/battle-exchange.webp)

| Dungeon | Battle |
|---|---|
| ![A dungeon](docs/pictures/dungeon.webp) | ![Choosing the commands of a turn](docs/pictures/battle.webp) |

| Main menu | Shop |
|---|---|
| ![The main menu](docs/pictures/menu.webp) | ![The shop](docs/pictures/shop.webp) |

### Japanese, English and Chinese

The language can be changed in the game, which then goes on in the same place, with the same saves. One installation can hold all three.

| | What it needs |
|---|---|
| **Japanese** | Your disc image of the original game, nothing else |
| **English** | The ZIP file of the fan translation (version 1.0), which the installation puts on top of your Japanese game |
| **Simplified Chinese** | A disc image with the finished fan translation (V3.2), alone or beside the Japanese one. This comes with the next version |

Both translations are made by teams of their own and are not part of this project. It contains, hosts and links none of their files that hold
parts of the game.

![The same dialogue in Japanese, English and Chinese](docs/pictures/languages.webp)

#### Thank you

This game can be played in English and Chinese because two teams of fans translated all of it and shared their work with everyone.

**English: CCC Translation Team**

| | |
|---|---|
| cj_iwakura | Producer, editor |
| esperknight | Hacker |
| rikkuchou | Translator |
| ItsumoKnight | Translator; idea of the patcher |
| Kotcrab | Hacker, patcher |
| Cargodin, IgorAkou, RoboticBomber | Image editors |
| EDreamer | Translator |
| Kinsei | Quality checker |
| JS | Translator, tools |
| SnowyAria | Translator, battles |
| khikari | Translator; art of the patcher |
| Telephone_ghost | Tester |

**Simplified Chinese: 月海原外语研究社**

| | |
|---|---|
| 泠 | Lead |
| 菜菜萝卜 | Programming |
| 泠, Dye, T, 根号三, 六条, 山酱, Poyo, misato, Godstick, 阿飞, 污羽, 莲姐, 黑绘式 | Translation |
| 泠, Dye, Y, sumu, T, 邻人, 天然音, SSeP, 根号三 | Proofreading |
| anti_paradox, 阿灯, 梨央, 娅刻拉, 松鼠, 一缕花, 桂枝, 意林, 苍崎阴谋论, 恨盈蠹纸 | Polishing |
| 助手, 十十浣, 小羽, 阿祈, 酱油 | Image editing |
| 梨央 | Revision of the whole story |
| 来歌, 琉璃 | Special thanks of the team, also to its fans and testers |

The names are from the texts that come with the translations. If something is wrong with English or Chinese in this port, please tell us first,
not them.

### Controls

- **Keyboard and mouse** everywhere: menus, battles, dungeons and dialogues. Every key and button can be changed.
- **Gamepads** of PlayStation, Xbox and others. The buttons shown in the game are those of the device in use.
- **A free camera** on the right stick or the mouse, within limits that keep it natural.
- **Typed names**, with the Japanese input method of Windows for Japanese ones.
- **Vibration** that follows the shakes of the game's camera.
- **DualSense**: light in the colour of the Servant, touchpad as a mouse, motion camera, triggers that push back, and haptic feedback made from the
  sound effects. So far only tested with a simulated controller.

### Comfort

- **Fast-forward** for scenes and battles, four times as fast. It turns the pages and stops at choices.
- **Auto mode**, which turns the page when the voice has ended, and the voices again from the backlog.
- **Quick save and quick load**, an autosave when changing areas, and backups of older saves.
- **PSP saves** can be imported and exported.
- **Photo mode** (experimental), screenshots, and hiding the interface.
- Options for less shaking and less flashing.

![Fast-forward in a scene](docs/pictures/fast-forward.webp)

### PC Settings

All of it is set in the game's own options, in pages that look like the rest of the game.

![The page for the display](docs/pictures/pc-settings.webp)

### Installation and mods

At the first start the program asks for your own disc image and copies what it needs. The disc version and the PlayStation Store version both
work, and no emulator is needed for either.

| Language | English patch |
|---|---|
| ![Choosing the language](docs/pictures/installer-language.webp) | ![The options of the English patch](docs/pictures/installer-english.webp) |

Mods are folders or ZIP files in `mods` and can replace every file of the game. The program can write the pictures as PNG and the music and voices as
WAV for that. How it works is in the [port's own guide](port/README.md).

### What comes next

macOS, touch controls and achievements. The full list is in the [roadmap](port/ROADMAP.md).

# The decompilation

## Game code

![Game code progress by module](docs/progress/game.svg)

All of the game's own code is matched. Work has moved on to naming functions and sharing types.

## Libraries

![Library progress by library](docs/progress/libraries.svg)

Middleware and SDK code that shipped inside the game. The port replaces only the PSP's system below it.

The numbers behind both pictures are in [docs/PROGRESS.md](docs/PROGRESS.md).

## Documentation

| Document | Contents |
|---|---|
| [Setup and tools](docs/TOOLS.md) | Building, compilers, and what every tool does |
| [Contributor guide](AGENTS.md) | Rules and the everyday workflow |
| [Matching](docs/MATCHING.md) | How functions are matched, and the compiler patterns that matter |
| [Readability](docs/READABILITY.md) | The current work: the plan for readable code, and who does what |
| [Naming](docs/NAMING.md) | Who names what, and the shared types |
| [Engine](docs/ENGINE.md) | How the game is put together |
| [Modules](docs/MODULES.md) | Which address range is which subsystem |
| [Platform](docs/PLATFORM.md) | What a native port has to replace |
| [Port](port/README.md) | The port: how it is built, its layers, and how to add a platform |
| [Notes](docs/NOTES.md) | Findings, session by session |

## Found a bug?

Your reports are what makes the port better, and small things count too: a picture out of place, a line that does not fit, a sound that is
missing. Please [open an issue](https://github.com/KurigohantoKamehameha/ccc-decomp/issues), in English, Japanese or Chinese, with:

- what you did, what happened, and what you expected
- the version, from the first line of `READ ME.txt`, and your system and graphics card
- a screenshot, if it can be seen
- the file `problem-report.txt`: **Report a problem** in the PC Settings (System) writes it and opens the folder and the page for it. If the game does
  not start any more, send `log.txt` and `log-before.txt` from the folder `save` instead
- the save from just before it, if it happens again from there

AMD graphics cards, the Steam Deck, and the DualSense's vibration and triggers have not been tried on real hardware yet, so reports that they
work are welcome too. Please never attach the game or parts of it.

## License

The code and tools are under the GNU General Public License v3.0 or later, see [LICENSE](LICENSE). Fate/Extra CCC and its
data belong to their copyright holders, and nothing here grants any right to the game. Third-party code and credits
are listed in [docs/TOOLS.md](docs/TOOLS.md#credits).
