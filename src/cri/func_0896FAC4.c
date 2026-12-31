#include "game/ref.h"
#include "game/addr.h"

struct Info { REF(const char) path; char pad04[0x18]; int binder; };
struct Binder { char pad00[0x18]; unsigned kind; };
extern struct Binder *func_08974404(Addr);
extern void func_0897C424(void *, int);
extern int func_0897B06C(void *, const char *, void *, long long, long long, int, long long);

int func_0896FAC4(void *loader, void *buffer, struct Info *info)
{
    if (info->path == 0 || buffer == 0)
        return 0;
    if (info->binder != 0) {
        struct Binder *binder = func_08974404(info->binder);
        if (binder->kind == 4 || binder->kind == 5)
            return 0;
    }
    func_0897C424(loader, 1);
    func_0897B06C(loader, info->path, buffer, 0, 0, 0, 0);
    return 1;
}
