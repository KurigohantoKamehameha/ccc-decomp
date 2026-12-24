#include "game/vec.h"
#include "game/camera.h"
extern "C" void Camera_BuildView(Camera *);

extern "C" float *Camera_GetView(Camera *c)
{
    if (c->dirty & 2) {
        Camera_BuildView(c);
        c->dirty = (c->dirty & ~2) | 0x44;
    }
    return c->view;
}
