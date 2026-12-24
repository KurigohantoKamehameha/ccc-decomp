extern "C" char DeadEnd_LoadAssets_method[];
extern "C" int DeadEnd_SetState(int, void*, int);
extern "C" int DeadEnd_LoadPack(int p0){ int r0 = DeadEnd_SetState((p0 + 160), (&DeadEnd_LoadAssets_method), 0); return r0; }
