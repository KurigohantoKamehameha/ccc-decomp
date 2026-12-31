#include "game/addr.h"
#include "game/unsized.h"
extern int D_08AF0D30, D_08AF0D60, D_08AF0F7C, D_08AF0F78;
extern char D_08AF1108[UNSIZED], D_08AF10F4[UNSIZED];
extern const char D_08A22384[UNSIZED];
extern void func_089848EC(int, const char *);
extern void criCs_Enter(Addr);
extern void criCs_Leave(Addr);
extern int func_08973C84(void);
extern int func_08973CE0(void);
extern void func_08976230(int *, void *, void *, void *, int);
extern void func_089762C8(void *, void *, int);

int func_08973D34(void *lock, void *unlock, int arg)
{
    if (D_08AF0D30 == 0) {
        func_089848EC(0, D_08A22384);
        return -1;
    }
    criCs_Enter(D_08AF0D60);
    if (lock != 0) {
        func_08976230(&D_08AF0F7C, D_08AF1108, lock, unlock, arg);
        func_089762C8(func_08973C84, func_08973CE0, D_08AF0F7C);
        func_08976230(&D_08AF0F78, D_08AF10F4, func_08973C84, func_08973CE0, D_08AF0F7C);
    } else {
        func_089762C8(0, 0, 0);
        func_08976230(&D_08AF0F78, D_08AF10F4, 0, 0, 0);
    }
    criCs_Leave(D_08AF0D60);
    return 0;
}
