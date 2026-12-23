#ifndef GAME_EMITTER_H
#define GAME_EMITTER_H

#include "game/vec.h"

#include "game/key_anim.h"

#include "game/particle_list.h"

typedef struct Emitter {
    int f0;
    int positionKeys;
    int directionKeys;
    int shapeKeys;
    int rateKeys;
    void *f14;
    void *f18;
    void *f1C;
    void *f20;
    void *f24;
    void *f28;
    void *f2C;
    void *f30;
    void *f34;
    Vec3 lastPosition;
    PosKeyAnim position;
    DirKeyAnim direction;
    ShapeKeyAnim shape;
    RateKeyAnim rate;
    float fA4;
    int timeKind;
    int rotationOrder;
    float fadeInStart;
    float fadeInRate;
    float fadeOutEnd;
    float fadeOutRate;
    float fC0;
    float startTime;
    float endTime;
    float time;
    float lastSpawnTime;
    signed char flags;
    signed char flags2;
    short fD6;
    short parentId;
    short fDA;
    unsigned char fDC;
    signed char fDD;
    char padDE[0x2];
    ParticleList particles;
    void *quads;
    unsigned short quadCount;
    char padF2[0x2];
    int fF4;
    int fF8;
} Emitter;

#endif
