extern "C" int D_08B65510;
extern "C" char D_089B8A98[];
extern "C" int Osioki_IsState(int, void*);
extern "C" int Osioki_IsReady(void){ if (D_08B65510 == 0) { return 0; } int r0 = Osioki_IsState((D_08B65510 + 764), (&D_089B8A98)); return r0; }
