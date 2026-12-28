#ifndef GAME_VALUE_ANIMS_H
#define GAME_VALUE_ANIMS_H

#include "game/vec.h"

#include "game/key_anim.h"

enum KeyAnimOption {
    TEXTURE_ANIM_DEPTH_TEST = KEY_ANIM_OPTION,
    SCALE_ANIM_SCALED = KEY_ANIM_OPTION,
    FORCE_ANIM_ACCELERATES = KEY_ANIM_OPTION
};

typedef struct TextureKeyAnim {
    float time;
    signed char flags;
    unsigned char key;
    char pad6[0x2];
    short texture;
    short previousTexture;
} TextureKeyAnim;

typedef struct ScaleKeyAnim {
    float time;
    signed char flags;
    unsigned char key;
    char pad6[0x2];
    Vec3 scale;
    Vec3 baseScale;
} ScaleKeyAnim;

typedef struct SpeedKeyAnim {
    float time;
    signed char flags;
    unsigned char key;
    char pad6[0x2];
    float speed;
    float baseSpeed;
} SpeedKeyAnim;

typedef struct RotKeyAnim {
    float time;
    signed char flags;
    unsigned char key;
    char pad6[0x2];
    float scale;
    Vec3 velocity;
    Vec3 angles;
} RotKeyAnim;

typedef struct ColorKeyAnim {
    float time;
    signed char flags;
    unsigned char key;
    char pad6[0xA];
    float r;
    float g;
    float b;
    float a;
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char alpha;
} ColorKeyAnim;

typedef struct ForceKeyAnim {
    float time;
    signed char flags;
    unsigned char key;
    char pad6[0x2];
    Vec3 force;
    float strength;
    float angle;
    float strengthScale;
} ForceKeyAnim;

typedef struct VecKey {
    unsigned short frame;
    char jump;
    char curve;
    int tag;
    Vec3 value;
} VecKey;

typedef struct FloatKey {
    unsigned short frame;
    char jump;
    char curve;
    int tag;
    float value;
} FloatKey;

typedef struct ForceKey {
    unsigned short frame;
    char jump;
    char curve;
    int tag;
    Vec3 force;
    float strength;
} ForceKey;

typedef struct ColorKey {
    unsigned short frame;
    char jump;
    char curve;
    int tag;
    unsigned short r;
    unsigned short g;
    unsigned short b;
    unsigned short a;
} ColorKey;

typedef struct TextureKey {
    unsigned short frame;
    char jump;
    signed char flags;
    int tag;
    short texture;
    short previousTexture;
} TextureKey;

#endif
