/* 0x0893B904 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct U { char pad[0x14]; int a; int b; };
struct S { char pad[0x24]; struct U *u; };
extern "C" void func_0893B904(struct S *s, int a, int b){ struct U *u = s->u; if (u) { u->a = a; u->b = b; } }
