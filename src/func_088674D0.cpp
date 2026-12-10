#include "game/stl.h"

struct Item {
    int index;
    int count;
    int extra;
};

struct Owner {
    char pad[0x11E8];
    List<Item> list;
};

extern "C" void func_088674D0(Owner *owner, int index, int count, int extra)
{
    if (index < 0 || count <= 0) {
        return;
    }

    Item item;
    item.index = index;
    item.count = count;
    item.extra = extra;
    owner->list.push_back(item);
}
