#include "game/unsized.h"
typedef struct Cfg { int a0, a4, a8, aC, a10, a14, a18, a1C, a20, a24, a28, a2C; } Cfg;
typedef struct Bin { int a, b, c; } Bin;
extern char D_08A213A8[UNSIZED];
int criFs_InitializeLibrary(Cfg *);
int func_0896E498(Cfg *, int *);
int func_0896F400(int, int);
int func_0897A608(Bin *, int *);
int func_089782F8(int);
int func_08978294(int, int);
int func_08978558(int);
int func_0897F07C(int, int *);
int func_0898066C(int, int, int *);
void func_08984A78(int, const char *, int);
int func_0896DDD4(Cfg *cfg, int *size)
{
    Cfg def; int w0, w1, w2, w3; Bin bin;
    int r, a, b, c, m;
    if (!size) {
        func_08984A78(0, D_08A213A8, -2);
        return -2;
    }
    if (!cfg) {
        cfg = &def;
        cfg->a0 = 0;
        cfg->a4 = 16;
        cfg->a8 = 16;
        cfg->aC = 2;
        cfg->a10 = 16;
        cfg->a14 = 0;
        cfg->a18 = 16;
        cfg->a1C = 16;
        cfg->a20 = 256;
    }
    r = criFs_InitializeLibrary(cfg);
    if (r != 0) return r;
    m = 28 > cfg->a20 ? 28 : cfg->a20;
    int *p0 = &w0;
    func_0896E498(cfg, p0);
    int *p1;
    a = func_0896F400(cfg->a4 + cfg->a18, m);
    p1 = &w1;
    bin.a = 0;
    bin.b = 0;
    bin.c = 0;
    bin.a = cfg->a8;
    bin.b = w0;
    bin.c = m;
    r = func_0897A608(&bin, p1);
    if (r != 0) return r;
    b = func_08978294(cfg->aC, func_089782F8(cfg->aC));
    c = func_08978558(cfg->a1C);
    r = func_0897F07C(cfg->a10, &w2);
    if (r != 0) return r;
    r = func_0898066C(cfg->a10 + cfg->a14, m, &w3);
    if (r != 0) return r;
    *size = a + w1 + b + c + w2 + w3 + 8;
    return 0;
}
