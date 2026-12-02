struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08B64F70;
extern "C" void func_08871A04(void){ if (D_08B64F70) { D_08B64F70->v = 1; D_08B64F70 = 0; } }
