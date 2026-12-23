#ifdef __cplusplus
extern "C" {
#endif
typedef struct Entry { int f00; char pad04[0x10]; int f14; } Entry;
Entry *Binder_Get(void);
int func_0897AF9C(void *, int, int, long long, long long, int, long long);
int Binder_LoadFile(void *x, int a, long long b, long long c, int d, long long e) {
    int r; Entry *t;
    t = Binder_Get();
    r = 1;
    if (t->f14 && !func_0897AF9C(x, t->f00, a, b, c, d, e)) r = 0;
    return r;
}
#ifdef __cplusplus
}
#endif
