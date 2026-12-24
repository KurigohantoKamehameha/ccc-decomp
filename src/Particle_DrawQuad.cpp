#include "game/particle.h"
#include "game/emitter.h"

extern "C" {
extern unsigned char g_EffectTexCount;
extern int D_08AF08B0;
void EffectPack_BindTexture(void *, int, int, int);
int KeyAnim_IsFlag4(void *);
void EffectRender_SetDepthTest(Particle *, int);
int ParticlePool_GetMatrix(int);
void Particle_DrawShape(Particle *, int, int, int);

void Particle_DrawQuad(Particle *p0, Emitter *p1, void *p2)
{
    unsigned int n = 0;
    int m = 0;
    int k;
    if (p0->texture >= 0) {
        EffectPack_BindTexture(p2, p0->texture, 0, p1->textureWrap);
        n = 1;
    }
    if (p0->previousTexture >= 0) {
        if (n == 0)
            m = 1;
        n = (n + 1) & 0xFF;
    }
    EffectRender_SetDepthTest(p0, KeyAnim_IsFlag4(&((signed char *)&p0->matrix)[0xC0]));
    if (g_EffectTexCount != n)
        g_EffectTexCount = n;
    if (D_08AF08B0 != m)
        D_08AF08B0 = m;
    k = ParticlePool_GetMatrix(p0->node);
    Particle_DrawShape(p0, n, p0->node & 0xFFFF, k);
}
}
