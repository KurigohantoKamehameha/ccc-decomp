#include "game/effect.h"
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
extern void Trail_Draw(int, unsigned char, ParticleNode *, int, void *, float, float);

void Particle_DrawTrail(Particle *particle, Emitter *emitter, void *pack)
{
    unsigned int texCount = 0;
    Vec3 scale;
    ParticleNode *matrix;
    if (particle->texture >= 0) {
        EffectPack_BindTexture((EffectPack *)pack, particle->texture, 0, emitter->textureWrap);
        texCount = 1;
    }
    if (particle->previousTexture >= 0) {
        EffectPack_BindTexture((EffectPack *)pack, particle->previousTexture, 0, emitter->textureWrap2);
        texCount = (texCount + 1) & 0xFF;
    }
    EffectRender_SetDepthTest(particle, KeyAnim_IsFlag4((KeyAnim *)particle->textureAnim));
    if (g_EffectTexCount != texCount)
        g_EffectTexCount = texCount;
    scale = particle->scale;
    matrix = (ParticleNode *)ParticlePool_GetMatrix(particle->node);
    int zoom = (unsigned int)(((Effect *)EffectContext_GetEffect())->flags & 4) >> 2;
    if (zoom) {
        scale.x *= ((Effect *)EffectContext_GetEffect())->scale.x;
        scale.y *= ((Effect *)EffectContext_GetEffect())->scale.y;
    }
    Trail_Draw((int)particle->model, (int)scale.z, matrix, texCount, matrix->color, scale.y, scale.x);
}
}
