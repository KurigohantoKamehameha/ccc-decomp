#include "game/actor.h"

extern "C" {

extern char *g_Camera;
int *BgField_GetLight(void);
void GameCamera_ApplyViewport(void *, int);
int BgField_GetShadowCollision(void);
int BgField_GetShadowSeen(void);
void Shadow_DrawOnGround(void *, int, int, void *, void *, float);
void Actor_DrawShadow(Actor *actor)
{
    Actor *self = actor;
    float v = ((self->resource.color & 0xFF) + (self->resource.color >> 8 & 0xFF) + (self->resource.color >> 16 & 0xFF)) / 450.0f;
    if (v > 1.0f)
        v = 1.0f;
    float alpha;
    int *c = BgField_GetLight();
    if (c)
        alpha = (unsigned int)(c[12] >> 24 & 0xFF) / 255.0f;
    GameCamera_ApplyViewport(g_Camera, 0);
    Shadow_DrawOnGround(self->effect, BgField_GetShadowCollision(), BgField_GetShadowSeen(), g_Camera + 0x50, ((char *)&self->right), self->resource.alpha / 255.0f * alpha * (v * v));
}
}
