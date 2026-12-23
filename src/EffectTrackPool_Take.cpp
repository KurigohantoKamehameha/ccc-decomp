#ifdef __cplusplus
extern "C" {
#endif
typedef struct Elem { char pad0[0x48]; short id; char pad1[0x4C - 0x48 - 2]; } Elem;
typedef struct Mgr { Elem *elems; int max; int count; int cursor; } Mgr;
extern Mgr D_08AF0CA8;
void EffectTrack_Clear(Elem *);
static inline void SetId(Elem *e, short id) { e->id = id; }
Elem *EffectTrackPool_Take(void) {
    if (D_08AF0CA8.count < D_08AF0CA8.max) {
        int start = D_08AF0CA8.cursor; int i = start;
        for (;;) {
            Elem *e = &D_08AF0CA8.elems[i];
            if (e->id < 0) {
                EffectTrack_Clear(&D_08AF0CA8.elems[i]);
                int next = (i + 1) % D_08AF0CA8.max;
                Elem *r = &D_08AF0CA8.elems[i];
                SetId(r, i);
                D_08AF0CA8.count++;
                D_08AF0CA8.cursor = next;
                return r;
            }
            i = (i + 1) % D_08AF0CA8.max;
            if (i == start) break;
        }
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
