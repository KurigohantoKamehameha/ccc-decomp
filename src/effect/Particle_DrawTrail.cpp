#include "game/vec.h"
#include "game/effect_context_funcs.h"
#include "game/particle.h"
#include "game/emitter.h"
#include "game/effect_render_funcs.h"
#include "game/particle_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_globals.h"

extern "C" {
typedef struct Cam {
    char pad[0x90];
    short flags;
    char pad92[0x120 - 0x92];
    float sx, sy;
} Cam;

typedef struct Img {
    char pad[0x40];
    int color;
} Img;

extern void Trail_Draw(int, unsigned char, Img *, int, void *, float, float);

void Particle_DrawTrail(Particle *particle, Emitter *emitter, void *dst)
{
    unsigned int n = 0;
    Vec3 v;
    Img *img;
    if (particle->texture >= 0) {
        EffectPack_BindTexture((EffectPack *)dst, particle->texture, 0, emitter->textureWrap);
        n = 1;
    }
    if (particle->previousTexture >= 0) {
        EffectPack_BindTexture((EffectPack *)dst, particle->previousTexture, 0, emitter->textureWrap2);
        n = (n + 1) & 0xFF;
    }
    EffectRender_SetDepthTest(particle, KeyAnim_IsFlag4((KeyAnim *)((char *)particle + 0xC0)));
    if (g_EffectTexCount != n)
        g_EffectTexCount = n;
    v = particle->scale;
    img = (Img *)ParticlePool_GetMatrix(particle->node);
    int zoom = (unsigned int)(((Cam *)EffectContext_GetEffect())->flags & 4) >> 2;
    if (zoom) {
        v.x *= ((Cam *)EffectContext_GetEffect())->sx;
        v.y *= ((Cam *)EffectContext_GetEffect())->sy;
    }
    Trail_Draw((int)particle->model, (int)v.z, img, n, &img->color, v.y, v.x);
}
}
