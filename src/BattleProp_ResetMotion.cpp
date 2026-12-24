#include "game/battle_prop.h"

struct Y {
    char pad[0x80];
    int c;
    int d;
    char pad2[0x1C0 - 0x88];
    unsigned char b;
};

extern "C" void BattleProp_ResetMotion(struct BattleProp **p)
{
    struct BattleProp *z = *p;
    if (z) {
        struct Y *y = ((struct Y *)z->model);
        if (y) {
            y->c = 0;
            y->d = 0;
        }
    }
}
