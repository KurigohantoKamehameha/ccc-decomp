#include "game/vec.h"
#include "game/game_camera.h"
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
extern Data967 *g_CameraParams;
extern GameCamera *g_Camera;
void GameCamera_SetFov(float, GameCamera *);
void *Actor_FindByKind(int);
float Actor_GetYaw(void *);
void GameCamera_SetRoll(GameCamera *, float);
void FieldScene_ResetCamera(int *obj) {
    Vec3WA rot;
    void *actor;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    if (g_GameState.f4 & 0x40) {
        g_Camera->smoothDistance = g_Camera->distance = g_CameraParams->f14;
        g_Camera->f398 = g_CameraParams->f18;
        g_Camera->f39C = g_CameraParams->f1C;
        GameCamera_SetFov(g_CameraParams->f24 * 0.017453292f, g_Camera);
    } else {
        g_Camera->smoothDistance = g_Camera->distance = g_CameraParams->f0;
        g_Camera->f398 = g_CameraParams->f4;
        g_Camera->f39C = g_CameraParams->f8;
        GameCamera_SetFov(g_CameraParams->f10 * 0.017453292f, g_Camera);
    }
    g_Camera->actorKind = 0;
    g_Camera->flags |= 0x20;
    g_Camera->yawMin = 0.0f;
    g_Camera->yawMax = 360.0f;
    g_Camera->flags |= 0x20;
    actor = Actor_FindByKind(0);
    if (actor) {
        rot.y = Actor_GetYaw(actor) + 3.1415927f;
    }
    g_Camera->angles = rot;
    GameCamera_SetRoll(g_Camera, 0.0f);
    g_Camera->flags = 2;
    obj[0x6C / 4] = 0;
}
