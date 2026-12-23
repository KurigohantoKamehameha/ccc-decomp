extern "C" int D_08B65510;
extern "C" int Osioki_CreateEffect(int, int, int);
extern "C" void Osioki_PlayEffect(int p0){ if (D_08B65510 == 0) { return; } Osioki_CreateEffect(D_08B65510, p0, p0); return; }
