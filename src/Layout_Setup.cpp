#include "game/layout_funcs.h"

extern "C" { void *__vec_new(void *, int, int, void *); LayoutPart *LayoutPart_Ctor(LayoutPart *); LayoutBind *LayoutBind_Ctor(LayoutBind *); }
struct Zero { float x, y, z; int w; Zero(float a, float b, float c) : x(a), y(b), z(c) {} };
void Layout_Setup(Layout *l, int id, int packId, int bank, unsigned char reset, unsigned char shared)
{
    Layout_Release(l);
    Script *script = LayoutRes_GetScript(id, bank, reset, shared);
    if (!script)
        return;
    if (shared == 1) {
        if (!Layout_CreateMob(l, id, packId))
            return;
    } else {
        if (!Layout_CreateMobFromScript(l, script, packId))
            return;
    }
    l->resourceId = id;
    l->resourceId = id;
    l->packId = packId;
    l->imageBank = bank;
    l->shared = shared;
    if (l->mob)
        l->step = l->mob->step;
    l->partCount = Mob_GetPartCount(l->mob->layout);
    if (l->partCount <= 0)
        return;
    l->parts = (LayoutPart *)__vec_new(0, l->partCount, sizeof(LayoutPart), (void *)LayoutPart_Ctor);
    if (l->parts) {
        for (int i = 0; i < l->partCount; i++) {
            l->parts[i].alphaStep = 0x20;
            Zero z(0.0f, 0.0f, 0.0f);
            *(Zero *)&l->parts[i] = z;
            l->parts[i].image = Mob_GetPartImage(l->mob->layout, i, Layout_GetLayer(l));
            l->parts[i].flags = 0;
            l->parts[i].maxAlpha = 0xFF;
            l->parts[i].minAlpha = 0;
        }
    }
    l->binds = (LayoutBind *)__vec_new(0, l->partCount, sizeof(LayoutBind), (void *)LayoutBind_Ctor);
    if (l->binds) {
        for (int i = 0; l->partCount > i; ++i) {
            LayoutBind *b = l->binds + i;
            b->first = -1;
            b->kind = b->second = -1;
        }
    }
}
