struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_Osioki;
extern "C" void Osioki_Close(void){ if (g_Osioki) { g_Osioki->v = 1; g_Osioki = 0; } }
