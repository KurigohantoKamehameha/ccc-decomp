#include "game/funcs.h"
void func_08893FE4(int);
extern char D_089BC030[1], D_089BC044[1];
typedef struct O { char pad[0x50]; int f50; int f54; int f58; } O;
void HuntingGet_RequestPack(O *o)
{
    o->f54 = 0;
    o->f58 = 10;
    func_08893FE4(0);
    if (o->f50 < 2) { if (o->f50 >= 0) Pak_Request(D_089BC030, 0, -1, 0, 0); } else if (o->f50 < 4) Pak_Request(D_089BC044, 0, -1, 0, 0);
}
