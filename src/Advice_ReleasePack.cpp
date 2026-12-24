extern "C" char Advice_Finish_method[];
extern "C" int Advice_SetState(int, void*, int);
extern "C" int Advice_ReleasePack(int p0){ int r0 = Advice_SetState((p0 + 176), (&Advice_Finish_method), 0); return r0; }
