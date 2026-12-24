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
    int areaId;
    int pointTable;
    void * pointNames;
    int scriptTable;
    char pad60[0x4];
    int f64;
    int enemyKind;
    char pad6C[0x4];
    int subScript;
    int f74;
    void * screenTask;
    char pad7C[0x4];
    Script script;
    int f160;
    int trapFlags;
    int enemyIds[4];
    int charaIds[4];
    int f188[4];
    int f198[4];
    int modelVariants[4];
    int costumes[4];
    int f1C8;
    int f1CC;
    int f1D0;
    int f1D4;
    int f1D8;
    int unitParams[4];
    int f1EC;
    unsigned char f1F0;
    unsigned char f1F1;
    char pad1F2[0x2];
    int fadeState;
    int fadeTime;
    int whiteFade;
    unsigned char f200;
    char pad201[0x3];
} FieldScene;

#endif
