struct B { char pad[0x44]; virtual ~B(); };
extern "C" B *g_TitleScene;
extern "C" void TitleScene_Destroy(void){ if (g_TitleScene) { delete g_TitleScene; g_TitleScene = 0; } }
