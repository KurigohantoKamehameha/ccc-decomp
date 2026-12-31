#include "game/ref.h"

extern char D_08A231E4[1], D_08A23210[1]; extern REF_FUNCTION(int, D_08AF1460, (int, int*, int*)); int func_08978858(int, int*, int*); void func_08984910(int, const char*, int); void func_089848EC(int, const char*);
int func_08978794(int h, int* o, int* o2){ int r; *o = -1; if (D_08AF1460 == 0) r = func_08978858(h, o, o2); else r = D_08AF1460(h, o, o2); if (r != 0) return r; if (*o == -1) { func_08984910(0, D_08A231E4, h); return -1; } if (*o2 == 0) { *o = -1; func_089848EC(0, D_08A23210); return -1; } return 0; }
