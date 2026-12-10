#include "game/stl.h"

namespace {

struct Item {
    int index;
    int value;
    int extra;
    float x;
    float y;
    float z;
    int flags;
};

struct Owner {
    char pad[0x1230];
    List<Item> list;
};

}

extern "C" void func_0886AB94(Owner *owner, int index, int value, int extra, int flags, float x, float y, float z)
{
    if (index < 0) {
        return;
    }

    Item item;
    item.index = index;
    item.value = value;
    item.extra = extra;
    item.x = x;
    item.y = y;
    item.z = z;
    item.flags = flags;
    owner->list.push_back(item);
}
