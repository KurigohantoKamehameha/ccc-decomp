#include "game/addr.h"

struct Binder { char pad00[0x20]; int status; };
extern const char D_08A21EC4[];
extern struct Binder *func_08974404(Addr);
extern void func_08971754(Addr, struct Binder *);
extern int func_08984A78(int, const char *, int);

int func_089717E4(Addr id, int *status)
{
    struct Binder *binder;
    if (id == 0 || status == 0) {
        func_08984A78(0, D_08A21EC4, -2);
        return -2;
    }
    binder = func_08974404(id);
    if (binder == 0) {
        *status = 4;
        return 0;
    }
    func_08971754(id, binder);
    binder = func_08974404(id);
    if (binder == 0)
        *status = 4;
    else
        *status = binder->status;
    return 0;
}
