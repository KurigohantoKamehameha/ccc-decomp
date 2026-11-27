/* 0x08827D2C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct P { int a; int b; };
struct S { char pad[0x1B8C]; int a; int b; };
extern "C" void func_08823F58(struct P *, unsigned char);
extern "C" void func_08827D2C(struct S *s, unsigned char f){ if (s->b != -1) { struct P p; p.a = s->a; p.b = s->b; func_08823F58(&p, f); } }
