struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08B64FA4;
extern "C" void InfoMatrix_Close(void){ if (D_08B64FA4) { D_08B64FA4->v = 1; D_08B64FA4 = 0; } }
