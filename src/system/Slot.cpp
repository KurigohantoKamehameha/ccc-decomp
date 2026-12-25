#include "game/effect_model_funcs.h"
#include "game/effect_pack.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_pack_pool_globals.h"
#include "game/effect_system_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/slot_funcs.h"
#include "game/trail_funcs.h"
#include "game/vfpu_funcs.h"

typedef union F {
    short s;
    signed char c;
} F;

typedef struct O {
    char p[0x1A4];
    void *h;
    char p1A8[0x23C - 0x1A8];
    F f;
    short a, b, c;
    int st;
} O;

void Slot_ClearNoFail_089498A8(Item *o)
{
    if (((O *)o)->f.c & 4) {
        EffectModel_Delete((EffectModel *)(((O *)o)->h));
        ((O *)o)->h = 0;
    }
    if (((O *)o)->f.c & 8)
        Trail_Delete((Trail *)(((O *)o)->h));
    ((O *)o)->f.s = 0;
    ((O *)o)->a = -1;
    ((O *)o)->b = -1;
    ((O *)o)->c = -1;
    ((O *)o)->st = 2;
}

typedef struct Slot {
    int id;
    char pad04[0x14];
    unsigned int b0 : 1, b1 : 1, b2 : 1, rest : 29;
    char pad1C[8];
} Slot;

static inline void Release(Slot *s)
{
    EffectPack_Release((EffectPack *)s);
    if (g_EffectPackPool.count > 0)
        g_EffectPackPool.count--;
}

void Slot_StopById(int id)
{
    Slot *s = 0;
    unsigned int t = EffectSystem_IsBattle();
    int all = id == 0;
    int i;
    for (i = 0; i < g_EffectPackPool.capacity; i++) {
        s = (Slot *)&g_EffectPackPool.items[i];
        if (s->id && s->b2 == t) {
            if (all ? !s->b1 : id == s->id) {
                Release(s);
                if (!all)
                    break;
            }
        }
        if (s->id && s->b2 && all)
            Release(s);
    }
}

void Slot_ClearNoFail_08955060(void *arg0)
{
    int var_s2;
    void *var_s1;

    (*(int *)((char *)arg0 + 0)) = 0;
    (*(short *)((char *)arg0 + 4)) = 0;
    (*(short *)((char *)arg0 + 6)) = 0;
    (*(short *)((char *)arg0 + 0x48)) = -1;
    (*(signed char *)((char *)arg0 + 0x4A)) = 0;
    (*(signed char *)((char *)arg0 + 0x4B)) = 0;
    var_s2 = 0;
    var_s1 = arg0;
    do {
        EmitterPool_Free((*(short *)((char *)var_s1 + 8)));
        var_s2 += 1;
        var_s1 = (void *)((signed char *)var_s1 + 2);
    } while (var_s2 < 0x20);
    sceVfpuMemset((unsigned char *)(void *)((signed char *)arg0 + 8), -1, 0x40);
}
