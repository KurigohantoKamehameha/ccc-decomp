#include "game/vec.h"

extern "C" {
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

extern D g_EffectWorkBuffer;
void *sceVfpuMemcpy(void *, const void *, int);
void *sceVfpuMemset(void *, int, int);
Vec3 *EffectCamera_ProjectPoint(Vec3 *, Vec3 *);
int LensFlare_BuildKeys(void *, int, O *, Vec3 *, Vec3 *);
void LensFlare_BuildQuads(void *, void *, int, void *, O *);

void LensFlare_Build(void *o)
{
    D *d = &g_EffectWorkBuffer;
    Vec3 s = {0.0f, 0.0f, 0.0f};
    Vec3 t;
    char buf[0x78];
    float x, y;
    sceVfpuMemcpy(&d->pos, &((O *)o)->pos, sizeof(Vec3));
    EffectCamera_ProjectPoint(&s, &d->pos);
    x = s.x;
    y = s.y;
    d->sx = x;
    d->sy = y;
    d->flags &= ~1;
    if (x < 0.0f || !(x <= 480.0f) || y < 0.0f || !(y <= 272.0f))
        return;
    sceVfpuMemset(buf, 0, sizeof(buf));
    d->n = LensFlare_BuildKeys(buf, 10, (O *)o, &s, &t);
    LensFlare_BuildQuads(d->list, d->tbl, d->n, buf, (O *)o);
    d->flags |= 1;
}
}
