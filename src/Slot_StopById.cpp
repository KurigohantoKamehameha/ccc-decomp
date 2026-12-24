#include "game/effect_pack.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/slot_funcs.h"
#include "game/effect_pack_pool_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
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
#ifdef __cplusplus
}
#endif
