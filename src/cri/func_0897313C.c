#include "game/addr.h"
#include "game/unsized.h"
struct Request { int kind, id; };
struct Info { int f[8]; int size; int f24; };
extern const char D_08A22208[UNSIZED], D_08A221AC[UNSIZED], D_08A221D0[UNSIZED];
extern int D_08AF0D54;
extern void func_08984A78(int, const char *, int);
extern void func_089848EC(int, const char *);
extern void *func_08972F38(void *);
extern void criCs_Enter(Addr);
extern void criCs_Leave(Addr);
extern int func_08975E84(void *, void *, int);
extern int func_08975C3C(void *, void *, int);
extern int func_08975CB4(void *, void *, int);

int func_0897313C(void *binder, struct Request *request, int *size)
{
    int found = 0;
    void *reader;
    struct Info info;
    if (binder == 0) {
        func_08984A78(0, D_08A22208, -2);
        return -2;
    }
    reader = func_08972F38(binder);
    if (reader == 0) {
        func_089848EC(0, D_08A221AC);
        return -1;
    }
    info.f[0] = 0;
    info.f[1] = 0;
    info.f[2] = 0;
    info.f[3] = 0;
    info.f[4] = 0;
    info.f[5] = 0;
    info.f[6] = 0;
    info.f[7] = 0;
    info.size = 0;
    info.f24 = 0;
    criCs_Enter(D_08AF0D54);
    if (request->kind == 1)
        found = func_08975E84(reader, &info, request->id);
    else if (request->kind == 0)
        found = func_08975C3C(reader, &info, request->id);
    else if (request->kind == 2)
        found = func_08975CB4(reader, &info, request->id);
    criCs_Leave(D_08AF0D54);
    if (found != 1) {
        func_089848EC(0, D_08A221D0);
        return -1;
    }
    if (size != 0)
        *size = info.size;
    return 0;
}
