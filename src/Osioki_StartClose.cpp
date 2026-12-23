extern "C" char D_089B8AA8[];
extern "C" int Osioki_GetModeDone();
extern "C" int Osioki_SetState(int, void*, int);
extern "C" void Osioki_StartClose(int p0){ int r0 = Osioki_GetModeDone(); if (r0 == 0) { return; } Osioki_SetState((p0 + 764), (&D_089B8AA8), 0); return; }
