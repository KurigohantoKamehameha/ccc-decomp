extern "C" {
typedef struct Slot { int used; char pad[0x20]; } Slot;
typedef struct Mgr { Slot *slots; int cap; int count; } Mgr;
extern Mgr D_08A2B500;
int func_08956BB0(void);
int func_08953610(Slot *, int, int, int, int);
static inline int Start(Slot *s, int t, int a, int b, int c) { int r = func_08953610(s, a, b, t, c); return r; }
int func_08953C60(int a, int b, int c) {
    int t = 0; int i;
    if (D_08A2B500.count < D_08A2B500.cap) {
        t = func_08956BB0();
        for (i = 0; i < D_08A2B500.cap; i++) {
            Slot *s = &D_08A2B500.slots[i];
            if (s->used) continue;
            if (Start(s, t, a, b, c)) { D_08A2B500.count++; return 1; }
            return 0;
        }
    }
    return 0;
}
}
