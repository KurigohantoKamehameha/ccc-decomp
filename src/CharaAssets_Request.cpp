extern "C" void* D_08A28780;
extern "C" int CharaAssets_Release(void*);
extern "C" int CharaAssets_Request(void){ if (D_08A28780) return CharaAssets_Release(D_08A28780); return 0; }
