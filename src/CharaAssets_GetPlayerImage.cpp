extern "C" void* D_08A28780;
extern "C" int CharaAssets_GetPlayerId(void*);
extern "C" int CharaAssets_GetPlayerImage(void){ if (D_08A28780) return CharaAssets_GetPlayerId(D_08A28780); return -1; }
