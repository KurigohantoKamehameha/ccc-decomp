struct S { char pad[0x238]; unsigned int v; };
extern "C" void func_08810D88(S* s){ s->v &= ~0x4; }
