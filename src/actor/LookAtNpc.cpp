#include "game/look_at_npc_funcs.h"

struct LookAtNpcParams {
    const int *ids;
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
            *ids = (int)g_LookAtNpcParams1[i].ids;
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
            *ids = (int)g_LookAtNpcParams2[i].ids;
            *count = g_LookAtNpcParams2[i].count;
            return 1;
        }
    }
    return 0;
}
