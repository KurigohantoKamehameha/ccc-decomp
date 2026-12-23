#ifndef GAME_FIELD_OBJ_H
#define GAME_FIELD_OBJ_H

#include "game/vec.h"

typedef struct FieldObj {
    int f0;
    int f4;
    int f8;
    float fC;
    char pad10[0x34];
    void *f44;
    char pad48[0x4];
    void * f4C;
    char pad50[0x4];
    int state;
    char pad58[0x20];
    int subScriptCount;
    void *subScripts;
    char pad80[0x54];
    void *owner;
    char padD8[0x4];
    void * fDC;
    int kind;
    int scriptId;
    int id;
    unsigned int flags;
    unsigned int f0F0;
    int fF4;
    int fF8;
    int fFC;
    char pad100[0xC];
    int f10C;
    int f110;
    char pad114[0x8];
    int f11C;
    char name[32];
    char name2[32];
    int f160;
    int f164;
    void *model;
    char pad16C[0x4];
    Vec3WA position;
    Vec3WA scale;
    Vec3WA rotation;
    void *shape;
    char pad1A4[0x8];
    float f1AC;
    float f1B0;
    float f1B4;
    int f1B8;
    char pad1BC[0x4];
    Vec3WA moveTarget;
    int f1D0;
    int f1D4;
    char pad1D8[0xC];
    int f1E4;
    int f1E8;
    int f1EC;
    int f1F0;
    int f1F4;
    char pad1F8[0x8];
    int fadeTime;
    int fadeDuration;
    char pad208[0x8];
    Vec3WA fadeFrom;
    Vec3WA fadeTo;
    void *listNext;
    char pad234[0x1EC];
} FieldObj;

#endif
