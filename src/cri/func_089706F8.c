#include "game/ref.h"
#include "game/addr.h"

extern int func_08978794(const char *, int *, int *);
extern int func_0897AA30(REF(void) *);
extern void func_0897C424(void *, int);
extern void func_0897AF9C(void *, int, const char *, long long, long long, Addr, long long);

void *func_089706F8(const char *path, REF(void) *loader, int *device, int *error)
{
    int a, b;
    REF(void) handle;
    *error = 0;
    if (func_08978794(path, &a, &b) != 0) {
        *error = 3;
        return 0;
    }
    if (func_0897AA30(&handle) != 0)
        return 0;
    func_0897C424(handle, 0);
    func_0897AF9C(handle, 0, path, 0, 0, 0, 0);
    *device = b;
    *loader = handle;
    return handle;
}
