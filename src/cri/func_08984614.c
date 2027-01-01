#include "game/addr.h"
int sceKernelMemcpy(Addr, Addr, int);
void* func_08984614(int p0, int p1, int p2, int p3){ if (((unsigned int)p1 < (unsigned int)p3) != 0) { return (void*)((0 + 0) + 0); } int r0 = sceKernelMemcpy(p0, (p2 + 0), (p3 + 0)); return (void*)AS_POINTER(((r0 + 0) + 0)); }
