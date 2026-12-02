struct S { char pad[0x238]; unsigned int v; };
extern "C" void func_08810DD0(S* s){ s->v &= ~0x20; }
