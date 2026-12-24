extern "C" char StaffRoll_LoadAssets_method[];
extern "C" int StaffRoll_SetState(int, void*, int);
extern "C" int StaffRoll_LoadPack(int p0){ int r0 = StaffRoll_SetState((p0 + 272), (&StaffRoll_LoadAssets_method), 0); return r0; }
