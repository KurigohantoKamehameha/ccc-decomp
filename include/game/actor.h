#ifndef GAME_ACTOR_H
#define GAME_ACTOR_H

#include "game/types.h"
#include "game/actor_motion.h"

typedef struct ActorLink {
    struct Actor *actor;
    struct ActorLink *next, *prev;
} ActorLink;

typedef struct Actor {
    int f0;
    int f4;
    int f8;
    int kind;
    int f10;
    int id;
    int group;
    unsigned int flags;
    int f20;
    int f24;
    char pad28[0x4];
    int f2C;
    char pad30[0x10];
    int f40;
    char pad44[0x8];
    int f4C;
    char pad50[0x14];
    int f64;
    int f68;
    char pad6C[0x7C];
    int fE8;
    int fEC;
    int fF0;
    int fF4;
    int fF8;
    int fFC;
    char script[0x40];
    unsigned int f140;
    int f144;
    int f148;
    int f14C;
    char pad150[0xB0];
    float f200;
    char pad204[0x4];
    float f208;
    char pad20C[0x4];
    Vec3 pos;
    char pad21C[0x34];
    int f250;
    char pad254[0x4];
    int f258;
    char pad25C[0x14];
    int f270;
    int f274;
    char pad278[0xB8];
    Vec3W f330;
    int f340;
    char pad344[0x78];
    int f3BC;
    Vec3W f3C0;
    int f3D0;
    int f3D4;
    char pad3D8[0x10];
    int f3E8;
    char pad3EC[0x4];
    void *f3F0;
    char pad3F4[0xC];
    Vec3 startPos;
    char pad40C[0x4];
    float f410;
    float f414;
    float f418;
    char pad41C[0x1C4];
    int f5E0;
    char pad5E4[0x4C];
    ActorMotion motion;
    char pad8BC[0x20];
    void *model;
    void *f8E0;
    int f8E4;
    int f8E8;
    int hiShape;
    int hiAgain;
    int hiMode;
    int hiStep;
    int hiWait;
    char pad900[0xC];
    int f90C;
    ActorLink node;
    int f91C;
    char pad920[0x8];
    void *owner;
    char pad92C[0x4];
    struct Actor *leader;
    struct Actor *partner;
    char pad938[0x10];
    unsigned int *f948;
    char pad94C[0x34];
    int f980;
    int f984;
    int f988;
    float f98C;
    char name[0x10];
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
    char pad9D8[0xC];
    void * f9E4;
    char pad9E8[0x10];
    int f9F8;
    int f9FC;
    int fA00;
    char padA04[4];
    int fA08;
    int fA0C;
    int fA10;
    int fA14;
    unsigned char fA18;
    char padA19[0x7];
    Vec3 target;
    int fA2C;
    Vec3 rot;
    char padA3C[0x44];
    unsigned int fA80;
    float turnSpeed;
    float turnYaw;
    char padA8C[0x10];
    int fA9C;
    int fAA0;
    char padAA4[0x2C];
    unsigned char turning;
    char padAD1[3];
    float turnTime;
    char padAD8[0x814];
    int f12EC;
    char pad12F0[0x88C];
    int f1B7C;
    int f1B80;
    char pad1B84[0x8];
    void *data;
    int f1B90;
    const short *f1B94;
    unsigned char f1B98;
    char pad1B99[0x3];
    int timer;
    struct Actor *targetActor;
    char pad1BA4[0x1C];
    int fx;
    int f1BC4;
    int f1BC8;
    char pad1BCC[0x14];
    unsigned short cooldown;
    char pad1BE2[0x22];
    void *vtable;
    char pad1C08[0x8];
} Actor;

#ifdef __cplusplus
extern "C" {
#endif
Actor *Actor_FindByKind(int kind);
Actor *Actor_FindByName(const char *name);
Vec3 *Actor_GetPos(Actor *actor, Vec3 *out);
#ifdef __cplusplus
}
#endif

#endif
