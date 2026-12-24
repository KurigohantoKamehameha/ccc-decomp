#include "game/vec.h"
#include "game/camera.h"

extern "C" void Camera_SetHeight(Camera *c, int v)
{
    c->height = v;
    c->dirty |= 1;
}
