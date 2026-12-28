#ifndef GAME_MOB_H
#define GAME_MOB_H

#include "game/vec.h"

typedef union LayoutColor {
    unsigned int word;
    unsigned char rgba[4];
    struct {
        unsigned char r, g, b, a;
    };
} LayoutColor;

typedef struct MobKey {
    int time;
    float x, y;
    float scaleX, scaleY;
    float rotX, rotY, rotZ;
    int drawOrder;
    int imageIndex;
    LayoutColor color;
    int color2;
    int flags;
} MobKey;

enum MobKeyFlag {
    MOB_KEY_CHANGED = 0x10000
};

enum MobFlag {
    MOB_LOOPS = 1,
    MOB_ENDED = 2,
    MOB_ROOT_MOTION = 4,
    MOB_SCALED = 8,
    MOB_SHARES_KEYS = 0x10,
    MOB_BACKWARDS = 0x20,
    MOB_JUST_LOOPED = 0x40
};

typedef struct Mob {
    unsigned int flags;
    struct Script *layout;
    MobKey *keys;
    void *anim;
    int packIndex;
    int animIndex;
    int packCount;
    int *packs;
    int time;
    int step;
    float scale;
    int extraFromKey;
    int extraFrames;
    char pad34[0xC];
    Mat4 matrix;
    Mat4 rootMatrix;
    void *trackEnabled;
    char padC4[0xC];
} Mob;

#endif
