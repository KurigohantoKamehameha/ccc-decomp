#include "game/addr.h"

int strlen(Addr);
int strcat(Addr, Addr);
void* func_08984554(int p0, int p1, int p2){ int r0 = strlen((p2 + 0)); int r1 = strlen(((p0 + 0) + 0)); if (((unsigned int)(p1 + 0) < (unsigned int)((r0 + 0) + r1)) != 0) { return (void*)(0 + 0); } int r2 = strcat(((p0 + 0) + 0), ((p2 + 0) + 0)); return AS_POINTER(r2); }
