#include "game/vec.h"
#include "game/camera.h"
#include "game/camera_funcs.h"

void Camera_SetHeight(Camera *c, int v)
{
    c->height = v;
    c->dirty |= 1;
}
