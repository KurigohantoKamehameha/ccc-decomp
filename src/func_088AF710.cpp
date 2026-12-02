struct S { char pad[0x34]; unsigned char v; };
extern "C" S* D_08B655AC;
extern "C" void func_088AF710(void){ if (D_08B655AC) { D_08B655AC->v = 1; D_08B655AC = 0; } }
