#include "game/addr.h"
typedef struct { int f0, f4; long long f8; unsigned f10, f14; int f18; } Item;
int func_0897C300(Addr a, int *state); int func_0897C448(Addr a, Item *item); int func_08978794(int a, int *b, int *c); int func_089789F0(Addr a, int b, long long *size);
static inline void clamp(unsigned *p, long long m) { long long n = *p; if (n <= m) m = n; *p = m; }
void func_0897109C(int a, Item *item, int c, int *status)
{
    int state, x, y; long long size;
    func_0897C300(a, &state);
    switch (state) {
    case 2:
        func_0897C448(a, item);
        if (item->f0 == 0) { *status = 6; break; }
        if (func_08978794(c, &x, &y) != 0) { *status = 6; break; }
        func_089789F0(y, item->f0, &size);
        if (item->f10 != 0) { clamp((unsigned *)&item->f10, size - item->f8); item->f14 = item->f10; }
        else { item->f14 = size; item->f10 = size; }
        item->f18 = c;
        *status = 2;
        break;
    case 3:
         *status = 6;
        break;
    }
}

