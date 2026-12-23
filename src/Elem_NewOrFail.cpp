#ifdef __cplusplus
extern "C" {
#endif
typedef struct Elem { char pad0[0xD8]; short id; char pad1[0xFC - 0xD8 - 2]; } Elem;
typedef struct Mgr { Elem *elems; int max; int count; int cursor; } Mgr;
extern Mgr g_EmitterPool;
void Emitter_Clear(Elem *);
static inline void SetId(Elem *e, short id) { e->id = id; }
Elem *Elem_NewOrFail(void) {
    if (g_EmitterPool.count < g_EmitterPool.max) {
        int start = g_EmitterPool.cursor; int i = start;
        for (;;) {
            Elem *e = &g_EmitterPool.elems[i];
            if (e->id < 0) {
                Emitter_Clear(&g_EmitterPool.elems[i]);
                int next = (i + 1) % g_EmitterPool.max;
                Elem *r = &g_EmitterPool.elems[i];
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
