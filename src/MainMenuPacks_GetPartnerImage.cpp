extern "C" void* D_08A28BE8;
extern "C" int MainMenuPacks_GetPartnerId(void*);
extern "C" int MainMenuPacks_GetPartnerImage(void){ if (D_08A28BE8) return MainMenuPacks_GetPartnerId(D_08A28BE8); return -1; }
