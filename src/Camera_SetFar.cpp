#include "game/vec.h"
#include "game/camera.h"
#include "game/camera_funcs.h"

void Camera_SetFar(Camera *c, float v)
{
    c->zFar = v;
    c->dirty |= 1;
}
