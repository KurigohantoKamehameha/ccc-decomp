#include "game/ref.h"

struct Binder {
    char pad00[0xC];
    int f0C;
    char pad10[8];
    int kind;
    int type;
    int status;
};
extern int D_08AF0D3C;
extern int D_08AF0D44;
extern int D_08AF0D4C;
extern REF(void) D_08AF0D30;
extern const char D_08A219B0[];
extern const char D_08A21A04[];
extern struct Binder *func_0896EBD0(void *);
extern void func_089848EC(int, const char *);

struct Binder *criFsBinder_Create(void)
{
    struct Binder *binder;
    void *heap = D_08AF0D30;
    if (D_08AF0D3C <= D_08AF0D4C) {
        func_089848EC(0, D_08A219B0);
        return 0;
    }
    binder = func_0896EBD0(heap);
    if (binder == 0) {
        func_089848EC(0, D_08A21A04);
        return 0;
    }
    D_08AF0D4C++;
    if (D_08AF0D4C > D_08AF0D44)
        D_08AF0D44 = D_08AF0D4C;
    binder->kind = 2;
    binder->type = 7;
    binder->f0C = 0;
    binder->status = 2;
    return binder;
}
