#include "game/ref.h"
#include "game/addr.h"

struct Work { int state; REF(void) loader; char pad08[0x144]; int mode; int path; char pad154[0x14]; int buffer; };
extern void func_0897C424(void *, int);
extern void func_0897C1E8(void *);
extern int func_0897AC98(void *);
extern void func_0897B06C(void *, int, int, long long, long long, int, long long);

int func_089745EC(struct Work *work, int again)
{
    if (work->loader == 0)
        return;
    if (work->mode == 1)
        func_0897C424(work->loader, 0);
    else
        func_0897C424(work->loader, 1);
    if (again != 0 && work->path != 0 && work->mode != 1) {
        func_0897B06C(work->loader, work->path, work->buffer, 0, 0, 0, 0);
        work->state = 0x13;
        return;
    }
    func_0897C1E8(work->loader);
    func_0897AC98(work->loader);
    work->loader = 0;
    if (work->path != 0 && work->mode != 1)
        work->path = 0;
}
