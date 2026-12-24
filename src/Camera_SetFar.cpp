#include "game/vec.h"
#include "game/camera.h"

extern "C" void Camera_SetFar(Camera *c, float v)
{
    c->zFar = v;
    c->dirty |= 1;
}
