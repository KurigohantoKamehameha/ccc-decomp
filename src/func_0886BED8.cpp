#include "game/stl.h"

namespace {

struct Item {
    int index;
    unsigned char enabled;
    int value;
    int extra;
};
struct Owner {
    char pad[0x1244];
    List<Item> list;
};
}

extern "C" void func_0886BED8(Owner *owner, int index, unsigned char enabled, int value, int extra)
{
    if (index < 0) {
        return;
    }

    Item item;
    item.index = index;
    item.enabled = enabled;
    item.value = value;
    item.extra = extra;
    owner->list.push_back(item);
}
