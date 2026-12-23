extern "C" int GameOver_IsDone();
extern "C" int func_08957470();
extern "C" int func_0895748C(int);
extern "C" void GameOver_Update(void){ int r0 = GameOver_IsDone(); if (r0 == 0) { return; } int r1 = func_08957470(); func_0895748C(r1); return; }
