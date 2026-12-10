#include "game/stl.h"

namespace {

struct Item {
    int index;
    float amount;
    int value;
    int extra;
};
struct Owner {
    char pad[0x11F8];
    List<Item> list;
};
}

extern "C" void func_0886827C(Owner *owner, int index, unsigned int value, int extra, float amount)
{
    if ((int)(value | index) < 0) {
        return;
    }

    Item item;
    item.index = index;
    item.amount = amount;
    item.value = value;
    item.extra = extra;
    owner->list.push_back(item);
}
