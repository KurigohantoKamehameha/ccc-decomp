extern "C" char Bbc_LoadAssets_method[];
extern "C" int Advice_SetState(int, void*, int);
extern "C" int Advice_LoadPack(int p0){ int r0 = Advice_SetState((p0 + 176), (&Bbc_LoadAssets_method), 0); return r0; }
