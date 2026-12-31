#include "game/ref.h"
#include "game/addr.h"

struct Item { int status; int f04[8]; int binder; int f28[4]; };
struct List { int count; REF(struct Item) items; };
struct Binder { char pad00[0x18]; int kind; char pad1C[0x20]; REF(struct List) list; };
extern struct Binder *func_08974404(Addr);

int func_08971888(struct Binder *self)
{
    int changed = 0;
    int i;
    int count = self->list->count;
    struct Item *item = self->list->items;
    struct Binder *binder;
    for (i = 0; i < count; i++, item++) {
        binder = func_08974404(item->binder);
        if (item->status == 6)
            continue;
        if (binder == 0)
            continue;
        if (binder->kind != 0)
            continue;
        item->status = 6;
        changed++;
    }
    return changed;
}
