#ifndef GAME_EFFECT_H
#define GAME_EFFECT_H

#include "game/vec.h"

typedef struct EffectLight {
    Vec3 position;
    Vec3 color;
    float radiusSquared;
} EffectLight;

typedef struct EffectLightList {
    Vec3 position;
    EffectLight lights[8];
    unsigned char count;
    char padED[0x3];
} EffectLightList;

typedef struct EffectTrackEntry {
    unsigned short id;
    unsigned short f2;
    unsigned short hasLight;
} EffectTrackEntry;

enum { EFFECT_VISIBLE = 0x400, EFFECT_PAUSED = 0x2000 };

typedef struct Effect {
    void *data;
    void *list;
    struct EffectPack *pack;
    float time;
    Mat4 world;
    Mat4 local;
    short flags;
    short trackIds[32];
    unsigned char trackCount;
    char padD3[0x1];
    int tag;
    EffectLightList *lights;
    void *updateCallback;
    void *drawCallback;
    void *updateArg;
    int drawArg;
    int bone;
    void *target;
    unsigned short fF4;
    unsigned short callbackFlags;
    int skeleton;
    int fFC;
    int f100;
    float timeScale;
    Vec3 position;
    Vec3 rotation;
    Vec3 scale;
    char pad12C[0x4];
    Vec4 color;
    unsigned char f140;
    char pad141[0x1F];
    int key;
    int key2;
    char pad168[0x8];
} Effect;

#endif
