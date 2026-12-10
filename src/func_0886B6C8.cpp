#include "game/stl.h"

namespace {

struct Item {
    int index;
    int first;
    int second;
    int third;
    int extra;
};
struct Owner {
    char pad[0x1238];
    List<Item> list;
};
}

extern "C" void func_0886B6C8(Owner *owner, int index, int first, int second, int third, int extra)
{
    if (index < 0) {
        return;
    }

    Item item;
    item.index = index;
    item.first = first;
    item.second = second;
    item.third = third;
    item.extra = extra;
    owner->list.push_back(item);
}
