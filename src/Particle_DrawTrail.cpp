#include "game/vec.h"
#include "game/particle.h"
#include "game/emitter.h"
#include "game/effect_render_funcs.h"
#include "game/particle_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/effect_pack_funcs.h"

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

extern unsigned char g_EffectTexCount;
extern Cam *EffectContext_GetEffect(void);
extern void Trail_Draw(int, unsigned char, Img *, int, void *, float, float);

void Particle_DrawTrail(Particle *s, Emitter *c, void *dst)
{
    unsigned int n = 0;
    Vec3 v;
    Img *img;
    if (s->texture >= 0) {
        EffectPack_BindTexture((EffectPack *)dst, s->texture, 0, c->textureWrap);
        n = 1;
    }
    if (s->previousTexture >= 0) {
        EffectPack_BindTexture((EffectPack *)dst, s->previousTexture, 0, c->textureWrap2);
        n = (n + 1) & 0xFF;
    }
    EffectRender_SetDepthTest(s, KeyAnim_IsFlag4((KeyAnim *)((char *)s + 0xC0)));
    if (g_EffectTexCount != n)
        g_EffectTexCount = n;
    v = s->scale;
    img = (Img *)ParticlePool_GetMatrix(s->node);
    int zoom = (unsigned int)(EffectContext_GetEffect()->flags & 4) >> 2;
    if (zoom) {
        v.x *= EffectContext_GetEffect()->sx;
        v.y *= EffectContext_GetEffect()->sy;
    }
    Trail_Draw((int)s->model, (int)v.z, img, n, &img->color, v.y, v.x);
}
}
