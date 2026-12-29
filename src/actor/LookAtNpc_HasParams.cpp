#include "game/look_at_npc_funcs.h"

unsigned int LookAtNpc_HasParams(int charaId)
{
    int ids = 0;
    int count = 0;
    if (LookAtNpc_FindInTable1(charaId, &ids, &count) == 1)
        return 1;
    return LookAtNpc_FindInTable2(charaId, &ids, &count);
}
