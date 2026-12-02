struct S { char pad[0x24]; int v; };
extern "C" void func_088BAABC(S* s, int x){ s->v = x; }
