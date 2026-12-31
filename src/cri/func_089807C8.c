#include "game/addr.h"
#include "game/unsized.h"
extern const char D_08A248B0[UNSIZED];
extern volatile int D_08AF2548, D_08AF254C;
extern int func_0898066C(int, int, int *);
extern void func_08984A78(int, const char *, int);
extern void *memset(void *, int, UAddr);
extern int func_08984BEC(int, int, void *, int);

int func_089807C8(int count, int size, void *work, int workSize)
{
    int needed[4];
    if (func_0898066C(count, size, needed) != 0 || workSize < needed[0]) {
        func_08984A78(0, D_08A248B0, -3);
        return -1;
    }
    if (workSize == 0)
        return 0;
    memset(work, 0, workSize);
    D_08AF2548 = func_08984BEC((size + 7) / 8 * 8 + 200, count, work, workSize);
    if (D_08AF2548 == 0)
        return -1;
    D_08AF254C = size;
    return 0;
}
