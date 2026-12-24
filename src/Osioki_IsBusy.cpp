extern "C" int g_Osioki;
extern "C" int Osioki_GetModeDone(int);
extern "C" int Osioki_IsBusy(void){ if (g_Osioki == 0) { return 0; } int r0 = Osioki_GetModeDone(g_Osioki); return ((unsigned int)r0 < 1); }
