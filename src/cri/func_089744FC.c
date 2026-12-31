#include "game/ref.h"
#include "game/addr.h"

struct Work { int state; REF(void) loader; char pad08[0x148]; int path; int f154; long long offset; long long base; int binder; };
extern void func_0897C448(void *, int *);
extern int func_0897AF9C(void *, int, Addr, long long, long long, Addr, long long);
extern int func_0897B06C(void *, int, int, long long, long long, int, long long);

int func_089744FC(struct Work *work, int buffer, long long size)
{
    if (work->path == 0)
        func_0897C448(work->loader, &work->path);
    if (work->path == 0) {
        return func_0897AF9C(work->loader, 0, work->binder, work->offset + work->base, size, buffer, size);
    }
    return func_0897B06C(work->loader, work->path, work->binder, work->offset + work->base, size, buffer, size);
}
