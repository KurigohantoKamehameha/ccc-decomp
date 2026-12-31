#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
extern int D_08AF14D8, D_08AF14E4, D_08AF14E8, D_08AF14EC;
extern const char D_08A23988[UNSIZED], D_08A238CC[UNSIZED], D_08A23920[UNSIZED], D_08A2392C[UNSIZED];
extern void func_08984A78(int, const char *, int);
extern void func_089848EC(int, const char *);
extern struct Loader *func_08984DC8(Addr, int);
extern int func_0897C614(void *);
extern int func_0897AC98(struct Loader *);
extern void func_0897C608(Addr, void *, void *);
extern void func_0897ABA4(void);
struct Loader { int pool; REF(void) work; int f08; char pad0C[0x1C]; char f28[0x80]; int reader; char padAC[0x23]; char fCF, fD0; char padD1[0x6F]; char f140[4]; };

int criFsLoader_Create(REF(struct Loader) *out, int kind)
{
    struct Loader *loader;
    int pool, reader;
    void *work;
    if (out == 0) {
        func_08984A78(0, D_08A23988, -2);
        return -2;
    }
    *out = 0;
    if (D_08AF14D8 == 0) {
        func_089848EC(0, D_08A238CC);
        return -1;
    }
    if (kind == 0)
        pool = D_08AF14E4;
    else
        pool = D_08AF14E8;
    loader = func_08984DC8(pool, 0);
    if (loader == 0) {
        func_089848EC(0, D_08A2392C);
        return -1;
    }
    reader = func_0897C614(loader->f28);
    loader->reader = reader;
    work = loader->f140;
    if (reader == 0) {
        func_08984A78(0, D_08A23920, -3);
        func_0897AC98(loader);
        return -3;
    }
    loader->work = work;
    loader->pool = pool;
    loader->f08 = D_08AF14EC;
    loader->fD0 = loader->fCF = 1;
    func_0897C608(reader, func_0897ABA4, loader);
    *out = loader;
    return 0;
}
