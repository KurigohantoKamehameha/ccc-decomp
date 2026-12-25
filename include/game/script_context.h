#ifndef GAME_SCRIPT_CONTEXT_H
#define GAME_SCRIPT_CONTEXT_H

#include "game/vec.h"

struct Actor;
struct GameState;
struct Save;
struct FieldObj;

typedef struct ScriptContext {
    void *persistent;
    struct Save *save;
    struct GameState *state;
    struct Actor *actor;
    struct Actor *target;
    struct Actor *leader;
    struct FieldObj *object;
    unsigned int effectFlags;
    Vec3W effectPosition;
    Vec3W effectRotation;
    Mat4 effectMatrix;
    unsigned int effectOptions;
    int effectKey;
    int effectTime;
    void *extData;
    int spawnVariant;
    unsigned char eventActive;
    char pad95[0x3];
} ScriptContext;

#endif
