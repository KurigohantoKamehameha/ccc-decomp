extern "C" int D_08B65510;
extern "C" int Osioki_StartMode(int, int, int, int, int, int, int);
extern "C" void Osioki_SetMode(int p0, int p1, int p2, int p3){ if (D_08B65510 == 0) { return; } Osioki_StartMode(D_08B65510, p0, p1, p2, p3, p2, p3); return; }
