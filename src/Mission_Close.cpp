struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_Mission;
extern "C" void Mission_Close(void){ if (g_Mission) { g_Mission->v = 1; g_Mission = 0; } }
