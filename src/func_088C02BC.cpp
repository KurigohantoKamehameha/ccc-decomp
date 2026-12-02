struct S { char pad[0xCC]; unsigned char v; };
extern "C" void func_088C02BC(S* s){ s->v = 1; }
