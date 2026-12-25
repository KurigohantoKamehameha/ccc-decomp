#include "game/look_at_npc_funcs.h"

extern "C" {
unsigned int LookAtNpc_HasParams(int id)
{
    int first = 0;
    int second = 0;
    if (LookAtNpc_FindInTable1(id, &first, &second) == 1) {
        return 1;
    }
    return LookAtNpc_FindInTable2(id, &first, &second);
}
}
