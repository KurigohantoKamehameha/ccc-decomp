#include "game/ref.h"
#include "game/addr.h"

struct Link { int kind; char pad04[0x30]; int value; };
struct Item { char pad00[0x1F0]; REF(struct Link) link; };
struct Node { char pad00[0x1C]; int kind; char pad20[0x1C]; REF(struct Item) item; };
extern const char D_08A21DC0[];
extern struct Node *func_08974404(Addr);
extern int func_08984A78(int, const char *, int);

int func_08971000(int id, int *out)
{
    struct Node *node;
    struct Link *link;
    if (out != 0)
        *out = 0;
    node = func_08974404(id);
    if (node == 0 || out == 0) {
        func_08984A78(0, D_08A21DC0, -2);
        return -2;
    }
    if (node->kind != 3)
        return -1;
    link = node->item->link;
    if (link == 0)
        return -1;
    if (link->kind != 2)
        *out = link->value;
    return 0;
}
