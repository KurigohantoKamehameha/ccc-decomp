#include "game/ref.h"

struct D { int id; }; extern REF(struct D) D_08AF1510[1]; extern char D_08A241C0[1], D_08A241CC[1]; void func_08984A78(int, const char*, int); void func_089848EC(int, const char*);
int func_0897E1D8(struct D* d){ if (d == 0) { func_08984A78(0, D_08A241C0, -2); return 0; } if (D_08AF1510[d->id] != 0) { func_089848EC(0, D_08A241CC); return 0; } D_08AF1510[d->id] = d; return 1; }
