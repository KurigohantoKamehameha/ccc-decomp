extern "C" void* D_08A28BE8;
extern "C" void MainMenuPacks_Unload(void*);
extern "C" void MainMenuPacks_Release(void){ if (D_08A28BE8) MainMenuPacks_Unload(D_08A28BE8); }
