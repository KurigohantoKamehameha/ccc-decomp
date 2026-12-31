#include "game/addr.h"

extern char D_08A24DC4[1], D_08A24DD0[1], D_08A24DD8[1], D_08A24E04[1]; void func_08984A78(int, const char*, int); void func_089848EC(int, const char*); void memset(void*, int, unsigned); int sceKernelCreateEventFlag(const char*, int, int, void*);
int* criCond_Create(void* mem, unsigned size){ int* p; if (mem == 0) { func_08984A78(0, D_08A24DC4, -2); return 0; } if (size < 12) { func_08984A78(0, D_08A24E04, -3); return 0; } p = (int*)(((Addr)mem + 7) & ~7); memset(mem, 0, size); *p = sceKernelCreateEventFlag(D_08A24DD0, 0, 0, 0); if (*p <= 0) { func_089848EC(0, D_08A24DD8); return 0; } return p; }
