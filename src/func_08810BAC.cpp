struct S { char pad[0x220]; int v; };
extern "C" void func_08810BAC(S* s, int x){ s->v = x; }
