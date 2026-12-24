#include "game/game_camera.h"
#include "game/camera_funcs.h"
#include "game/game_camera_funcs.h"

Mat4 *GameCamera_GetInverseRotation(GameCamera *camera)
{
    return Camera_GetInverseRotation(&camera->camera);
}
