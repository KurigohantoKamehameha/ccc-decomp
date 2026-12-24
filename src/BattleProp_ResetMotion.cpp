#include "game/battle_prop.h"
#include "game/battle_prop_funcs.h"

struct Y {
    char pad[0x80];
    int c;
    int d;
    char pad2[0x1C0 - 0x88];
    unsigned char b;
};

void BattleProp_ResetMotion(BattleProp **battleProp)
{
    struct BattleProp *z = *battleProp;
    if (z) {
        struct Y *y = ((struct Y *)z->model);
        if (y) {
            y->c = 0;
            y->d = 0;
        }
    }
}
