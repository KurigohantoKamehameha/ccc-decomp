#ifndef GAME_ACTOR_H
#define GAME_ACTOR_H

#include "game/types.h"

typedef struct Actor {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    char pad28[0xC0];
    int fE8;
    int fEC;
    int fF0;
    int fF4;
    int fF8;
    int fFC;
    char script[0x110];
    Vec3 pos;
    char pad21C[0x34];
    int f250;
    char pad254[0x4];
    int f258;
    char pad25C[0x14];
    int f270;
    int f274;
    char pad278[0x178];
    void *model;
    char pad3F4[0xC];
    Vec3 startPos;
    char pad40C[0x4];
    float f410;
    float f414;
    float f418;
    char pad41C[0x1C4];
    int f5E0;
    char pad5E4[0x2F8];
    int f8DC;
    int f8E0;
    int f8E4;
    int f8E8;
    char pad8EC[0x20];
    int f90C;
    int f910;
    char pad914[0x8];
    int f91C;
    char pad920[0x28];
    int f948;
    char pad94C[0x54];
    int f9A0;
    char pad9A4[0x4];
    int f9A8;
    int f9AC;
    char pad9B0[0x4];
    int f9B4;
    char pad9B8[0x10];
    int f9C8;
    int f9CC;
    char pad9D0[0x4];
    int f9D4;
    char pad9D8[0x40];
    unsigned char fA18;
    char padA19[0x7];
    Vec3 target;
    int fA2C;
    Vec3 rot;
    char padA3C[0x60];
    int fA9C;
    int fAA0;
    char padAA4[0x848];
    int f12EC;
    char pad12F0[0x89C];
    void *data;
    int f1B90;
    int f1B94;
    unsigned char f1B98;
    char pad1B99[0x27];
    int fx;
    char pad1BC4[0x1C];
    unsigned short cooldown;
    char pad1BE2[0x2];
} Actor;

Actor *Actor_FindByKind(int kind);
Actor *Actor_FindByName(const char *name);
Vec3 *Actor_GetPos(Actor *a);

#endif
