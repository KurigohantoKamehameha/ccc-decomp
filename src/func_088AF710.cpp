struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_StaffRoll;
extern "C" void func_088AF710(void){ if (g_StaffRoll) { g_StaffRoll->v = 1; g_StaffRoll = 0; } }
