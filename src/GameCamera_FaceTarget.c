#include "game/actor.h"
#include "game/save.h"

typedef struct {
    char pad00[0x48];
    unsigned int flags;
    char pad4C[0x338];
    float facingAngle;
    char pad388[0x34];
    int targetKind;
} CameraController;

typedef struct {
    char pad00[0x10];
    float normalFov;
    char pad14[0x10];
    float specialFov;
} CameraParameters;

typedef struct CameraSystem CameraSystem;

extern const CameraParameters *g_CameraParams;
extern CameraSystem *g_Camera;
extern float Actor_GetYaw(Actor *);
extern void GameCamera_SetFov(CameraSystem *, float);

void GameCamera_FaceTarget(CameraController *controller)
{
    Actor *target = Actor_FindByKind(controller->targetKind);
    float degreesToRadians = 0.017453292f;
    if (target) {
        controller->facingAngle = Actor_GetYaw(target) + 3.14159265f;
    }
    if (g_GameState.flags & 0x40) {
        GameCamera_SetFov(g_Camera, g_CameraParams->specialFov * degreesToRadians);
    } else {
        GameCamera_SetFov(g_Camera, g_CameraParams->normalFov * degreesToRadians);
    }
    controller->flags |= 0x22;
}
