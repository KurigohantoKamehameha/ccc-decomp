#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/particle.h"
typedef struct Batch { char pad[0xE0]; int list; char padE4[0xEC - 0xE4]; void *verts; unsigned short count; char padF2[2]; int tex; } Batch;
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
extern void func_0899699C(int);
void Emitter_DrawBatch(Batch *b, void *dst)
{
    Mat4 m;
    int n;
    int size;
    void *v;
    Particle *s = ParticleList_First(&b->list);
    n = b->count;
    sceGuTexOffset(0.0f, 0.0f);
    Vfpu_Mat4Identity(&m);
    sceGuSetMatrix(2, &m);
    size = n * 0x60;
    if (s->texture >= 0)
        EffectPack_BindTexture(dst, s->texture, 0, b->tex);
    EffectRender_SetDepthTest(s, KeyAnim_IsFlag4(&s->fC0));
    if (s->texture >= 0) {
        v = sceGuGetMemory(size);
        sceVfpuMemcpy(v, b->verts, size);
        sceGuEnable(9);
        sceGuDrawArrayN(4, 0x19F, 4, n, 0, v);
        func_0899699C(9);
    } else {
        v = sceGuGetMemory(size);
        sceVfpuMemcpy(v, b->verts, size);
        sceGuDrawArrayN(4, 0x19F, 4, n, 0, v);
    }
    for (s = ParticleList_First(&b->list); s; s = ParticleList_Next(&b->list))
        s->flags &= ~0x10;
}
