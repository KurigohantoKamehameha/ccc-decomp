#include "game/addr.h"

int sceKernelDeleteLwMutex(void*);
int func_08984668(Addr, int);
int func_08984744(Addr p0){ sceKernelDeleteLwMutex(((char*)p0 + 8)); int r1 = func_08984668(((p0 + 0) + 0), 40); return r1; }
