#include "game/byte_order.h"
#include "game/ref.h"
#include "game/addr.h"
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
    REF(void) h;
    char p1A8[0x23C - 0x1A8];
    F f;
    short a, b, c;
    int st;
} O;

void Slot_ClearNoFail_089498A8(Item *item)
{
    if (((O *)item)->f.c & 4) {
        EffectModel_Delete((EffectModel *)(((O *)item)->h));
        ((O *)item)->h = 0;
    }
    if (((O *)item)->f.c & 8)
        Trail_Delete((Trail *)(((O *)item)->h));
    ((O *)item)->f.s = 0;
    ((O *)item)->a = -1;
    ((O *)item)->b = -1;
    ((O *)item)->c = -1;
    ((O *)item)->st = 2;
}

typedef struct Slot {
    int id;
    char pad04[0x14];
    BITS4(unsigned int, b0 : 1, b1 : 1, b2 : 1, rest : 29);
    char pad1C[8];
} Slot;

static inline void Release(Slot *slot)
{
    EffectPack_Release((EffectPack *)slot);
    if (g_EffectPackPool.count > 0)
        g_EffectPackPool.count--;
}

void Slot_StopById(Addr id)
{
    Slot *slot = 0;
    unsigned int isBattle = EffectSystem_IsBattle();
    int all = id == 0;
    int i;
    for (i = 0; i < g_EffectPackPool.capacity; i++) {
        slot = (Slot *)&g_EffectPackPool.items[i];
        if (slot->id && slot->b2 == isBattle) {
            if (all ? !slot->b1 : id == slot->id) {
                Release(slot);
                if (!all)
                    break;
            }
        }
        if (slot->id && slot->b2 && all)
            Release(slot);
    }
}

void Slot_ClearNoFail_08955060(void *slot)
{
    int i;
    void *cursor;

    (*(int *)((char *)slot + 0)) = 0;
    (*(short *)((char *)slot + 4)) = 0;
    (*(short *)((char *)slot + 6)) = 0;
    (*(short *)((char *)slot + 0x48)) = -1;
    (*(signed char *)((char *)slot + 0x4A)) = 0;
    (*(signed char *)((char *)slot + 0x4B)) = 0;
    i = 0;
    cursor = slot;
    do {
        EmitterPool_Free((*(short *)((char *)cursor + 8)));
        i += 1;
        cursor = (void *)((signed char *)cursor + 2);
    } while (i < 0x20);
    sceVfpuMemset((unsigned char *)(void *)((signed char *)slot + 8), -1, 0x40);
}
