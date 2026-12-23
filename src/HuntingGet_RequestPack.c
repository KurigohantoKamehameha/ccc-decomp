#include "game/funcs.h"
#include "game/hunting_get.h"
void func_08893FE4(int);
extern char D_089BC030[1], D_089BC044[1];

void HuntingGet_RequestPack(HuntingGet *o)
{
    o->phase = 0;
    o->step = 10;
    func_08893FE4(0);
    if (o->state < 2) { if (o->state >= 0) Pak_Request(D_089BC030, 0, -1, 0, 0); } else if (o->state < 4) Pak_Request(D_089BC044, 0, -1, 0, 0);
}
