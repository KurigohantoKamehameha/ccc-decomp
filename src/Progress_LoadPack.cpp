extern "C" char Progress_LoadAssets_method[];
extern "C" int Progress_SetState(int, void*, int);
extern "C" int Progress_LoadPack(int p0){ int r0 = Progress_SetState((p0 + 176), (&Progress_LoadAssets_method), 0); return r0; }
