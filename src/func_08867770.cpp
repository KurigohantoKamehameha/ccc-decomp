#include "game/stl.h"

namespace {

struct Item {
    int index;
    int count;
    int value;
    int extra;
};
struct Owner {
    char pad[0x11EC];
    List<Item> list;
};
}

extern "C" void func_08867770(Owner *owner, int index, int count, int value, int extra)
{
    if (index < 0 || count <= 0) {
        return;
    }

    Item item;
    item.index = index;
    item.count = count;
    item.value = value;
    item.extra = extra;
    owner->list.push_back(item);
}
