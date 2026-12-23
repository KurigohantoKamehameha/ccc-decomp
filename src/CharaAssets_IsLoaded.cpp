extern "C" void* D_08A28780;
extern "C" int CharaAssets_IsReady(void*);
extern "C" int CharaAssets_IsLoaded(void){ if (D_08A28780) return CharaAssets_IsReady(D_08A28780); return 0; }
