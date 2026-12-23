extern "C" void* D_08A28BE8;
extern "C" int MainMenuPacks_GetPlayerId(void*);
extern "C" int MainMenuPacks_GetPlayerImage(void){ if (D_08A28BE8) return MainMenuPacks_GetPlayerId(D_08A28BE8); return -1; }
