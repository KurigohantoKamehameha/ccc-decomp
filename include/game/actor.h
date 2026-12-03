#ifndef GAME_ACTOR_H
#define GAME_ACTOR_H

#include "game/types.h"

typedef struct Actor {
    char pad0[0x100];
    char script[0x110];
    Vec3 pos;
    char pad21C[0x3F0 - 0x21C];
    void *model;
    char pad3F4[0xC];
    Vec3 startPos;
    char pad40C[0x8DC - 0x40C];
    int f8DC;
    char pad8E0[0xA20 - 0x8E0];
    Vec3 target;
    int fA2C;
    Vec3 rot;
    char padA3C[0x1B8C - 0xA3C];
    void *data;
    char pad1B90[0x1BC0 - 0x1B90];
    int fx;
    char pad1BC4[0x1BE0 - 0x1BC4];
    unsigned short cooldown;
    char pad1BE2[0x2];
} Actor;

Actor *Actor_FindByKind(int kind);
Actor *Actor_FindByName(const char *name);
Vec3 *Actor_GetPos(Actor *a);

#endif
