#include "game/vec.h"
#include "game/camera.h"
#include "game/camera_funcs.h"

void *Camera_GetView(Camera *c)
{
    if (c->dirty & 2) {
        Camera_BuildView(c);
        c->dirty = (c->dirty & ~2) | 0x44;
    }
    return c->view;
}
