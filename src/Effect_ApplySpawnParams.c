#include "game/vec.h"

struct Mtx4 {
    int m[16];
};
struct Global211 {
    char pad0[0x1C];
    int effectFlags;
    struct Vec3W effectPosition;
    struct Vec3W effectRotation;
    struct Mtx4 effectMatrix;
    int effectOptions;
    int effectKey;
    int effectTime;
};
struct Obj211 {
    char pad0[0xC];
    float time;
    char pad10[0x80];
    short flags;
    char pad92[0x76];
    struct Vec3 position;
    struct Vec3 rotation;
    char pad120[0x44];
    int key2;
};
extern struct Global211 g_ScriptContext;
void Effect_SetMatrix(struct Obj211 *, struct Mtx4 *);
void Effect_ApplySpawnParams(struct Obj211 *a0) {
    struct Vec3W z;
    struct Mtx4 m;
    if (g_ScriptContext.effectFlags & 1) {
        a0->position = *(struct Vec3 *)&g_ScriptContext.effectPosition; a0->rotation = *(struct Vec3 *)&g_ScriptContext.effectRotation;
        g_ScriptContext.effectPosition = z;
        g_ScriptContext.effectRotation = z;
        g_ScriptContext.effectFlags &= ~1;
    } else if (g_ScriptContext.effectFlags & 2) {
        Effect_SetMatrix(a0, &g_ScriptContext.effectMatrix);
        g_ScriptContext.effectMatrix = m;
        g_ScriptContext.effectFlags &= ~2;
    }
    if (g_ScriptContext.effectFlags & 8) {
        a0->key2 = g_ScriptContext.effectKey;
        g_ScriptContext.effectKey = -1;
        g_ScriptContext.effectFlags &= ~8;
    }
    if (g_ScriptContext.effectFlags & 0x20) {
        a0->time = (float)g_ScriptContext.effectTime;
        g_ScriptContext.effectTime = 0;
        g_ScriptContext.effectFlags &= ~0x20;
    }
    if (g_ScriptContext.effectFlags & 4) {
        if (g_ScriptContext.effectOptions & 1) {
            a0->flags |= 0x4000;
        }
        g_ScriptContext.effectOptions = 0;
        g_ScriptContext.effectFlags &= ~4;
    }
}
