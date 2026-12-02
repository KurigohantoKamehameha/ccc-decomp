struct S { char pad[0xCC]; unsigned char v; };
extern "C" void func_088D5740(S* s){ s->v = 1; }
