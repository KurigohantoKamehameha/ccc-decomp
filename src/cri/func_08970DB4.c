#include "game/ref.h"
#include "game/addr.h"

struct Link { int kind; char pad04[0x20]; int next; };
struct Item { char pad00[0x1F0]; REF(struct Link) link; };
struct Node { char pad00[0x1C]; int kind; char pad20[0x1C]; REF(struct Item) item; };
extern struct Node *func_08974404(Addr);

struct Item *func_08970DB4(struct Node *node)
{
    struct Node *current = node;
    struct Item *item;
again:
    item = current->item;
    if (item == 0)
        return 0;
    if (current->kind == 2)
        return item;
    if (current->kind != 3)
        return 0;
    if (item->link == 0)
        return 0;
    if (item->link->next != 0) {
        current = func_08974404(item->link->next);
        if (current != 0)
            goto again;
    }
    return item->link->kind == 2 ? item : 0;
}
