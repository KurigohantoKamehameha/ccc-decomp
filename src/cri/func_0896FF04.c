#include "game/addr.h"

struct Request { char pad00[0x18]; int offset; int binder; };
struct Binder { char pad00[0x18]; int kind; };
extern struct Binder *func_08974404(Addr);
extern void func_0897D7B0(Addr, int, Addr, Addr);
extern void func_0897D498(int, int, int);

void func_0896FF04(struct Request *request, int path, int out, int size)
{
    struct Binder *binder = func_08974404(request->binder);
    if (binder == 0)
        func_0897D498(out, size, path);
    else if (binder->kind == 3)
        func_0897D7B0(out, size, request->offset, path);
    else
        func_0897D498(out, size, request->offset);
}
