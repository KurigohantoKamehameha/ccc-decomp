extern "C" int D_08A28BE8;
extern "C" int MainMenuPacks_Dtor(int, int);
extern "C" void MainMenuPacks_Delete(void){ if (D_08A28BE8 == 0) { return; } MainMenuPacks_Dtor(D_08A28BE8, 0x3); D_08A28BE8 = 0; return; }
