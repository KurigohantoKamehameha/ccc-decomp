struct B { char pad[0x44]; virtual ~B(); };
extern "C" B *g_GameOver;
extern "C" void GameOver_Destroy(void){ if (g_GameOver) { delete g_GameOver; g_GameOver = 0; } }
