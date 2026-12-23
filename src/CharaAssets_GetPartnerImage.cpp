extern "C" void* D_08A28780;
extern "C" int CharaAssets_GetPartnerId(void*);
extern "C" int CharaAssets_GetPartnerImage(void){ if (D_08A28780) return CharaAssets_GetPartnerId(D_08A28780); return -1; }
