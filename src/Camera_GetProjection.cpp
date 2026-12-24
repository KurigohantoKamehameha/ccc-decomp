#include "game/vec.h"
#include "game/camera.h"
extern "C" void Camera_BuildProjection(Camera *);

extern "C" float *Camera_GetProjection(Camera *c)
{
    if (c->dirty & 1) {
        Camera_BuildProjection(c);
        c->dirty = (c->dirty & ~1) | 0x40;
    }
    return c->projection;
}
