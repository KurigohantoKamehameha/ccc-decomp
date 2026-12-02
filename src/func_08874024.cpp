struct S { char pad[0xF8]; int v; };
extern "C" void func_08874024(S* s, int x){ s->v = x; }
