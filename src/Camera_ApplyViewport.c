#include "game/camera.h"

void *Camera_GetProjection(struct Camera *);
void Gfx_SetProjectionMatrix(void *);
void *Camera_GetView(struct Camera *);
void Gfx_SetViewMatrix(void *);
void sceGuViewport(int, int, int, int);
void guState_08996E08(int);
void Camera_ApplyViewport(struct Camera *c) {
    int dx, dy;
    Gfx_SetProjectionMatrix(Camera_GetProjection(c));
    Gfx_SetViewMatrix(Camera_GetView(c));
    dx = (c->width == 480) ? 0 : (c->width >> 1);
    dy = (c->height == 272) ? 0 : (c->height >> 1);
    {
        float ox = c->offsetX;
        float oy = c->offsetY;
        float ow = c->originWidth;
        float oh = c->originHeight;
        sceGuViewport(
            (int)((float)(c->left - dx + 2048) + ox),
            (int)((float)(c->top - dy + 2048) + oy),
            (int)((float)c->width + ow),
            (int)((float)c->height + oh)
        );
    }
    c->viewportX = (float)(c->left - dx + 2048);
    c->viewportY = (float)(c->top - dy + 2048);
    c->viewportWidth = (float)c->width;
    c->viewportHeight = (float)c->height;
    if (c->dirty & 8) {
        guState_08996E08(6);
    }
}
