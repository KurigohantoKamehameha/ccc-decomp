struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_Progress;
extern "C" void Progress_Close(void){ if (g_Progress) { g_Progress->v = 1; g_Progress = 0; } }
