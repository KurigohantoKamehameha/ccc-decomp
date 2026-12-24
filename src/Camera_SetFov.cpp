#include "game/vec.h"
#include "game/camera.h"
#include "game/camera_funcs.h"

void Camera_SetFov(Camera *c, float v)
{
    c->fov = v;
    c->dirty |= 1;
}
