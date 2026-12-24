extern "C" char Osioki_UpdateClose_method[];
extern "C" int Osioki_GetModeDone();
extern "C" int Osioki_SetState(int, void*, int);
extern "C" void Osioki_StartClose(int p0){ int r0 = Osioki_GetModeDone(); if (r0 == 0) { return; } Osioki_SetState((p0 + 764), (&Osioki_UpdateClose_method), 0); return; }
