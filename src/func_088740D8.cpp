struct S { char pad[0x120]; unsigned char v; };
extern "C" void func_088740D8(S* s, unsigned char x){ s->v = x; }
