struct S { char pad[0x10]; int v; };
extern "C" void func_089574B0(struct S *s, int (*fn)(void)){ if (s->v == 0 && fn) s->v = fn(); }
