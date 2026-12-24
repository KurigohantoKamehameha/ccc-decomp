extern "C" char DeadEnd_Finish_method[];
extern "C" int DeadEnd_SetState(int, void*, int);
extern "C" int DeadEnd_ReleasePack(int p0){ int r0 = DeadEnd_SetState((p0 + 160), (&DeadEnd_Finish_method), 0); return r0; }
