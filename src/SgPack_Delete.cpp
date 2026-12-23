extern "C" int D_08A28F20;
extern "C" int SgPack_Dtor(int, int);
extern "C" void SgPack_Delete(void){ if (D_08A28F20 == 0) { return; } SgPack_Dtor(D_08A28F20, 0x3); D_08A28F20 = 0; return; }
