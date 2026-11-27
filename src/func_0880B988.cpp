/* 0x0880B988 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S { char pad[0x88]; int a[16]; int n; };
extern "C" int func_0880B988(struct S *s, int v){ for (int i = 0; i < 16; i++) if (s->a[i] == v) return 1; return 0; }
