/* 0x08878FB4 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S { int a[4]; unsigned char b[4]; unsigned n; };
extern "C" void func_08878FB4(struct S *s, int v, unsigned char b){ unsigned n = s->n; if (n < 4) { s->a[n] = v; s->b[n] = b; s->n = n + 1; } }
