#include "game/vec.h"
#include "game/camera.h"

extern "C" void Camera_SetFov(Camera *c, float v)
{
    c->fov = v;
    c->dirty |= 1;
}
