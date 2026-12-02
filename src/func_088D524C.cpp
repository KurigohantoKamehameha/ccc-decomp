struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08A29628;
extern "C" void func_088D524C(void){ if (D_08A29628) { D_08A29628->v = 1; D_08A29628 = 0; } }
