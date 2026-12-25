#ifndef GAME_EMITTER_H
#define GAME_EMITTER_H

#include "game/vec.h"

#include "game/key_anim.h"

#include "game/particle_list.h"

typedef struct Emitter {
    Vec4 *depthFade;
    int positionKeys;
    int shapeKeys;
    int directionKeys;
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
    ShapeKeyAnim shape;
    DirKeyAnim direction;
    RateKeyAnim rate;
    float gravity;
    int kind;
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
    union {
        struct {
            signed char flags;
            signed char flags2;
        };
        short flags16;
    };
    short particleLife;
    short id;
    short parentEmitter;
    unsigned char index;
    signed char priority;
    signed char timeScaleRandom;
    char padDF[0x1];
    ParticleList particles;
    void *quads;
    unsigned short quadCount;
    char padF2[0x2];
    int textureWrap;
    int textureWrap2;
} Emitter;

typedef struct EmitterPool {
    Emitter *items;
    int capacity;
    int count;
    int last;
} EmitterPool;

#endif
