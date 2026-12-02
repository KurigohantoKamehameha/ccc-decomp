struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08A293F0;
extern "C" void func_088BFE98(void){ if (D_08A293F0) { D_08A293F0->v = 1; D_08A293F0 = 0; } }
