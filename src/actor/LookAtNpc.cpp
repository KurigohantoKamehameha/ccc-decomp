#include "game/ref.h"
#include "game/addr.h"
#include "game/look_at_npc_funcs.h"

extern "C" unsigned int LookAtNpc_HasParams(int charaId)
{
    int ids = 0;
    int count = 0;
    int found = LookAtNpc_FindInTable1(charaId, &ids, &count);
    if (found == 1)
        return 1;
    return LookAtNpc_FindInTable2(charaId, &ids, &count);
}

struct LookAtNpcParams {
    REF(const int) ids;
    int count;
    int f8;
    int charaId;
};

extern "C" {
extern LookAtNpcParams g_LookAtNpcParams1[7];
extern LookAtNpcParams g_LookAtNpcParams2[6];
}

int LookAtNpc_FindInTable1(int charaId, int *ids, int *count)
{
    for (unsigned int i = 0; i < 7; i++) {
        if (charaId == g_LookAtNpcParams1[i].charaId) {
            *ids = (Addr)g_LookAtNpcParams1[i].ids;
            *count = g_LookAtNpcParams1[i].count;
            return 1;
        }
    }
    return 0;
}

int LookAtNpc_FindInTable2(int charaId, int *ids, int *count)
{
    for (unsigned int i = 0; i < 6; i++) {
        if (charaId == g_LookAtNpcParams2[i].charaId) {
            *ids = (Addr)g_LookAtNpcParams2[i].ids;
            *count = g_LookAtNpcParams2[i].count;
            return 1;
        }
    }
    return 0;
}
