extern "C" void* D_08A2B530;
extern "C" int TitleScene_IsReleased(void*);
extern "C" int TitleScene_UpdateClose(void){ if (D_08A2B530) return TitleScene_IsReleased(D_08A2B530); return 0; }
