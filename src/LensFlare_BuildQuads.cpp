#include "game/gfx_vertex.h"
#include "game/vec.h"

extern "C" {
struct Sub10 {
    char pad0[0xA];
    unsigned short g;
    unsigned short b;
    unsigned short a;
};

struct Sub20 {
    float f00;
    float f04;
    float w;
    float h;
};

struct Obj4EF {
    int f00;
    int f04;
    void *shapeKeys;
    char pad0C[0x1C];
    void *colorKeys;
};

struct Quad {
    struct TexVertex v[4];
};

struct Global4EF {
    char pad0[0x38C];
    float rotation;
};
extern struct Global4EF g_EffectWorkBuffer;
void *KeyAnim_GetKey(void *, int, int);
void Vfpu_Mat4Identity(struct Mat4 *);
void sceVfpuMatrix4RotZ(struct Mat4 *, struct Mat4 *, float);
void sceKernelDcacheWritebackRange(void *, int);

void LensFlare_BuildQuads(struct Quad *a0, unsigned int *a1, int a2, struct Vec3 *a3, struct Obj4EF *t0)
{
    int i;
    float half = 0.5f;
    i = 0;
    if (i < a2) {
        struct Global4EF *d = &g_EffectWorkBuffer;
        unsigned int *c = a1;
        struct Quad *q = a0;
        struct Vec3 *w = a3;
        do {
            struct Sub10 *p10 = (struct Sub10 *)KeyAnim_GetKey(t0->colorKeys, 0x10, i);
            struct Sub20 *p20 = (struct Sub20 *)KeyAnim_GetKey(t0->shapeKeys, 0x20, i);
            float hw = half * p20->w;
            float hh = half * p20->h;
            struct Mat4 m;
            unsigned int col;
            Vfpu_Mat4Identity(&m);
            sceVfpuMatrix4RotZ(&m, &m, d->rotation);
            col = (p10->g << 8) | p10->a;
            col |= (p10->a << 24);
            col |= (p10->b << 16);
            *c = col;
            q->v[0].u = 0.0f;
            q->v[0].v = 0.0f;
            q->v[0].x = w->x - hw;
            q->v[0].y = w->y - hh;
            q->v[0].z = 0.0f;
            q->v[1].u = 0.0f;
            q->v[1].v = 1.0f;
            q->v[1].x = w->x - hw;
            q->v[1].y = w->y + hh;
            q->v[1].z = 0.0f;
            q->v[2].u = 1.0f;
            q->v[2].v = 0.0f;
            q->v[2].x = w->x + hw;
            q->v[2].y = w->y - hh;
            q->v[2].z = 0.0f;
            q->v[3].u = 1.0f;
            q->v[3].v = 1.0f;
            q->v[3].x = w->x + hw;
            q->v[3].y = w->y + hh;
            q->v[3].z = 0.0f;
            sceKernelDcacheWritebackRange(a0[i].v, 0x50);
            c++;
            w++;
            q++;
            i++;
        } while (i < a2);
    }
}
}
