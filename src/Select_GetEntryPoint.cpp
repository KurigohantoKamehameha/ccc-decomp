#include "game/funcs.h"
#include "game/select.h"

extern "C" {
int Select_GetEntryPoint(struct Select *o)
{
    switch (o->row) {
    case 0:
        return 4;
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return Flag_Get(0x2A) == 0;
    case 4:
        return 1;
    }
    return 0;
}
}
