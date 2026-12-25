#include "game/vec.h"
#include "game/game_camera.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"
#include "game/field_scene_funcs.h"
#include "game/camera_globals.h"
#include "game/camera_params.h"

extern "C" {
typedef struct Data967 {
    float fieldDistance;
    float fieldEyeHeight;
    float fieldTargetHeight;
    float fieldTurnSpeed;
    float fieldFov;
    float dungeonDistance;
    float dungeonEyeHeight;
    float dungeonTargetHeight;
    float dungeonTurnSpeed;
    float dungeonFov;
} Data967;

extern struct {
    int pauseMode;
    int flags;
} g_GameState;

void GameCamera_SetFov(float, GameCamera *);
void GameCamera_SetRoll(GameCamera *, float);

void FieldScene_ResetCamera(FieldScene *obj)
{
    Vec3WA rot;
    void *actor;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    if (g_GameState.flags & GAME_DUNGEON) {
        g_Camera->smoothDistance = g_Camera->distance = g_CameraParams->dungeonDistance;
        g_Camera->eyeHeight = g_CameraParams->dungeonEyeHeight;
        g_Camera->targetHeight = g_CameraParams->dungeonTargetHeight;
        GameCamera_SetFov(g_CameraParams->dungeonFov * 0.017453292f, g_Camera);
    } else {
        g_Camera->smoothDistance = g_Camera->distance = g_CameraParams->fieldDistance;
        g_Camera->eyeHeight = g_CameraParams->fieldEyeHeight;
        g_Camera->targetHeight = g_CameraParams->fieldTargetHeight;
        GameCamera_SetFov(g_CameraParams->fieldFov * 0.017453292f, g_Camera);
    }
    g_Camera->actorKind = 0;
    g_Camera->flags |= 0x20;
    g_Camera->yawMin = 0.0f;
    g_Camera->yawMax = 360.0f;
    g_Camera->flags |= 0x20;
    actor = Actor_FindByKind(0);
    if (actor) {
        rot.y = Actor_GetYaw((Actor *)actor) + 3.1415927f;
    }
    g_Camera->angles = rot;
    GameCamera_SetRoll(g_Camera, 0.0f);
    g_Camera->flags = 2;
    ((int *)obj)[0x6C / 4] = 0;
}
}
