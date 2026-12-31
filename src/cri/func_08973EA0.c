#include "game/ref.h"
#include "game/addr.h"

extern int D_08A2B668; extern REF(int) D_08AF0F70; extern int D_08AF0F74;
int* func_08973EA0(int* mem, int n){ int* q; int i; D_08A2B668 = 1; mem = (int*)(((Addr)mem + 31) & ~31); D_08AF0F70 = mem; D_08AF0F74 = 0; q = mem; for (i = 0; i < n; i++) { q[0] = 0; q[1] = 0; q += 2; } return q; }
