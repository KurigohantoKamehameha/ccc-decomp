struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_StaffRoll;
extern "C" void StaffRoll_Close(void){ if (g_StaffRoll) { g_StaffRoll->v = 1; g_StaffRoll = 0; } }
