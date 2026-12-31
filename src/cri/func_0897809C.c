#include "game/addr.h"
#include "game/unsized.h"
struct Loader { char pad00[0x220]; int result, error, f228, f22C, f230, count, f238, f23C, f240, done; char pad248[0xC]; int state; char pad258[0x68]; int retry; };
extern const char D_08A22E54[UNSIZED];
extern int func_08977B2C(struct Loader *);
extern int func_08977D34(struct Loader *);
extern void func_08978050(struct Loader *);
extern void func_089781F8(struct Loader *);
extern void func_089775B4(struct Loader *, Addr, long long, int, int);
extern void func_089848EC(int, const char *);

int func_0897809C(struct Loader *loader)
{
    int state = loader->state;
    switch (state) {
    case 1:
        if (func_08977B2C(loader) == 0 && loader->done < loader->count)
            break;
        loader->state = 2;
        break;
    case 2:
        if (func_08977D34(loader) != 0)
            break;
        if (loader->error != 0) {
            if (loader->retry != 0) {
                loader->state = 5;
            } else {
                loader->state = 6;
                loader->result = 3;
            }
        } else if (loader->f228 != 0) {
            loader->state = 6;
            loader->result = 3;
        } else if (loader->done >= loader->count) {
            func_08978050(loader);
            loader->result = 2;
            loader->state = 3;
        }
        break;
    case 4:
        func_089781F8(loader);
        state = loader->state;
        if (state != 0)
            break;
    case 0:
    case 3:
    case 6:
        func_08978050(loader);
        break;
    case 5:
        loader->result = 0;
        loader->state = 0;
        func_089775B4(loader, loader->f22C, loader->f230, loader->f23C, loader->f238);
        break;
    default:
        func_089848EC(0, D_08A22E54);
        break;
    }
    return loader->result;
}
