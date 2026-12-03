extern "C" void* g_Bpt;
extern "C" void func_088721E0(void*);
extern "C" void Bpt_IsDone(void){ if (g_Bpt) func_088721E0(g_Bpt); }
