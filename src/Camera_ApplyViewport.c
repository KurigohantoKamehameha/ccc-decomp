struct Cam {
    unsigned int flags;
    int x;
    int y;
    int w;
    int h;
    char pad0[0x260 - 0x14];
    float vx, vy, vw, vh;
    float ox, oy;
    float f278, f27C;
    float ow, oh;
};
void *Camera_GetProjection(struct Cam *);
void Gfx_SetProjectionMatrix(void *);
void *Camera_GetView(struct Cam *);
void Gfx_SetViewMatrix(void *);
void sceGuViewport(int, int, int, int);
void guState_08996E08(int);
void Camera_ApplyViewport(struct Cam *c) {
    int dx, dy;
    Gfx_SetProjectionMatrix(Camera_GetProjection(c));
    Gfx_SetViewMatrix(Camera_GetView(c));
    dx = (c->w == 480) ? 0 : (c->w >> 1);
    dy = (c->h == 272) ? 0 : (c->h >> 1);
    {
        float ox = c->ox;
        float oy = c->oy;
        float ow = c->ow;
        float oh = c->oh;
        sceGuViewport(
            (int)((float)(c->x - dx + 2048) + ox),
            (int)((float)(c->y - dy + 2048) + oy),
            (int)((float)c->w + ow),
            (int)((float)c->h + oh)
        );
    }
    c->vx = (float)(c->x - dx + 2048);
    c->vy = (float)(c->y - dy + 2048);
    c->vw = (float)c->w;
    c->vh = (float)c->h;
    if (c->flags & 8) {
        guState_08996E08(6);
    }
}
