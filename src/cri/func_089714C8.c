#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
struct Item { int status, f04; int path[6]; int f20, binder, f28, loader, f30, f34; };
struct Work { char pad00[0x20]; int list[0x74]; REF(struct Item) item; };
struct List { int count; REF(struct Item) items; int loader, index; };
struct Binder { char pad00[0x18]; int kind; char pad1C[0x20]; union { REF(struct Work) work; REF(struct List) list; } u; };
extern const char D_08A21E8C[UNSIZED];
extern int func_0896FA2C(int);
extern int func_0896FAC4(Addr, Addr, int *);
extern void func_0897AC98(Addr);
extern int func_0897AA30(int *);
extern void func_0897C300(Addr, int *);
extern void func_089848EC(int, const char *);
extern void *func_08974B84(int *);
extern void func_08974B58(int *);

int func_089714C8(struct Binder *binder)
{
    int state, i;
    struct Item *item;
    struct List *list;
    if (binder->kind == 4) {
        item = binder->u.work->item;
        if (item != 0) {
            if (item->path[0] != 0) {
                switch (item->status) {
                case 2:
                    if (item->loader == 0) {
                        if (func_0897AA30(&item->loader) != 0) {
                            func_089848EC(1, D_08A21E8C);
                            return 1;
                        }
                    } else {
                        func_0897C300(item->loader, &state);
                        if (state == 1)
                            return 1;
                    }
                    if (func_0896FAC4(item->loader, item->f20, item->path) != 0)
                        item->status = 3;
                    else
                        item->status = 4;
                case 3:
                    if (item->status == 3) {
                        state = func_0896FA2C(item->loader);
                        if (state != 2)
                            return 1;
                        item->status = 4;
                    }
                    func_0897AC98(item->loader);
                    item->path[0] = 0;
                    item->loader = 0;
                    break;
                }
            }
            binder->u.work->item = 0;
        }
        if (func_08974B84(binder->u.work->list) != 0) {
            func_08974B58(binder->u.work->list);
            return 1;
        }
        return 0;
    } else if (binder->kind == 5) {
        list = binder->u.list;
        item = list->items;
        if (list->loader == 0)
            return 0;
        if (list->index >= 0) {
            if (func_0896FA2C(list->loader) != 2)
                return 1;
            item += list->index;
            item->path[0] = 0;
        }
        if (list->index == -1)
            list->index = 0;
        for (i = list->index; i < list->count; i++, item++) {
            if (func_0896FAC4(list->loader, item->loader, item->path) == 1) {
                list->index = i;
                return 1;
            }
        }
        func_0897AC98(list->loader);
        list->loader = 0;
    }
    return 0;
}
