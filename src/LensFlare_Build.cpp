#include "game/vec.h"
#include "game/effect_camera_funcs.h"
#include "game/lens_flare_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/effect_globals.h"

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
}
