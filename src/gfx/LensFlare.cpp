#include "game/effect_camera_funcs.h"
#include "game/effect_globals.h"
#include "game/force_anim_globals.h"
#include "game/gfx_vertex.h"
#include "game/key_anim_funcs.h"
#include "game/lens_flare_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
void sceKernelDcacheWritebackRange(void *, int);
}

void LensFlare_GetEndPoint(Vec3 *out, const Vec3 *p)
{
    Vec3 d;
    Vec3 c;
    c.x = 240.0f;
    c.y = 136.0f;
    c.z = 0.0f;
    Vfpu_Vec3Sub(&d, &c, (void *)p);
    d.z = 0.0f;
    Vfpu_Vec3Normalize(&d, &d);
    Vfpu_Vec3Scale(out, &d, 552.0f);
    Vfpu_Vec3Add(out, out, (void *)p);
    if (out->x < 0.0f)
        out->x = 0.0f;
    if (out->x > 480.0f)
        out->x = 480.0f;
    if (out->y < 0.0f)
        out->y = 0.0f;
    if (out->y > 272.0f)
        out->y = 272.0f;
}

typedef struct Key {
    unsigned short t;
    char pad[0xE];
    float f;
} Key;

typedef struct Trail {
    char pad[8];
    void *keys;
    char padC[0xC8 - 0xC];
    float limit;
} Trail;

typedef struct Cam {
    char pad[0x38C];
    float shift;
} Cam;

int LensFlare_BuildKeys(Vec3 *out, int n, Trail *trail, Vec3 *from, Vec3 *to)
{
    Vec3 d;
    Vec3 s;
    float x;
    float k;
    int i;
    Key *key;
    LensFlare_GetEndPoint(to, from);
    Vfpu_Vec3Sub(&d, to, from);
    x = from->x;
    if (x < 240.0f) {
        k = D_08A1F750 * 0.5f * (x * 2.0f / 480.0f);
    } else if (x > 240.0f) {
        k = -(D_08A1F750 * 0.5f * (480.0f / x * 2.0f));
    } else {
        k = 0.0f;
    }
    ((Cam *)g_EffectWorkBuffer)->shift = k;
    for (i = 0; i < n; i++) {
        key = (Key *)KeyAnim_GetKey((int)trail->keys, 0x20, i);
        Vfpu_Vec3Scale(&s, &d, key->f);
        Vfpu_Vec3Add(&out[i], from, &s);
        if ((float)key->t >= trail->limit)
            return i + 1;
    }
    return 0;
}

typedef struct D {
    int f0;
    Vec3 pos;
    char p10[0x30];
    unsigned char n;
    char p41[3];
    char list[0x320];
    char tbl[0x2C];
    float sx, sy;
    char p398[4];
    char flags;
} D;

typedef struct O {
    char p[0x4C];
    Vec3 pos;
} O;

void LensFlare_Build(void *o)
{
    D *d = (D *)&g_EffectWorkBuffer;
    Vec3 s = {0.0f, 0.0f, 0.0f};
    Vec3 t;
    char buf[0x78];
    float x, y;
    sceVfpuMemcpy((unsigned int *)&d->pos, (const unsigned int *)(&((O *)o)->pos), sizeof(Vec3));
    EffectCamera_ProjectPoint(&s, &d->pos);
    x = s.x;
    y = s.y;
    d->sx = x;
    d->sy = y;
    d->flags &= ~1;
    if (x < 0.0f || !(x <= 480.0f) || y < 0.0f || !(y <= 272.0f))
        return;
    sceVfpuMemset((unsigned char *)buf, 0, sizeof(buf));
    d->n = LensFlare_BuildKeys((Vec3 *)buf, 10, (Trail *)((O *)o), &s, &t);
    LensFlare_BuildQuads((LensFlareQuad *)d->list, (unsigned int *)d->tbl, d->n, (Vec3 *)buf, (Obj4EF *)((O *)o));
    d->flags |= 1;
}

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

struct LensFlareQuad {
    struct TexVertex v[4];
};

struct Global4EF {
    char pad0[0x38C];
    float rotation;
};

void LensFlare_BuildQuads(LensFlareQuad *a0, unsigned int *a1, int a2, Vec3 *a3, Obj4EF *t0)
{
    int i;
    float half = 0.5f;
    i = 0;
    if (i < a2) {
        struct Global4EF *d = (Global4EF *)&g_EffectWorkBuffer;
        unsigned int *c = a1;
        struct LensFlareQuad *quad = a0;
        struct Vec3 *w = a3;
        do {
            struct Sub10 *p10 = (struct Sub10 *)KeyAnim_GetKey((int)t0->colorKeys, 0x10, i);
            struct Sub20 *p20 = (struct Sub20 *)KeyAnim_GetKey((int)t0->shapeKeys, 0x20, i);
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
            quad->v[0].u = 0.0f;
            quad->v[0].v = 0.0f;
            quad->v[0].x = w->x - hw;
            quad->v[0].y = w->y - hh;
            quad->v[0].z = 0.0f;
            quad->v[1].u = 0.0f;
            quad->v[1].v = 1.0f;
            quad->v[1].x = w->x - hw;
            quad->v[1].y = w->y + hh;
            quad->v[1].z = 0.0f;
            quad->v[2].u = 1.0f;
            quad->v[2].v = 0.0f;
            quad->v[2].x = w->x + hw;
            quad->v[2].y = w->y - hh;
            quad->v[2].z = 0.0f;
            quad->v[3].u = 1.0f;
            quad->v[3].v = 1.0f;
            quad->v[3].x = w->x + hw;
            quad->v[3].y = w->y + hh;
            quad->v[3].z = 0.0f;
            sceKernelDcacheWritebackRange(a0[i].v, 0x50);
            c++;
            w++;
            quad++;
            i++;
        } while (i < a2);
    }
}
