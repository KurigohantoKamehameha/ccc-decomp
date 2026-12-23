extern "C" void* D_08A28BE8;
extern "C" int MainMenuPacks_StartLoad(void*);
extern "C" int MainMenuPacks_Request(void){ if (D_08A28BE8) return MainMenuPacks_StartLoad(D_08A28BE8); return 0; }
