struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_Bpt;
extern "C" void func_08871F7C(void){ if (g_Bpt) { g_Bpt->v = 1; g_Bpt = 0; } }
