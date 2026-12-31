#include "game/ref.h"
#include "game/unsized.h"
struct Binder { char pad00[0x18]; int f18; };
struct Group { char pad00[0xC]; REF_FUNCTION(void, callback, (void)); char pad10[8]; int f18, f1C, f20; int crc; char pad28[0x10]; int f38; unsigned size; };
extern REF(struct Binder) D_08AF0D30;
extern int D_08AF0D50, D_08AF0D40, D_08AF0D48, D_08AF0D38;
extern const char D_08A21B7C[UNSIZED], D_08A21BD4[UNSIZED];
extern struct Group *func_0896EBD0(struct Binder *);
extern void func_0897D498(int, int, void *);
extern void func_0896FB7C(void);
extern void func_089848EC(int, const char *);

struct Group *func_0896FF9C(struct Binder *binder, void *path, int size, int work, int a, int b)
{
    struct Group *group;
    if (binder == 0)
        binder = D_08AF0D30;
    if (binder->f18 == 0)
        return 0;
    if (D_08AF0D50 >= D_08AF0D40) {
        func_089848EC(0, D_08A21B7C);
        return 0;
    }
    group = func_0896EBD0(binder);
    if (group == 0) {
        func_089848EC(0, D_08A21BD4);
        return 0;
    }
    D_08AF0D50++;
    D_08AF0D48 = D_08AF0D48 < D_08AF0D50 ? D_08AF0D50 : D_08AF0D48;
    if (path != 0)
        func_0897D498(group->crc, D_08AF0D38, path);
    group->callback = func_0896FB7C;
    group->f18 = a;
    group->f1C = b;
    group->f20 = 1;
    group->f38 = work;
    group->size = (size + 0x1F) & ~0x1F;
    return group;
}
