# Fate/Extra CCC decompilation

A byte-matching decompilation of **Fate/Extra CCC** for the PSP (Japanese release, NPJH50505). Every function here is
rewritten in C or C++ that compiles, with the game's original compiler, to exactly the original machine code.

The matching build is a means to an end: the goal is a native PC port.

## Game code

![Game code progress by module](docs/progress/game.svg)

All of the game's own code is matched. Work has moved on to naming functions and sharing types.

## Libraries

![Library progress by library](docs/progress/libraries.svg)

Middleware and SDK code that shipped inside the game. A PC port replaces most of it, so it comes second.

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

## Good to know

- **No game data.** This repository has no binaries, assets, generated assembly, compilers or SDK files. You need your
  own dump of the game.
- **Japanese version first.** The target is the original Japanese release. The English fan translation is kept separate.
- **Written with AI.** Most of the code and tools are written by AI models, mainly Claude, working with the
  contributors. A match only counts when the compiled bytes are identical.
- **Looking for the 4:3 patch?** It lives in [ccc-4x3](https://github.com/KurigohantoKamehameha/ccc-4x3).

## License

The code and tools are under the GNU General Public License v3.0 or later, see [LICENSE](LICENSE). Fate/Extra CCC and its
data belong to their copyright holders, and nothing here grants any right to the game. Third-party code and credits
are listed in [docs/TOOLS.md](docs/TOOLS.md#credits).
