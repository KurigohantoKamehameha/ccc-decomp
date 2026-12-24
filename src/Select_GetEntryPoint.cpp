#include "game/select.h"
#include "game/flag_funcs.h"
#include "game/select_funcs.h"

extern "C" {
int Select_GetEntryPoint(Select *o)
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
