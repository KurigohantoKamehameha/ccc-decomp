#include "game/vec.h"

typedef struct {
    int pad0[0x12];
    int f48;
    int pad4C[0xCD];
    Vec3WA f380;
    float f390;
    float f394;
    float f398;
    float f39C;
    int pad3A0[2];
    float f3A8;
    float f3AC;
    int pad3B0[3];
    int f3BC;
} Cam967;
typedef struct {
    float f0;
    float f4;
    float f8;
    float fC;
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
    float f24;
} Data967;
extern struct {
    int f0;
    int f4;
} g_GameState;
extern Data967 *D_08B64370;
extern Cam967 *g_Camera;
void func_0882C544(float, Cam967 *);
void *Actor_FindByKind(int);
float Actor_GetYaw(void *);
void func_0882E114(Cam967 *, float);
void FieldScene_ResetCamera(int *obj) {
    Vec3WA rot;
    void *actor;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    if (g_GameState.f4 & 0x40) {
        g_Camera->f394 = g_Camera->f390 = D_08B64370->f14;
        g_Camera->f398 = D_08B64370->f18;
        g_Camera->f39C = D_08B64370->f1C;
        func_0882C544(D_08B64370->f24 * 0.017453292f, g_Camera);
    } else {
        g_Camera->f394 = g_Camera->f390 = D_08B64370->f0;
        g_Camera->f398 = D_08B64370->f4;
        g_Camera->f39C = D_08B64370->f8;
        func_0882C544(D_08B64370->f10 * 0.017453292f, g_Camera);
    }
    g_Camera->f3BC = 0;
    g_Camera->f48 |= 0x20;
    g_Camera->f3A8 = 0.0f;
    g_Camera->f3AC = 360.0f;
    g_Camera->f48 |= 0x20;
    actor = Actor_FindByKind(0);
    if (actor) {
        rot.y = Actor_GetYaw(actor) + 3.1415927f;
    }
    g_Camera->f380 = rot;
    func_0882E114(g_Camera, 0.0f);
    g_Camera->f48 = 2;
    obj[0x6C / 4] = 0;
}
