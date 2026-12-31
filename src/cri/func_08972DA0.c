#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
struct Binder { char pad00[0x18]; int kind; char pad1C[0xC]; REF(const char) dir; };
struct Info { int f[5]; int size; int f18; int found; };
extern const char D_08A22000[UNSIZED];
extern void *memset(void *, int, UAddr);
extern void func_08984A78(int, const char *, int);
extern int func_0896EB50(void);
extern void func_08972A78(struct Binder *, const char *, struct Info *, int *);
extern void func_0896F42C(struct Info *);
extern void func_0897D7B0(char *, unsigned, const char *, const char *);
extern void func_0896FF04(struct Info *, const char *, char *, int);
extern long long func_08971EB0(const char *);

int func_08972DA0(struct Binder *binder, const char *path, long long *size)
{
    struct Info info;
    char full[0x200];
    int handled = 0;
    long long result = -1;
    struct Binder *current = binder;
    memset(full, 0, 0x200);
    if (size != 0)
        *size = result;
    if (size == 0 || path == 0) {
        func_08984A78(0, D_08A22000, -2);
        return -2;
    }
    if (func_0896EB50() != 0)
        current = 0;
    if (current != 0) {
        func_08972A78(binder, path, &info, &handled);
        if (handled != 0 && info.found != 0) {
            *size = (unsigned)info.size;
            return 0;
        }
    } else {
        func_0896F42C(&info);
    }
    if (handled != 1 && current != 0 && current->kind == 2 && current->dir != 0)
        func_0897D7B0(full, 0x200, current->dir, path);
    else
        func_0896FF04(&info, path, full, 0x200);
    result = func_08971EB0(full);
    *size = result;
    return result < 0 ? -1 : 0;
}
