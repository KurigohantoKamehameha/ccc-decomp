#ifndef GAME_KEY_ANIM_H
#define GAME_KEY_ANIM_H

#include "game/vec.h"

typedef struct KeyAnim {
    float time;
    signed char flags;
    unsigned char key;
    char pad6[0x2];
} KeyAnim;

typedef struct AnimKey {
    unsigned short frame;
    signed char jump;
    signed char curve;
} AnimKey;

typedef struct PosKeyAnim {
    float time;
    signed char flags;
    unsigned char key;
    char pad6[0x2];
    Vec3 position;
} PosKeyAnim;

typedef struct ShapeKeyAnim {
    float time;
    signed char flags;
    unsigned char key;
    char pad6[0x2];
    Vec3 size;
    Vec3 rotation;
} ShapeKeyAnim;

typedef struct DirKeyAnim {
    float time;
    signed char flags;
    unsigned char key;
    char pad6[0x2];
    Vec3 direction;
    float spreadAngle;
    float spreadRandom;
} DirKeyAnim;

typedef struct RateKeyAnim {
    float time;
    signed char flags;
    unsigned char key;
    char pad6[0x2];
    float interval;
    unsigned short count;
    char padE[0x2];
} RateKeyAnim;

#endif
