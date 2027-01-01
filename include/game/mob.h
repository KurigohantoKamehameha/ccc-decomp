#ifndef GAME_MOB_H
#define GAME_MOB_H

#include "game/byte_order.h"
#include "game/ref.h"
#include "game/vec.h"

typedef union LayoutColor {
    unsigned int word;
    COLOR_BYTES(rgba);

    struct {
        RGBA_BYTES;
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
    MOB_KEY_GROWS_LEFT = 0x400,
    MOB_KEY_GROWS_RIGHT = 0x800,
    MOB_KEY_GROWS_UP = 0x1000,
    MOB_KEY_GROWS_DOWN = 0x2000,
    MOB_KEY_SEPIA = 0x4000,
    MOB_KEY_GRAY = 0x8000,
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
    REF(struct Script) layout;
    REF(MobKey) keys;
    REF(void) anim;
    int packIndex;
    int animIndex;
    int packCount;
    REF(int) packs;
    int time;
    int step;
    float scale;
    int extraFromKey;
    int extraFrames;
    char pad34[0xC];
    Mat4 matrix;
    Mat4 rootMatrix;
    REF(void) trackEnabled;
    char padC4[0xC];
} Mob;

#endif
