struct B { char pad[0x44]; virtual ~B(); };
extern "C" B *g_LoadWait;
extern "C" void LoadWait_Destroy(void){ if (g_LoadWait) { delete g_LoadWait; g_LoadWait = 0; } }
