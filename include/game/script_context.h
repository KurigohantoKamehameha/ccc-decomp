#ifndef GAME_SCRIPT_CONTEXT_H
#define GAME_SCRIPT_CONTEXT_H

#include "game/vec.h"

struct Actor;
struct GameState;
struct Save;
struct FieldObj;

typedef struct MatrixRows {
    Vec4A right;
    Vec4A up;
    Vec4A forward;
    Vec4A position;
} MatrixRows;

// effectFlags: what the next spawned effect gets, and how the next operation looks an effect up.
enum {
    NEXT_EFFECT_POSITION = 1,
    NEXT_EFFECT_MATRIX = 2,
    NEXT_EFFECT_OPTIONS = 4,
    NEXT_EFFECT_KEY = 8,
    FIND_EFFECT_BY_KEY = 0x10,
    NEXT_EFFECT_TIME = 0x20
};

typedef struct ScriptContext {
    void *persistent;
    struct Save *save;
    struct GameState *state;
    struct Actor *actor;
    struct Actor *target;
    struct Actor *leader;
    struct FieldObj *object;
    unsigned int effectFlags;
    Vec3WA effectPosition;
    Vec3WA effectRotation;
    MatrixRows effectMatrix;
    unsigned int effectOptions;
    int effectKey;
    int effectTime;
    struct LayoutResEntry *extData;
    int spawnVariant;
    unsigned char eventActive;
    char pad95[0x3];
} ScriptContext;

#endif
