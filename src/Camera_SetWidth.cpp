#include "game/vec.h"
#include "game/camera.h"
#include "game/camera_funcs.h"

void Camera_SetWidth(Camera *c, int v)
{
    c->width = v;
    c->dirty |= 1;
}
