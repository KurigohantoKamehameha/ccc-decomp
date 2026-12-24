extern "C" char InfoMatrix_Unload_method[];
extern "C" int InfoMatrix_SetState(int, void*, int);
extern "C" int InfoMatrix_UpdateClose(int p0){ int r0 = InfoMatrix_SetState((p0 + 4624), (&InfoMatrix_Unload_method), 0); return r0; }
