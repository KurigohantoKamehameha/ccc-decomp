#include "game/addr.h"

extern char D_08A23830[1], D_08A2383C[1]; extern int D_08AF14D8; void func_08984A78(int, const char*, int); void func_089848EC(int, const char*); void func_08984338(void); struct Cfg { int a, b, c; }; int func_0897A7CC(struct Cfg*, void*, int); void criFsLoader_Finalize(void);
int criFsLoader_Initialize(struct Cfg* c, void* work, int size){ struct Cfg cfg; int r; cfg.a = c->a; cfg.b = c->b; cfg.c = c->c; if (cfg.a < 0 || cfg.b < 0) { func_08984A78(0, D_08A23830, -2); return -2; } if (D_08AF14D8 != 0) { func_089848EC(0, D_08A2383C); return -1; } D_08AF14D8 = 1; func_08984338(); r = func_0897A7CC(&cfg, work, size); if (r != 0) { criFsLoader_Finalize(); return r; } return 0; }
