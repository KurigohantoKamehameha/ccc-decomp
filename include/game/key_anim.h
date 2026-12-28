#ifndef GAME_KEY_ANIM_H
#define GAME_KEY_ANIM_H

#include "game/vec.h"

// What OPTION turns on depends on the kind of animation, see the names in value_anims.h.
enum KeyAnimFlag {
    KEY_ANIM_ACTIVE = 1,
    KEY_ANIM_NEW_KEY = 2,
    KEY_ANIM_OPTION = 4,
    KEY_ANIM_RANDOM = 8,
    KEY_ANIM_CONSTANT = 0x10
};

enum AnimKeyCurve {
    KEY_CURVE_LINEAR,
    KEY_CURVE_EASE_IN_OUT,
    KEY_CURVE_EASE_IN,
    KEY_CURVE_EASE_OUT,
    KEY_CURVE_EASE_MASK = 0xF,
    KEY_CURVE_SPLINE = 0x10
};

enum AnimKeyFrame {
    KEY_FRAME_END = 0x4000
};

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
