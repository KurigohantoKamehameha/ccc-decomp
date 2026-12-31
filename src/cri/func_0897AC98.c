#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
extern int D_08AF14D8;
extern const char D_08A239B0[UNSIZED], D_08A239BC[UNSIZED];
extern void func_08984A78(int, const char *, int);
extern void func_0897AD98(void *);
extern void *func_0897C704(Addr);
extern void func_0897C654(Addr);
extern int func_0897B170(void *, long long, long long, int, long long);
extern void func_0897AE04(void *);
extern void func_08984F9C(void *, void *);
struct Loader { REF(void) pool; char pad04[0xA4]; int reader; char padAC[0x20]; char fCC, fCD, fCE, fCF; };

static inline void release(struct Loader *loader)
{
    if (loader->pool == 0)
        return;
    func_08984F9C(loader->pool, loader);
}

int func_0897AC98(struct Loader *loader)
{
    void *busy, *pool;
    if (D_08AF14D8 == 0) {
        func_08984A78(0, D_08A239BC, -6);
        return -6;
    }
    if (loader == 0) {
        func_08984A78(0, D_08A239B0, -2);
        return -2;
    }
    func_0897AD98(loader);
    if (loader->reader != 0) {
        if (loader->fCC == 0 && loader->fCF != 0) {
            busy = func_0897C704(loader->reader);
            if (busy != 0)
                func_0897B170(loader, 0, 0, 0, 0);
            func_0897AE04(loader);
        }
        func_0897C654(loader->reader);
        loader->reader = 0;
    }
    pool = loader->pool;
    if (pool != 0)
        func_08984F9C(pool, loader);
    return 0;
}
