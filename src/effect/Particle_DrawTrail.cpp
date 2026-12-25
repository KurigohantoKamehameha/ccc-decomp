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

void Particle_DrawTrail(Particle *particle, Emitter *emitter, void *pack)
{
    unsigned int texCount = 0;
    Vec3 scale;
    Img *matrix;
    if (particle->texture >= 0) {
        EffectPack_BindTexture((EffectPack *)pack, particle->texture, 0, emitter->textureWrap);
        texCount = 1;
    }
    if (particle->previousTexture >= 0) {
        EffectPack_BindTexture((EffectPack *)pack, particle->previousTexture, 0, emitter->textureWrap2);
        texCount = (texCount + 1) & 0xFF;
    }
    EffectRender_SetDepthTest(particle, KeyAnim_IsFlag4((KeyAnim *)((char *)particle + 0xC0)));
    if (g_EffectTexCount != texCount)
        g_EffectTexCount = texCount;
    scale = particle->scale;
    matrix = (Img *)ParticlePool_GetMatrix(particle->node);
    int zoom = (unsigned int)(((Cam *)EffectContext_GetEffect())->flags & 4) >> 2;
    if (zoom) {
        scale.x *= ((Cam *)EffectContext_GetEffect())->sx;
        scale.y *= ((Cam *)EffectContext_GetEffect())->sy;
    }
    Trail_Draw((int)particle->model, (int)scale.z, matrix, texCount, &matrix->color, scale.y, scale.x);
}
}
