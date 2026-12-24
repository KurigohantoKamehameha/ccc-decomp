#include "game/actor_funcs.h"
#include "game/save.h"
#include "game/game_camera.h"
#include "game/game_flags.h"
#include "game/game_camera_funcs.h"

extern "C" {
typedef struct CameraParameters
{
    char pad00[0x10];
    float fieldFov;
    char pad14[0x10];
    float dungeonFov;
} CameraParameters;

typedef struct CameraSystem CameraSystem;

extern const CameraParameters *g_CameraParams;
extern CameraSystem *g_Camera;

void GameCamera_FaceTarget(GameCamera *controller)
{
    Actor *target = Actor_FindByKind(controller->actorKind);
    float degreesToRadians = 0.017453292f;
    if (target) {
        controller->angles.y = Actor_GetYaw(target) + 3.14159265f;
    }
    if (g_GameState.flags & GAME_DUNGEON) {
        GameCamera_SetFov((GameCamera *)g_Camera, g_CameraParams->dungeonFov * degreesToRadians);
    } else {
        GameCamera_SetFov((GameCamera *)g_Camera, g_CameraParams->fieldFov * degreesToRadians);
    }
    controller->flags |= 0x22;
}
}
