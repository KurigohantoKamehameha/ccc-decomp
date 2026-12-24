#include "game/actor.h"
#include "game/save.h"
#include "game/game_camera.h"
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

void GameCamera_FaceTarget(GameCamera *controller)
{
    Actor *target = Actor_FindByKind(controller->actorKind);
    float degreesToRadians = 0.017453292f;
    if (target) {
        controller->angles.y = Actor_GetYaw(target) + 3.14159265f;
    }
    if (g_GameState.flags & 0x40) {
        GameCamera_SetFov(g_Camera, g_CameraParams->specialFov * degreesToRadians);
    } else {
        GameCamera_SetFov(g_Camera, g_CameraParams->normalFov * degreesToRadians);
    }
    controller->flags |= 0x22;
}
