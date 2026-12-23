extern "C" void* D_08A2B640;
extern "C" void GameOver_ReleasePack(void*);
extern "C" void GameOver_Close(void){ if (D_08A2B640) GameOver_ReleasePack(D_08A2B640); }
