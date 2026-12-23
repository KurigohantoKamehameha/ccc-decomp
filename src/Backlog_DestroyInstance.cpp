struct B { char pad[0x44]; virtual ~B(); };
extern "C" B *g_Backlog;
extern "C" void Backlog_DestroyInstance(void){ if (g_Backlog) { delete g_Backlog; g_Backlog = 0; } }
