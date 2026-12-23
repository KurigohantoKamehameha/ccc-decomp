extern "C" void* D_08A2B530;
extern "C" int TitleScene_IsPackReady(void*);
extern "C" int TitleScene_UpdateOpen(void){ if (D_08A2B530) return TitleScene_IsPackReady(D_08A2B530); return 0; }
