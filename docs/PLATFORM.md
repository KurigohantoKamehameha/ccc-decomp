# Platform boundary

Everything a native port has to replace is where the game reaches the PSP: the system calls it
imports and the static libraries linked into it. Counts are call sites.

## System calls (imports)

| Service | Imports used | Called from |
|---|---|---|
| Kernel | 64 | game 111, libs 61, CRI 24; game wrappers named so far: `Crt_Start`, `Crt_UserMain`, `File_Load`, `Game_InitSystem`, `Game_Main`, `Sound_PlayAt3` |
| Mpeg | 29 | game 31 |
| Sas | 17 | libs 23 |
| Utility | 14 | game 18 |
| Atrac | 12 | game 12 |
| Audio | 7 | libs 8 |
| Display | 7 | libs 7, game 3 |
| Ge | 7 | game 15, libs 10 |
| Umd | 4 | game 4, CRI 2 |
| Ctrl | 3 | game 4; game wrappers named so far: `Pad_Init`, `Pad_Update` |
| Io | 3 | CRI 2, game 2 |
| Power | 2 | game 3 |
| Impose | 1 | game 1; game wrappers named so far: `Game_InitSystem` |
| Rtc | 1 | game 1; game wrappers named so far: `Game_InitSystem` |

- **Kernel:** threads, semaphores, callbacks, timers, module loading. The game side is the start-up
  code, the sound threads and the movie player's `readThread`/`displayThread`.
- **Utility:** the save-data dialog (`SaveData_*`), message dialogs and the game-data install.
- **Mpeg/Atrac/Audio:** movies (`movie/demo%02d.pmf`, `Movie_*`: a read thread fills the ring buffer,
  a display thread decodes and converts frames), ATRAC3 voice and music (`Sound_PlayAt3`); the
  low-level audio output sits in libsas.
- **Ge/Display:** the display list is built by libgu; the game also writes some GE commands directly
  (the load screen, see docs/NOTES.md session 3).
- **Ctrl:** `Pad_Init`, `Pad_Update`. **Umd/Io/Power:** disc access through CRI, power callbacks.

## Static libraries

| Library | Range | Port replacement |
|---|---|---|
| CRI File System 2.56 | 0896DDD4-0898609C | a host file reader over the extracted archives (CPK binder, `.pak`/`.cmp`) |
| libc, libm, libgcc soft-float | 0898609C-08996000 | the host C library |
| libgu | 08996000-08999000 | a renderer for the game's draw calls (texture setup, `sceGuDrawArray` with 2D through-mode and 3D vertices) |
| VFPU helpers | around 08998B70 | plain C vector and matrix code (`Vfpu_*`) |
| libsas and other SDK code | up to 0899EFF8 | host audio mixing |
