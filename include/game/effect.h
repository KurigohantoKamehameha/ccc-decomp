#ifndef GAME_EFFECT_H
#define GAME_EFFECT_H

#include "game/vec.h"

typedef struct Effect {
    void *data;
    void *list;
    void *tracks;
    float time;
    Mat4 world;
    Mat4 local;
    short flags;
    short trackIds[32];
    unsigned char trackCount;
    char padD3[0x1];
    int tag;
    void *lights;
    void *updateCallback;
    void *drawCallback;
    void *updateArg;
    int drawArg;
    int bone;
    void *target;
    short fF4;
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
