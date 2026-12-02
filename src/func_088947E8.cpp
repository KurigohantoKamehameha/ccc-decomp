struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08A28C88;
extern "C" void func_088947E8(void){ if (D_08A28C88) { D_08A28C88->v = 1; D_08A28C88 = 0; } }
