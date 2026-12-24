#include "game/actor_funcs.h"
#include "game/save.h"
#include "game/game_camera.h"
#include "game/game_flags.h"
#include "game/game_camera_funcs.h"
#include "game/camera_globals.h"
#include "game/camera_params.h"

extern "C" {
typedef struct CameraParameters
{
    char pad00[0x10];
    float fieldFov;
    char pad14[0x10];
    float dungeonFov;
} CameraParameters;

typedef struct CameraSystem CameraSystem;

void GameCamera_FaceTarget(GameCamera *controller)
{
    Actor *target = Actor_FindByKind(controller->actorKind);
    float degreesToRadians = 0.017453292f;
    if (target) {
        controller->angles.y = Actor_GetYaw(target) + 3.14159265f;
    }
    if (g_GameState.flags & GAME_DUNGEON) {
        GameCamera_SetFov((GameCamera *)((CameraSystem *)g_Camera), g_CameraParams->dungeonFov * degreesToRadians);
    } else {
        GameCamera_SetFov((GameCamera *)((CameraSystem *)g_Camera), g_CameraParams->fieldFov * degreesToRadians);
    }
    controller->flags |= 0x22;
}
}
