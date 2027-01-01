#include "game/ref.h"
#include "game/addr.h"

struct Holder { int loader, f04; long long size; };
extern int D_08AF2534;
extern int func_0897E590(REF(struct Holder) *);
extern int func_0897AA30(struct Holder *);
extern void func_0897C424(Addr, int);
extern int func_0897B12C(Addr, int, int);
extern int func_0897B170(Addr, long long, long long, int, long long);
extern int func_0897E820(Addr, int);
extern int func_0897B1B8(Addr, long long *);
extern void func_0897E60C(struct Holder *);

struct Holder *func_0897E6C8(int binder, int path)
{
    REF(struct Holder) holder;
    if (func_0897E590(&holder) != 0)
        return 0;
    if (func_0897AA30(holder) != 0)
        return 0;
    func_0897C424(holder->loader, 0);
    if (func_0897B12C(holder->loader, binder, path) != 0) {
        func_0897E60C(holder);
        return 0;
    }
    if (func_0897B170(holder->loader, 0, 0, 0, 0) != 0) {
        func_0897E60C(holder);
        return 0;
    }
    if (func_0897E820(holder->loader, 0) != 2) {
        func_0897E60C(holder);
        return 0;
    }
    if (func_0897B1B8(holder->loader, &holder->size) != 0) {
        func_0897E60C(holder);
        return 0;
    }
    if (D_08AF2534 == 1) {
        func_0897C424(holder->loader, 1);
        func_0897B170(holder->loader, 0, 0, 0, 0);
        func_0897E820(holder->loader, 0);
    }
    return holder;
}
