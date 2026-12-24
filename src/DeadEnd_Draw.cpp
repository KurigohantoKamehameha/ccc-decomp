extern "C" char DeadEnd_UpdateMain_method[];
extern "C" int DeadEnd_IsState(int, void*);
extern "C" int Surface_Draw(int);
extern "C" void DeadEnd_Draw(int p0){ int r0 = DeadEnd_IsState((p0 + 160), (&DeadEnd_UpdateMain_method)); if (r0 == 0) { return; } Surface_Draw((p0 + 80)); return; }
