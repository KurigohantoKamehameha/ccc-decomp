#include "game/vec.h"
#include "game/camera.h"
#include "game/camera_funcs.h"

float *Camera_GetProjection(Camera *c)
{
    if (c->dirty & 1) {
        Camera_BuildProjection(c);
        c->dirty = (c->dirty & ~1) | 0x40;
    }
    return c->projection;
}
