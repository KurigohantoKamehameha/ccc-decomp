/* 0x088E540C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Table store if the table exists. */
struct T { int a, b, c, d, e; int* tab; };
extern "C" void func_088E540C(T* t, int i, int v){ if (t->tab) t->tab[i] = v; }
