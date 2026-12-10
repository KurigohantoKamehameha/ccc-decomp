#include "game/stl.h"
namespace {
struct Owner;
struct Item {
    int id;
    Owner *owner;
    int first[2];
    int second[2];
    int third[2];
    int extra;
    Item()
    {
        extra = -1;
        id = -1;
        owner = 0;
        for (int i = 0; i < 2; ++i) {
            third[i] = -1;
            second[i] = -1;
            first[i] = -1;
        }
    }
};
struct Owner {
    char pad[0xE8];
    List<Item> list;
};
}
extern "C" void func_088630F0(Owner *owner, int id, int a0, int b0, int c0, int a1, int b1, int c1, int extra)
{
    Item item;
    item.owner = owner;
    item.id = id;
    item.first[0] = a0;
    item.second[0] = b0;
    item.third[0] = c0;
    item.first[1] = a1;
    item.second[1] = b1;
    item.third[1] = c1;
    item.extra = extra;
    owner->list.push_back(item);
}
