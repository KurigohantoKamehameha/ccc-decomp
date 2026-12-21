#include "game/stl.h"

namespace {

struct Item {
    int index;
    int value;
    int f8;
    int extra;
    int flags;
    int f14;
    int f18;
    float x;
    float y;
    float z;
    unsigned char kind;
};

struct Owner {
    char pad[0x98];
    int current;
    char gap[0x1154];
    List<Item> list;
};

}

extern "C" void func_0886C1CC(Owner *);
extern "C" void func_08867A38(Owner *owner, int index, int value, int target, int extra, int flags, int mode, int state)
{
    if ((index | target) < 0) {
        return;
    }

    Item item;
    item.index = index;
    item.value = value;
    item.f8 = target;
    item.extra = extra;
    item.flags = flags;
    item.f14 = mode;
    item.f18 = state;
    item.kind = 0;
    owner->list.push_back(item);
    if (index == owner->current) {
        func_0886C1CC(owner);
    }
}
