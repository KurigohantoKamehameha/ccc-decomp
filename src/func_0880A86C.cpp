/* 0x0880A86C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S { char pad[0xE8]; int e; char p[0xF8 - 0xEC]; int n; int d; };
extern "C" float func_0880A86C(struct S *s){ if (s->e == 0) return 1.0f; if (s->d == 0) return 1.0f; return (float)(s->n / s->d); }
