#include "game/select.h"
#include "game/select_funcs.h"

extern "C" {
int Select_GetItemColor(Select *p, int id)
{
    if (Select_GetCurrentArea(p) == id || Select_GetAreaId(p, id) < 0)
        return 0xFF808080;
    if (p->row == id)
        return 0xFF48300D;
    return -1;
}
}
