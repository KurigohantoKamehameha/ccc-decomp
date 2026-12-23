extern "C" void* D_08A28BE8;
extern "C" int MainMenuPacks_IsReady(void*);
extern "C" int MainMenuPacks_IsLoaded(void){ if (D_08A28BE8) return MainMenuPacks_IsReady(D_08A28BE8); return 0; }
