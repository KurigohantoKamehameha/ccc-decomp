/* 0x0880B9B4 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S { char pad[0x88]; int a[16]; int n; };
extern "C" void func_0880B9B4(struct S *s, int v){ s->a[s->n] = v; s->n++; if (s->n == 16) s->n = 0; }
