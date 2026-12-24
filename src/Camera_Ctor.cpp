#include "game/funcs.h"
#include "game/camera.h"

extern "C" {
void *memset(void *, int, unsigned int);

Camera *Camera_Ctor(Camera *c)
{
    c->dirty = 0;
    c->left = 0;
    c->top = 0;
    {
        char *p = c->f290;
        char *q = c->f2A0;
        c->f2B0 = 0.0f;
        c->f2B4 = 0.0f;
        memset(p, 0, 0x10);
        memset(q, 0, 0x10);
    }
    c->f2C0 = c->f2C4 = c->f2C8 = 1.0f;
    c->roll = 0.0f;
    c->width = 480;
    c->height = 272;
    Camera_SetFov(c, 0.7853982f);
    c->offsetX = c->offsetY = 0.0f;
    c->originWidth = c->originHeight = 0.0f;
    return c;
}
}
