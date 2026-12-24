#include "game/actor_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/shadow_funcs.h"
#include "game/camera_globals.h"

extern "C" {

void Actor_DrawShadow(Actor *actor)
{
    Actor *self = actor;
    float v =
        ((self->model.color & 0xFF) + (self->model.color >> 8 & 0xFF) + (self->model.color >> 16 & 0xFF)) / 450.0f;
    if (v > 1.0f)
        v = 1.0f;
    float alpha;
    int *c = (int *)BgField_GetLight();
    if (c)
        alpha = (unsigned int)(c[12] >> 24 & 0xFF) / 255.0f;
    GameCamera_ApplyViewport((GameCamera *)((char *)g_Camera), 0);
    Shadow_DrawOnGround((Shadow *)self->effect, (CollisionMesh *)BgField_GetShadowCollision(), (int *)BgField_GetShadowSeen(), (int)(((char *)g_Camera) + 0x50),
        &self->right, self->model.alpha / 255.0f * alpha * (v * v));
}
}
