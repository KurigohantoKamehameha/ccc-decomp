#include "game/addr.h"
#include "game/unsized.h"
struct Writer { char pad00[0xC]; int work[31]; int binder, group, status; unsigned kind; int handle, thread; char padA0[8]; char a8, a9, aa, ab; char ac; char padAD[3]; int fB0; char padB4[8]; int path, fC0; };
extern const char D_08A24680[UNSIZED], D_08A24604[UNSIZED], D_08A24610[UNSIZED], D_08A24638[UNSIZED];
extern void func_08984A78(int, const char *, int);
extern void func_089848EC(int, const char *);
extern int func_08978794(int, unsigned *, int *);
extern int func_0897DE38(unsigned);
extern int func_0897FF34(Addr, int, int, int, int, int, int, int, int, long long, long long, int, long long);
extern int func_0897FF1C(Addr);
extern int func_0897FF2C(Addr);
extern void func_0897FB74(void);
extern void func_0897F2D0(int *, int, void (*)(void), struct Writer *);

int func_0897F9A0(struct Writer *writer, long long offset, long long size, int buffer, long long limit)
{
    int result;
    if (writer->status == 1) {
        func_089848EC(0, D_08A24680);
        return -1;
    }
    if (offset < 0 || size < 0 || limit < 0) {
        func_08984A78(0, D_08A24604, -2);
        return -1;
    }
    writer->status = 0;
    writer->ac = 0;
    if (func_08978794(writer->path, &writer->kind, &writer->handle) != 0) {
        func_089848EC(0, D_08A24610);
        writer->status = 3;
        return -1;
    }
    if (writer->kind >= 8) {
        func_089848EC(0, D_08A24638);
        writer->status = 3;
        return -1;
    }
    writer->group = func_0897DE38(writer->kind);
    result = func_0897FF34(writer->binder, writer->handle, writer->fC0, writer->a9, writer->aa, writer->ab, writer->path, writer->fB0, writer->a8, offset, size, buffer, limit);
    if (result != 0)
        return result;
    if (func_0897FF1C(writer->binder) == 6) {
        writer->fC0 = func_0897FF2C(writer->binder);
        writer->status = 2;
        return 0;
    }
    func_0897F2D0(writer->work, writer->thread, func_0897FB74, writer);
    writer->status = 1;
    return 0;
}
