extern "C" int D_08A28780;
extern "C" int CharaAssets_Dtor(int, int);
extern "C" void CharaAssets_Delete(void){ if (D_08A28780 == 0) { return; } CharaAssets_Dtor(D_08A28780, 0x3); D_08A28780 = 0; return; }
