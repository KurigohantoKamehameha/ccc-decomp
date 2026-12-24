#include "game/emitter.h"
#include "game/elem_funcs.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

static inline void SetId(Emitter *e, short id)
{
    e->id = id;
}

Emitter *Elem_NewOrFail(void)
{
    if (g_EmitterPool.count < g_EmitterPool.capacity) {
        int start = g_EmitterPool.last;
        int i = start;
        for (;;) {
            Emitter *e = &g_EmitterPool.items[i];
            if (e->id < 0) {
                Emitter_Clear(&g_EmitterPool.items[i]);
                int next = (i + 1) % g_EmitterPool.capacity;
                Emitter *r = &g_EmitterPool.items[i];
                SetId(r, i);
                g_EmitterPool.count++;
                g_EmitterPool.last = next;
                return r;
            }
            i = (i + 1) % g_EmitterPool.capacity;
            if (i == start)
                break;
        }
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
