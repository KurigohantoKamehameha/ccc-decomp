struct S1;
struct S1 { char pad0[0x50]; int f50; };
extern "C" S1* g_GameOverScreen;
extern "C" int GameOver_IsDone(void){ if (g_GameOverScreen == 0) { return 0; } return (g_GameOverScreen->f50 & 0x1); }
