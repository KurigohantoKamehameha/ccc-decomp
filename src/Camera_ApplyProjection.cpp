#include "game/camera_funcs.h"
#include "game/gfx_funcs.h"

void Camera_ApplyProjection(void *c)
{
    Gfx_SetProjectionMatrix(Camera_GetProjection((Camera *)c));
}
