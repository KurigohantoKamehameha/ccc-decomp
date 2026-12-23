#ifndef GAME_FIELD_SCENE_H
#define GAME_FIELD_SCENE_H

#include "game/vec.h"

#include "game/script_state.h"

typedef struct FieldScene {
    char pad0[0x4];
    void * f4;
    char pad8[0x2C];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    unsigned int flags;
    int f4C;
    int f50;
    int f54;
    void * f58;
    int f5C;
    char pad60[0x4];
    int f64;
    int f68;
    char pad6C[0x4];
    int f70;
    int f74;
    void * f78;
    char pad7C[0x4];
    Script script;
    int f160;
    int trapFlags;
    int f168[4];
    int f178[4];
    int f188[4];
    int f198[4];
    int f1A8[4];
    int f1B8[4];
    int f1C8;
    int f1CC;
    int f1D0;
    int f1D4;
    int f1D8;
    int f1DC[4];
    int f1EC;
    unsigned char f1F0;
    unsigned char f1F1;
    char pad1F2[0x2];
    int f1F4;
    int f1F8;
    int f1FC;
    unsigned char f200;
    char pad201[0x3];
} FieldScene;

#endif
