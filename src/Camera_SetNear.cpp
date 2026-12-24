#include "game/vec.h"
#include "game/camera.h"

extern "C" void Camera_SetNear(Camera *c, float v)
{
    c->zNear = v;
    c->dirty |= 1;
}
