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
            union {
                signed char flags;
                struct {
                    unsigned char firstUpdate : 1;
                    unsigned char endless : 1;
                    unsigned char flag2 : 1;
                    unsigned char flag3 : 1;
                    unsigned char onScreen : 1;
                    unsigned char flag5 : 1;
                    unsigned char fadesIn : 1;
                    unsigned char fadesOut : 1;
                };
            };
            union {
                signed char flags2;
                struct {
                    unsigned char scripted : 1;
                    unsigned char hidesParent : 2;
                    unsigned char blendMode : 2;
                    unsigned char : 3;
                };
            };
        };
        short flags16;
    };
    unsigned short particleLife;
    short id;
    short parentEmitter;
    unsigned char index;
    signed char priority;
    unsigned char timeScaleRandom;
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
