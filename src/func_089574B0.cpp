/* 0x089574B0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct S { char pad[0x10]; int v; };
extern "C" void func_089574B0(struct S *s, int (*fn)(void)){ if (s->v == 0 && fn) s->v = fn(); }
