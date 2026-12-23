extern "C" void* D_08A2B640;
extern "C" int GameOver_LoadIfReady(void*);
extern "C" int GameOver_UpdateOpen(void){ if (D_08A2B640) return GameOver_LoadIfReady(D_08A2B640); return 0; }
