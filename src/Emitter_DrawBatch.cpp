#include "game/emitter.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/particle.h"

extern "C" {
extern Particle *ParticleList_First(int *);
extern Particle *ParticleList_Next(int *);
extern void sceGuTexOffset(float, float);
extern void sceGuSetMatrix(int, Mat4 *);
extern void EffectPack_BindTexture(void *, int, int, int);
extern int KeyAnim_IsFlag4(void *);
extern void EffectRender_SetDepthTest(Particle *, int);
extern void *sceGuGetMemory(int);
extern void sceVfpuMemcpy(void *, const void *, int);
extern void sceGuEnable(int);
extern void sceGuDrawArrayN(int, int, int, int, const void *, const void *);
extern void sceGuDisable(int);

void Emitter_DrawBatch(Emitter *b, void *dst)
{
    Mat4 m;
    int n;
    int size;
    void *v;
    Particle *s = ParticleList_First(((int *)&b->particles));
    n = b->quadCount;
    sceGuTexOffset(0.0f, 0.0f);
    Vfpu_Mat4Identity(&m);
    sceGuSetMatrix(2, &m);
    size = n * 0x60;
    if (s->texture >= 0)
        EffectPack_BindTexture(dst, s->texture, 0, b->textureWrap);
    EffectRender_SetDepthTest(s, KeyAnim_IsFlag4(&s->textureAnim));
    if (s->texture >= 0) {
        v = sceGuGetMemory(size);
        sceVfpuMemcpy(v, b->quads, size);
        sceGuEnable(9);
        sceGuDrawArrayN(4, 0x19F, 4, n, 0, v);
        sceGuDisable(9);
    } else {
        v = sceGuGetMemory(size);
        sceVfpuMemcpy(v, b->quads, size);
        sceGuDrawArrayN(4, 0x19F, 4, n, 0, v);
    }
    for (s = ParticleList_First(((int *)&b->particles)); s; s = ParticleList_Next(((int *)&b->particles)))
        s->flags &= ~0x10;
}
}
