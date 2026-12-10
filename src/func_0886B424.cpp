#include "game/stl.h"

namespace {

struct Item {
    int index;
    int value;
    float amount;
    int extra;
    int flags;
};
struct Owner {
    char pad[0x1234];
    List<Item> list;
};
}

extern "C" void func_0886B424(Owner *owner, int index, int value, int extra, int flags, float amount)
{
    if (!owner || index < 0) {
        return;
    }

    Item item;
    item.index = index;
    item.value = value;
    item.amount = amount;
    item.extra = extra;
    item.flags = flags;
    owner->list.push_back(item);
}
