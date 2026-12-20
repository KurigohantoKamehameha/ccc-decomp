#include "game/funcs.h"
#include "game/protos.h"
typedef struct L { char p[0x60]; } L;
typedef struct O { L l[3]; } O;
void func_0888CCBC(O *o)
{
    int i;
    for (i = 0; i < 3; i++) Layout_Draw(&o->l[i]);
}
