#ifndef GAME_SCENES_H
#define GAME_SCENES_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct TitleScene {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    int step;
} TitleScene;

typedef struct GameOverScene {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
} GameOverScene;

typedef struct LoadWait {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
} LoadWait;

typedef struct DemoScene {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    int step;
    char pad4C[0x4];
} DemoScene;

#endif
