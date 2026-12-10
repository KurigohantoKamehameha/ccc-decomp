#include "game/stl.h"

namespace {

struct Item {
    int index;
    unsigned char text[0x60];
    int value;
    int extra;
};

struct Owner {
    char pad[0x1240];
    List<Item> list;
};

}

extern "C" char *strcpy(char *, const char *);
extern "C" void func_0886BC0C(Owner *owner, int index, const char *text, int value, int extra)
{
    if (index < 0) {
        return;
    }

    Item item;
    item.index = index;
    strcpy((char *)item.text, text);
    item.value = value;
    item.extra = extra;
    owner->list.push_back(item);
}
