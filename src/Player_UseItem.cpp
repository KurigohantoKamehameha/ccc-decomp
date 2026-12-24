#include "game/funcs.h"
#include "game/item_param.h"
#include "game/actor_funcs.h"

struct Packet {
    unsigned char a;
    int b, c, d, e, f14, f18, f1C;
    unsigned char f20;
    int f24, f28, f2C, f30, f34, f38;
    float f3C;
    int f40;

    Packet()
    {
        b = -1;
        e = -1;
        d = -1;
        c = -1;
        a = 0;
        f18 = 0;
        f14 = 0;
        f1C = 0;
        f20 = 0;
        f40 = 0;
        f38 = 0;
        f34 = 0;
        f30 = 0;
        f2C = 0;
        f28 = 0;
        f24 = 0;
        f3C = 0;
    }
};

extern "C" int FieldStatus_IsKnownType(int);
extern "C" void FieldStatus_Add(int, int, int, int), Actor_ApplyFieldEffect(Packet *);

extern "C" int Player_UseItem(int category, int index)
{
    ItemParam *item = (ItemParam *)(Item_Find(category, index));
    if (item) {
        Actor_FindByKind(0);
        Packet p;
        if (FieldStatus_IsKnownType(item->effect1))
            FieldStatus_Add(-1, item->effect1, 0, 0);
        p.b = 0;
        p.c = category;
        p.d = index;
        Actor_ApplyFieldEffect(&p);
        return 1;
    }
    return 0;
}
