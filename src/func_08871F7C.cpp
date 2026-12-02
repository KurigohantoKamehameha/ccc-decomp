struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08A28778;
extern "C" void func_08871F7C(void){ if (D_08A28778) { D_08A28778->v = 1; D_08A28778 = 0; } }
