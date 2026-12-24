#include "game/particle.h"
#include "game/emitter.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_render_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/particle_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/effect_globals.h"
#include "game/effect_render_globals.h"

extern "C" {

void Particle_DrawQuad(Particle *p0, Emitter *p1, void *p2)
{
    unsigned int n = 0;
    int m = 0;
    int k;
    if (p0->texture >= 0) {
        EffectPack_BindTexture((EffectPack *)p2, p0->texture, 0, p1->textureWrap);
        n = 1;
    }
    if (p0->previousTexture >= 0) {
        if (n == 0)
            m = 1;
        n = (n + 1) & 0xFF;
    }
    EffectRender_SetDepthTest(p0, KeyAnim_IsFlag4((KeyAnim *)(&((signed char *)&p0->matrix)[0xC0])));
    if (g_EffectTexCount != n)
        g_EffectTexCount = n;
    if (D_08AF08B0 != m)
        D_08AF08B0 = m;
    k = ParticlePool_GetMatrix(p0->node);
    Particle_DrawShape(p0, n, p0->node & 0xFFFF, (void *)k);
}
}
