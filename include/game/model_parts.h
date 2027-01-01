#ifndef GAME_MODEL_PARTS_H
#define GAME_MODEL_PARTS_H

#include "game/byte_order.h"
#include "game/ref.h"
#include "game/vec.h"

enum MaterialCmdsFlag {
    MATERIAL_CMDS_FADED = 1,
    MATERIAL_CMDS_TRANSPARENT = 2,
    MATERIAL_CMDS_TEXTURE_REPLACED = 4
};

enum ModelBoneCmdsType {
    BONE_CMDS_SKIN_MATRICES,
    BONE_CMDS_WORLD_MATRIX
};

enum ModelTweenMode {
    MODEL_TWEEN_OFF,
    MODEL_TWEEN_LINEAR,
    MODEL_TWEEN_EASE_IN,
    MODEL_TWEEN_EASE_OUT,
    MODEL_TWEEN_LOOP,
    MODEL_TWEEN_SLIDE,
    MODEL_TWEEN_PULSE_TO_END,
    MODEL_TWEEN_PULSE_TO_START
};

typedef struct ModelBoneCmds {
    int type;
    REF(unsigned int) commands;
} ModelBoneCmds;

typedef struct BoneTween {
    int mode;
    int time;
    int duration;
    char padC[0x4];
    Vec3W from;
    Vec3W to;
    Vec3W step;
    Vec3W current;
} BoneTween;

typedef struct BoneTweens {
    int f0;
    char pad4[0xC];
    BoneTween position;
    BoneTween scale;
    BoneTween rotation;
} BoneTweens;

typedef struct ModelPartCmds {
    REF(unsigned int) commands;
    REF(unsigned int) end;
    unsigned int flags;
    REF(BoneTweens) tweens;
} ModelPartCmds;

typedef struct UvTween {
    int mode;
    int time;
    int duration;
    char padC[0x4];
    Vec2W current;
    Vec2W from;
    Vec2W to;
    Vec2W step;
    float angleFrom;
    float angleTo;
    float angleStep;
    float angle;
} UvTween;

typedef struct MaterialColorTween {
    int mode;
    int time;
    int duration;
    union {
        int current;
        COLOR_BYTES(currentBytes);
    };
    int from;
    int to;
    int step;
} MaterialColorTween;

typedef struct MaterialTween {
    int f0;
    char pad4[0xC];
    UvTween uv;
    Vec2 offset;
    char pad78[0x8];
    MaterialColorTween color;
    char pad9C[0x4];
} MaterialTween;

typedef struct ModelMaterialCmds {
    REF(unsigned int) commands;
    unsigned int flags;
    REF(MaterialTween) tween;
    unsigned char alpha;
    char padD[0x3];
} ModelMaterialCmds;

#endif
