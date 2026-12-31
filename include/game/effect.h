#ifndef GAME_EFFECT_H
#define GAME_EFFECT_H

#include "game/ref.h"
#include "game/vec.h"

enum EffectFlag {
    EFFECT_HAS_POSITION = 1,
    EFFECT_HAS_ROTATION = 2,
    EFFECT_HAS_SCALE = 4,
    EFFECT_TINTED = 0x10,
    EFFECT_HAS_MATRIX = 0x20,
    EFFECT_KEEPS_MATRIX = 0x40,
    EFFECT_DELETED_AT_END = 0x100,
    EFFECT_ENDING = 0x200,
    EFFECT_VISIBLE = 0x400,
    EFFECT_PAUSED = 0x2000,
    EFFECT_DRAWN_BACK = 0x4000,
    EFFECT_DRAWN_OVERLAY = 0x8000
};

enum EffectCallbackFlag {
    EFFECT_CALLBACK_AFTER_UPDATE = 1
};

enum EffectBoneFlag {
    EFFECT_PLACED_ON_BONE = 1
};

// The FIELD modes do nearly the same as the ones without it, with code of their own.
enum EffectAttachMode {
    EFFECT_ATTACH_MOVE_PARTICLES = 2,
    EFFECT_ATTACH_FOLLOW_ACTOR,
    EFFECT_ATTACH_FOLLOW_BONE,
    EFFECT_ATTACH_PLACE_ONCE,
    EFFECT_ATTACH_FOLLOW_BONE_FIELD,
    EFFECT_ATTACH_MOVE_PARTICLES_FIELD
};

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

typedef struct Effect {
    REF(void) data;
    REF(void) list;
    REF(struct EffectPack) pack;
    float time;
    Mat4 world;
    Mat4 local;
    short flags;
    short trackIds[32];
    unsigned char trackCount;
    char padD3[0x1];
    int tag;
    REF(EffectLightList) lights;
    REF(void) updateCallback;
    REF(void) drawCallback;
    REF(void) updateArg;
    int drawArg;
    int bone;
    REF(void) target;
    unsigned short boneFlags;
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
