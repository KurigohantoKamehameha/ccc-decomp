extern "C" int g_Osioki;
extern "C" int Osioki_CreateEffect(int, int, int);
extern "C" void Osioki_PlayEffect(int p0){ if (g_Osioki == 0) { return; } Osioki_CreateEffect(g_Osioki, p0, p0); return; }
