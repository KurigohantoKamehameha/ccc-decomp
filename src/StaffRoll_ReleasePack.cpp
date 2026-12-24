extern "C" char StaffRoll_Finish_method[];
extern "C" int StaffRoll_SetState(int, void*, int);
extern "C" int StaffRoll_ReleasePack(int p0){ int r0 = StaffRoll_SetState((p0 + 272), (&StaffRoll_Finish_method), 0); return r0; }
