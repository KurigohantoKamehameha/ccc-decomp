#ifdef __cplusplus
extern "C" {
#endif
typedef struct Entry { int f00; char pad04[0x10]; int f14; } Entry;
Entry *func_0890B188(void);
int func_0897AF9C(void *, int, int, long long, long long, int, long long);
int func_0890B3C0(void *x, int a, long long b, long long c, int d, long long e) {
    int r; Entry *t;
    t = func_0890B188();
    r = 1;
    if (t->f14 && !func_0897AF9C(x, t->f00, a, b, c, d, e)) r = 0;
    return r;
}
#ifdef __cplusplus
}
#endif
