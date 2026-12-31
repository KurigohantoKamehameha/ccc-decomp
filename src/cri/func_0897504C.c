#include "game/ref.h"
#include "game/addr.h"

struct Work { char pad00[0x174]; int size; char pad178[0x20]; REF(void) heap; };
extern const char D_08A22558[], D_08A225AC[], D_08A2260C[];
extern void func_08974F1C(struct Work *, Addr, int *, int *, int *);
extern int func_08984910(int, const char *, int);
extern int func_089848EC(int, const char *);

void func_0897504C(struct Work *work)
{
    int a = 0, b = 0, c = 0;
    int need;
    func_08974F1C(work, 0, &a, &b, &c);
    need = a + b + c;
    if (work->heap != 0)
        func_089848EC(0, D_08A22558);
    else if (work->size < need)
        func_08984910(0, D_08A225AC, need - work->size);
    else
        func_08984910(0, D_08A2260C, need);
}
