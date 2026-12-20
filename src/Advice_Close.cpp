struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_Advice;
extern "C" void Advice_Close(void){ if (g_Advice) { g_Advice->v = 1; g_Advice = 0; } }
