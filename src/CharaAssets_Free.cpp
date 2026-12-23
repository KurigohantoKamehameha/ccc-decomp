extern "C" void* D_08A28780;
extern "C" void CharaAssets_FreeAll(void*);
extern "C" void CharaAssets_Free(void){ if (D_08A28780) CharaAssets_FreeAll(D_08A28780); }
