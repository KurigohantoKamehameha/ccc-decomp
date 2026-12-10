#include "game/stl.h"

namespace {

struct Item {
    int index;
    unsigned char enabled;
    int kind;
    int extra;
};
struct Owner {
    char pad[0x11E0];
    List<Item> list;
};
}

extern "C" void func_088671D0(Owner *owner, int index, unsigned char enabled, int kind, int extra)
{
    if (index < 0) {
        return;
    }
    if (kind < 0) {
        return;
    }
    if (kind >= 6) {
        return;
    }

    Item item;
    item.index = index;
    item.enabled = enabled;
    item.kind = kind;
    item.extra = extra;
    owner->list.push_back(item);
}
