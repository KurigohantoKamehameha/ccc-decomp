struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08A28C00;
extern "C" void func_0888D6A0(void){ if (D_08A28C00) { D_08A28C00->v = 1; D_08A28C00 = 0; } }
