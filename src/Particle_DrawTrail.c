#include "game/vec.h"

typedef struct Spr { char pad[0xC8]; short a; short b; char padCC[0x100 - 0xCC]; Vec3 pos; char pad10C[0x1A4 - 0x10C]; int layer; char pad1A8[0x23E - 0x1A8]; short id; } Spr;
typedef struct Ctx { char pad[0xF4]; int fF4; int fF8; } Ctx;
typedef struct Cam { char pad[0x90]; short flags; char pad92[0x120 - 0x92]; float sx, sy; } Cam;
typedef struct Img { char pad[0x40]; int f40; } Img;
extern unsigned char D_08AF08AC;
extern void EffectPack_BindTexture(void *, int, int, int);
extern int KeyAnim_IsFlag4(void *);
extern void EffectRender_SetDepthTest(Spr *, int);
extern Img *ParticlePool_GetMatrix(int);
extern Cam *EffectContext_GetEffect(void);
extern void Trail_Draw(int, unsigned char, Img *, int, void *, float, float);
void Particle_DrawTrail(Spr *s, Ctx *c, void *dst)
{
    unsigned int n = 0;
    Vec3 v;
    Img *img;
    if (s->a >= 0) {
        EffectPack_BindTexture(dst, s->a, 0, c->fF4);
        n = 1;
    }
    if (s->b >= 0) {
        EffectPack_BindTexture(dst, s->b, 0, c->fF8);
        n = (n + 1) & 0xFF;
    }
    EffectRender_SetDepthTest(s, KeyAnim_IsFlag4((char *)s + 0xC0));
    if (D_08AF08AC != n)
        D_08AF08AC = n;
    v = s->pos;
    img = ParticlePool_GetMatrix(s->id);
    int zoom = (unsigned int)(EffectContext_GetEffect()->flags & 4) >> 2;
    if (zoom) {
        v.x *= EffectContext_GetEffect()->sx;
        v.y *= EffectContext_GetEffect()->sy;
    }
    Trail_Draw(s->layer, (int)v.z, img, n, &img->f40, v.y, v.x);
}
