#include "game/emitter.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Mgr { Emitter *elems; int max; int count; int cursor; } Mgr;
extern Mgr g_EmitterPool;
void Emitter_Clear(Emitter *);
static inline void SetId(Emitter *e, short id) { e->parentId = id; }
Emitter *Elem_NewOrFail(void) {
    if (g_EmitterPool.count < g_EmitterPool.max) {
        int start = g_EmitterPool.cursor; int i = start;
        for (;;) {
            Emitter *e = &g_EmitterPool.elems[i];
            if (e->parentId < 0) {
                Emitter_Clear(&g_EmitterPool.elems[i]);
                int next = (i + 1) % g_EmitterPool.max;
                Emitter *r = &g_EmitterPool.elems[i];
                SetId(r, i);
                g_EmitterPool.count++;
                g_EmitterPool.cursor = next;
                return r;
            }
            i = (i + 1) % g_EmitterPool.max;
            if (i == start) break;
        }
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
