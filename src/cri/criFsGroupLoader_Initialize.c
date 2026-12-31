#include "game/ref.h"
#include "game/unsized.h"
struct Pools { int loaders, groups; REF(void) loaderPool; REF(void) groupPool; };
extern int D_08AF143C;
extern REF(struct Pools) D_08AF1440;
extern struct Pools D_08AF1444;
extern const char D_08A23008[UNSIZED], D_08A23054[UNSIZED], D_08A23090[UNSIZED];
extern void func_089848EC(int, const char *);
extern int func_08984BB0(int, int);
extern void *func_08984BEC(int, int, char *, int);
extern void func_08978304(struct Pools *);

int criFsGroupLoader_Initialize(int loaders, int groups, char *work, int size)
{
    struct Pools *pools = &D_08AF1444;
    int loaderSize, groupSize;
    if (D_08AF143C != 0) {
        func_089848EC(0, D_08A23090);
        return -1;
    }
    D_08AF143C = 1;
    if (loaders == 0)
        return 0;
    if (D_08AF1440 != 0)
        return -1;
    if (loaders <= 0 || groups <= 0) {
        func_089848EC(0, D_08A23008);
        return -1;
    }
    loaderSize = func_08984BB0(0x2C8, loaders);
    groupSize = func_08984BB0(0x10, groups);
    if (size < loaderSize + groupSize) {
        func_089848EC(0, D_08A23054);
        return -1;
    }
    if (loaders > 0) {
        pools->loaderPool = func_08984BEC(0x2C8, loaders, work, loaderSize);
        work += loaderSize;
        pools->loaders = loaders;
    }
    if (groups > 0) {
        pools->groupPool = func_08984BEC(0x10, groups, work, groupSize);
        pools->groups = groups;
    }
    if (pools->loaderPool == 0 || pools->groupPool == 0) {
        func_08978304(pools);
        return -1;
    }
    D_08AF1440 = pools;
    return 0;
}
