#include "game/stl.h"

namespace {

struct Item {
    int index;
    int value;
    int extra;
    float first;
    float second;
    int flags;
};
struct Owner {
    char pad[0x11DC];
    List<Item> list;
};
}

extern "C" void func_08866EA0(Owner *owner, int index, int value, int extra, int flags, float first, float second)
{
    if (index < 0) {
        return;
    }

    Item item;
    item.index = index;
    item.value = value;
    item.extra = extra;
    item.first = first;
    item.second = second;
    item.flags = flags;
    owner->list.push_back(item);
}
