#include "game/funcs.h"
struct T { char b[0x48]; };
extern "C" struct T *D_08A2B640;
extern "C" void GameOverScene_Ctor(struct T *);
extern "C" bool GameOver_Create(void){ if (!D_08A2B640) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x48); if (p) { GameOverScene_Ctor(p); r = p; } D_08A2B640 = r; } return D_08A2B640 != 0; }
