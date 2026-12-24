#include "game/vec.h"
#include "game/camera.h"

extern "C" void Camera_SetWidth(Camera *c, int v)
{
    c->width = v;
    c->dirty |= 1;
}
