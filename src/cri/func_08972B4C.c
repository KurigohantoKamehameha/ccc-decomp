#include "game/ref.h"
#include "game/addr.h"

struct Info { int f0, f4, f8, fC, f10, f14; };
struct Request { REF(struct Info) file; REF(const char) path; int id, mode; struct Info info; int f28[11]; int f54; int f58[2]; };
extern int func_0896FE88(const char *, int *);
extern int func_08972850(int, struct Request *, Addr, Addr);
extern void func_08972B10(struct Info *, void *);
extern int func_08972CB0(int, int, void *, struct Info *, int, int);

int func_08972B4C(int binder, const char *path, int mode, void *file, struct Info *info, int arg)
{
    struct Request request;
    int id, found;
    if (binder != 0 && mode != 1 && func_0896FE88(path, &id) != 0)
        return func_08972CB0(binder, id, file, info, arg, 0);
    request.path = path;
    request.id = -1;
    request.mode = mode;
    request.f28[0] = 0;
    request.f54 = 0;
    request.file = file;
    request.info.f0 = 0;
    request.info.f14 = 0;
    found = func_08972850(binder, &request, 0, arg);
    if (found == 0 && file != 0) {
        if (info != 0) {
            *info = request.info;
        } else {
            func_08972B10(&request.info, file);
        }
    } else if (info != 0) {
        info->f0 = 0;
        info->f4 = 0;
        info->f8 = 0;
        info->fC = 0;
        info->f10 = 0;
        info->f14 = 0;
    }
    return found;
}
