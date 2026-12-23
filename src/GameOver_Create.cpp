#include "game/funcs.h"
struct T { char b[0x48]; };
extern "C" struct T *g_GameOver;
extern "C" void GameOverScene_Ctor(struct T *);
extern "C" bool GameOver_Create(void){ if (!g_GameOver) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x48); if (p) { GameOverScene_Ctor(p); r = p; } g_GameOver = r; } return g_GameOver != 0; }
