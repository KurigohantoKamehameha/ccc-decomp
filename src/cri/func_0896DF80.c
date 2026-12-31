#include "game/ref.h"
#include "game/unsized.h"
typedef struct Cfg {
    int a0, a4, a8, aC, a10, a14, a18, a1C, a20, a24, a28, a2C;
} Cfg;
extern char D_08A21310[UNSIZED], D_08A213B4[UNSIZED], D_08A213DC[UNSIZED], D_08A213E8[UNSIZED];
extern REF(char) volatile D_08AF0D18;
extern int D_08AF0CF8;
extern REF(void) D_08AF0CFC;
int criFs_InitializeLibrary(Cfg *);
int criFs_FinalizeLibrary(void);
int func_0896DDD4(Cfg *, int *);
int func_0896E1CC(void);
unsigned int func_0896E1EC(Cfg *, void *, int);
int func_0896E4EC(Cfg *, void *, int);
void *func_0896EA94(int);
void func_089848EC(int, const char *);
void func_08984A78(int, const char *, int);
int func_0896DF80(Cfg *cfg, void *work, int work_size) {
    int req_size;
    int r;
    Cfg def;
    D_08AF0D18 = D_08A21310;
    if (!cfg) {
        def.a0 = 0;
        def.a4 = 16;
        def.a8 = 16;
        def.aC = 2;
        def.a10 = 16;
        def.a14 = 0;
        def.a18 = 16;
        def.a1C = 16;
        def.a20 = 256;
        cfg = &def;
    }
    r = criFs_InitializeLibrary(cfg);
    if (r != 0) {
        return r;
    }
    if (D_08AF0CF8 != 0) {
        func_089848EC(0, D_08A213E8);
        return -1;
    }
    D_08AF0CF8 = 1;
    r = func_0896DDD4(cfg, &req_size);
    if (req_size < 0) {
        goto fail;
    }
    if (work == 0 && work_size == 0) {
        work = func_0896EA94(req_size);
        if (work == 0) {
            func_08984A78(0, D_08A213DC, -3);
            goto fail;
        }
        work_size = req_size;
        D_08AF0CFC = work;
        r = func_0896E1CC();
        if (r != 0) {
            goto fail;
        }
        r = func_0896E1EC(cfg, work, work_size);
    } else {
        if (work_size < req_size) {
            func_089848EC(0, D_08A213B4);
            goto fail;
        }
        r = func_0896E1CC();
        if (r != 0) {
            goto fail;
        }
        r = func_0896E1EC(cfg, work, work_size);
    }
    if (r != 0) {
        goto fail;
    }
    r = func_0896E4EC(cfg, work, work_size);
    if (r != 0) {
        goto fail;
    }
    return 0;
fail:
    criFs_FinalizeLibrary();
    return r;
}
