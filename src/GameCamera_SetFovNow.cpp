#include "game/camera_funcs.h"
#include "game/game_camera_funcs.h"

void GameCamera_SetFovNow(int p0, float arg1)
{
    GameCamera_SetFov((GameCamera *)p0, arg1);
    GameCamera_StepFov((GameCamera *)p0);
    Camera_BuildProjection((Camera *)(p0 + 80));
}
