extern "C" void* D_08A2B640;
extern "C" int GameOver_IsReleased(void*);
extern "C" int GameOver_UpdateClose(void){ if (D_08A2B640) return GameOver_IsReleased(D_08A2B640); return 0; }
