#include "game/vec.h"

struct Mtx4 {
    int m[16];
};
struct Global211 {
    char pad0[0x1C];
    int f1C;
    struct Vec3W f20;
    struct Vec3W f30;
    struct Mtx4 f40;
    int f80;
    int f84;
    int f88;
};
struct Obj211 {
    char pad0[0xC];
    float f0C;
    char pad10[0x80];
    short f90;
    char pad92[0x76];
    struct Vec3 f108;
    struct Vec3 f114;
    char pad120[0x44];
    int f164;
};
extern struct Global211 g_ScriptContext;
void Effect_SetMatrix(struct Obj211 *, struct Mtx4 *);
void FieldObj_ApplySpawnParams(struct Obj211 *a0) {
    struct Vec3W z;
    struct Mtx4 m;
    if (g_ScriptContext.f1C & 1) {
        a0->f108 = *(struct Vec3 *)&g_ScriptContext.f20; a0->f114 = *(struct Vec3 *)&g_ScriptContext.f30;
        g_ScriptContext.f20 = z;
        g_ScriptContext.f30 = z;
        g_ScriptContext.f1C &= ~1;
    } else if (g_ScriptContext.f1C & 2) {
        Effect_SetMatrix(a0, &g_ScriptContext.f40);
        g_ScriptContext.f40 = m;
        g_ScriptContext.f1C &= ~2;
    }
    if (g_ScriptContext.f1C & 8) {
        a0->f164 = g_ScriptContext.f84;
        g_ScriptContext.f84 = -1;
        g_ScriptContext.f1C &= ~8;
    }
    if (g_ScriptContext.f1C & 0x20) {
        a0->f0C = (float)g_ScriptContext.f88;
        g_ScriptContext.f88 = 0;
        g_ScriptContext.f1C &= ~0x20;
    }
    if (g_ScriptContext.f1C & 4) {
        if (g_ScriptContext.f80 & 1) {
            a0->f90 |= 0x4000;
        }
        g_ScriptContext.f80 = 0;
        g_ScriptContext.f1C &= ~4;
    }
}
