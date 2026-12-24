#ifndef GAME_SCRIPT_CONTEXT_H
#define GAME_SCRIPT_CONTEXT_H

#include "game/vec.h"

struct Actor;
struct FieldObj;

typedef struct ScriptContext {
    void *persistent;
    void *save;
    void *state;
    struct Actor *actor;
    void *f10;
    void *f14;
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
