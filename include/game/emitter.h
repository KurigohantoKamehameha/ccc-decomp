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
    void *textureKeys;
    void *uvKeys;
    void *uvKeys2;
    void *scaleKeys;
    void *speedKeys;
    void *colorKeys;
    void *rotationKeys;
    void *forceKeys;
    void *offsetKeys;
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
    short parentEmitter;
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
