#ifdef __cplusplus
extern "C" {
#endif
typedef struct Elem { char pad0[0xD8]; short id; char pad1[0xFC - 0xD8 - 2]; } Elem;
typedef struct Mgr { Elem *elems; int max; int count; int cursor; } Mgr;
extern Mgr D_08AEFEC0;
void func_089415D0(Elem *);
static inline void SetId(Elem *e, short id) { e->id = id; }
Elem *Elem_NewOrFail(void) {
    if (D_08AEFEC0.count < D_08AEFEC0.max) {
        int start = D_08AEFEC0.cursor; int i = start;
        for (;;) {
            Elem *e = &D_08AEFEC0.elems[i];
            if (e->id < 0) {
                func_089415D0(&D_08AEFEC0.elems[i]);
                int next = (i + 1) % D_08AEFEC0.max;
                Elem *r = &D_08AEFEC0.elems[i];
                SetId(r, i);
                D_08AEFEC0.count++;
                D_08AEFEC0.cursor = next;
                return r;
            }
            i = (i + 1) % D_08AEFEC0.max;
            if (i == start) break;
        }
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
