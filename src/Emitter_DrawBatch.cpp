#include "game/emitter.h"
#include "game/vec.h"
#include "game/particle.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_render_funcs.h"
#include "game/emitter_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/particle_list_funcs.h"
#include "game/psp_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void Emitter_DrawBatch(Emitter *b, void *dst)
{
    Mat4 m;
    int n;
    int size;
    void *v;
    Particle *s = ParticleList_First((ParticleList *)((int *)&b->particles));
    n = b->quadCount;
    sceGuTexOffset(0.0f, 0.0f);
    Vfpu_Mat4Identity(&m);
    sceGuSetMatrix(2, &m);
    size = n * 0x60;
    if (s->texture >= 0)
        EffectPack_BindTexture((EffectPack *)dst, s->texture, 0, b->textureWrap);
    EffectRender_SetDepthTest(s, KeyAnim_IsFlag4((KeyAnim *)&s->textureAnim));
    if (s->texture >= 0) {
        v = sceGuGetMemory(size);
        sceVfpuMemcpy((unsigned int *)v, (const unsigned int *)b->quads, size);
        sceGuEnable(9);
        sceGuDrawArrayN(4, 0x19F, 4, n, 0, v);
        sceGuDisable(9);
    } else {
        v = sceGuGetMemory(size);
        sceVfpuMemcpy((unsigned int *)v, (const unsigned int *)b->quads, size);
        sceGuDrawArrayN(4, 0x19F, 4, n, 0, v);
    }
    for (s = ParticleList_First((ParticleList *)((int *)&b->particles)); s; s = ParticleList_Next((ParticleList *)((int *)&b->particles)))
        s->flags &= ~0x10;
}
}
