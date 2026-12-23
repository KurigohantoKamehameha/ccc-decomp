extern "C" int D_08A2B580;
extern "C" int BgField_Dtor(int, int);
extern "C" void BgField_DestroyInstance(void){ if (!(D_08A2B580 == 0)) { BgField_Dtor(D_08A2B580, 0x3); D_08A2B580 = 0; } D_08A2B580 = 0; return; }
