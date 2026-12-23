struct B { char pad[0x44]; virtual ~B(); };
extern "C" B *g_DemoScene;
extern "C" void DemoScene_Destroy(void){ if (g_DemoScene) { delete g_DemoScene; g_DemoScene = 0; } }
