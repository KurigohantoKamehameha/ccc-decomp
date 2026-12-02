struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08B65538;
extern "C" void func_0889D4A0(void){ if (D_08B65538) { D_08B65538->v = 1; D_08B65538 = 0; } }
