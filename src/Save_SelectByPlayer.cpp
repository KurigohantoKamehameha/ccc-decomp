extern "C" {
#include "game/save.h"
#include "game/save_funcs.h"

int Save_SelectByPlayer(int id)
{
    if (id == -1)
        return -1;
    if (g_Save.playerProfile == 1 && ((id >> 16) & 0xFFFF))
        return (id >> 16) & 0xFFFF;
    return id & 0xFFFF;
}
}
