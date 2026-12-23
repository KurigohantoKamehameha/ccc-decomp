extern "C" int D_08B65510;
extern "C" int Osioki_GetModeDone(int);
extern "C" int Osioki_IsBusy(void){ if (D_08B65510 == 0) { return 0; } int r0 = Osioki_GetModeDone(D_08B65510); return ((unsigned int)r0 < 1); }
