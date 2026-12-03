struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_Sg;
extern "C" void func_0889D4A0(void){ if (g_Sg) { g_Sg->v = 1; g_Sg = 0; } }
