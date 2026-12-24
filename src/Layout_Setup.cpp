#include "game/layout_funcs.h"
#include "game/layout_bind_funcs.h"
#include "game/layout_part_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"

extern "C" {
void *__vec_new(void *, int, int, void *);
}

struct Zero {
    float x, y, z;
    int w;

    Zero(float a, float b, float c) : x(a), y(b), z(c) {}
};

void Layout_Setup(Layout *layout, int id, int packId, int bank, unsigned char reset, unsigned char shared)
{
    Layout_Release(layout);
    Script *script = LayoutRes_GetScript(id, bank, reset, shared);
    if (!script)
        return;
    if (shared == 1) {
        if (!Layout_CreateMob(layout, id, packId))
            return;
    } else {
        if (!Layout_CreateMobFromScript(layout, script, packId))
            return;
    }
    layout->resourceId = id;
    layout->resourceId = id;
    layout->packId = packId;
    layout->imageBank = bank;
    layout->shared = shared;
    if (layout->mob)
        layout->step = layout->mob->step;
    layout->partCount = Mob_GetPartCount(layout->mob->layout);
    if (layout->partCount <= 0)
        return;
    layout->parts = (LayoutPart *)__vec_new(0, layout->partCount, sizeof(LayoutPart), (void *)LayoutPart_Ctor);
    if (layout->parts) {
        for (int i = 0; i < layout->partCount; i++) {
            layout->parts[i].alphaStep = 0x20;
            Zero z(0.0f, 0.0f, 0.0f);
            *(Zero *)&layout->parts[i] = z;
            layout->parts[i].image = Mob_GetPartImage(layout->mob->layout, i, Layout_GetLayer(layout));
            layout->parts[i].flags = 0;
            layout->parts[i].maxAlpha = 0xFF;
            layout->parts[i].minAlpha = 0;
        }
    }
    layout->binds = (LayoutBind *)__vec_new(0, layout->partCount, sizeof(LayoutBind), (void *)LayoutBind_Ctor);
    if (layout->binds) {
        for (int i = 0; layout->partCount > i; ++i) {
            LayoutBind *b = layout->binds + i;
            b->first = -1;
            b->kind = b->second = -1;
        }
    }
}
