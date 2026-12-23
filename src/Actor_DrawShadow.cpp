extern "C" {
struct S { char p[0x1E0]; char m1E0[0x354]; unsigned char f534; char q[0x9B]; int color; char r[0x338]; void *f90C; };
extern char *g_Camera;
int *BgField_GetLight(void);
void GameCamera_ApplyViewport(void *, int);
int BgField_GetShadowCollision(void);
int BgField_GetShadowSeen(void);
void Shadow_DrawOnGround(void *, int, int, void *, void *, float);
void Actor_DrawShadow(S *s)
{
    S *self = s;
    float v = ((self->color & 0xFF) + (self->color >> 8 & 0xFF) + (self->color >> 16 & 0xFF)) / 450.0f;
    if (v > 1.0f)
        v = 1.0f;
    float alpha;
    int *c = BgField_GetLight();
    if (c)
        alpha = (unsigned int)(c[12] >> 24 & 0xFF) / 255.0f;
    GameCamera_ApplyViewport(g_Camera, 0);
    Shadow_DrawOnGround(self->f90C, BgField_GetShadowCollision(), BgField_GetShadowSeen(), g_Camera + 0x50, self->m1E0, self->f534 / 255.0f * alpha * (v * v));
}
}
