struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_Progress;
extern "C" void func_08897048(void){ if (g_Progress) { g_Progress->v = 1; g_Progress = 0; } }
