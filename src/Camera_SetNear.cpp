#include "game/vec.h"
#include "game/camera.h"
#include "game/camera_funcs.h"

void Camera_SetNear(Camera *c, float v)
{
    c->zNear = v;
    c->dirty |= 1;
}
