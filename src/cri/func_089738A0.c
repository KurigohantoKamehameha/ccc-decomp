#include "game/addr.h"
#include "game/unsized.h"
struct Info { int f00, f04; long long offset; int size, extract, f18, binder; };
struct List { char pad00[0x1A0]; int f1A0; char pad1A4[0x1C]; };
extern int D_08AF0F78;
extern const char D_08A222CC[UNSIZED], D_08A222A4[UNSIZED];
extern void func_08984A78(int, const char *, int);
extern void func_089848EC(int, const char *);
extern int func_089700CC(void);
extern void *func_08973BC0(int);
extern void func_08973C38(void *);
extern void func_08972A78(int, int, struct Info *, int *);
extern void func_08970240(Addr, int, struct Info *, int, char *, int);
extern int strlen(const char *);
extern int func_089702B8(int);
extern void func_08974914(struct List *, char *, int);
extern void func_089757A0(struct List *, int);
extern void *func_08974BD8(struct List *, char *, struct Info *);
extern void func_0897524C(struct List *);
extern int func_08975774(struct List *);
extern void func_0896E640(void);
extern void func_08985F94(int);
extern int func_08974D40(int);
extern int func_089757A8(struct List *);
extern void func_08974B28(struct List *);

int func_089738A0(int binder, int path, char *work, int size, int *needed)
{
    struct Info info;
    int found = 0;
    void *memory = 0;
    char *name, *buffer;
    struct List *list;
    int status, count, other;
    if (path == 0 || needed == 0) {
        func_08984A78(0, D_08A222CC, -2);
        return -2;
    }
    *needed = -1;
    if (size < func_089700CC() + 0x338) {
        if (size < 0x338)
            work = 0;
        if (D_08AF0F78 == 0) {
            func_089848EC(0, D_08A222A4);
            return -2;
        }
    }
    if (work == 0) {
        work = (char *)func_08973BC0(0x338);
        size = 0x338;
        if (work == 0)
            return -1;
        memory = work;
    }
    func_08972A78(binder, path, &info, &found);
    name = (char *)(((UAddr)work + 0x1F) & ~0x1F);
    func_08970240(binder, path, &info, found, name, 0x100);
    list = (struct List *)(((UAddr)name + strlen(name) + 0x20) & ~0x1F);
    buffer = (char *)(list + 1);
    size -= buffer - work;
    if (func_089702B8(info.binder) == 3)
        info.binder = 0;
    func_08974914(list, buffer, size);
    func_089757A0(list, 1);
    if (func_08974BD8(list, name, &info) == 0) {
        if (memory != 0)
            func_08973C38(memory);
        return -1;
    }
    while (1) {
        func_0897524C(list);
        status = func_08975774(list);
        if (status == 0x12)
            break;
        if (status < 0)
            break;
        func_0896E640();
        func_08985F94(1);
    }
    count = func_08974D40(list->f1A0);
    other = func_089757A8(list);
    *needed = (count < other ? other : count) + 0x338;
    func_08974B28(list);
    if (memory != 0)
        func_08973C38(memory);
    return status == 0x12 ? 0 : -1;
}
