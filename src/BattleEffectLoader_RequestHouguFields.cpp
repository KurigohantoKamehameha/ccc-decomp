#include "game/battle_effect_loader_funcs.h"
#include "game/field_map_funcs.h"

extern "C" {
typedef struct O {
    char p[0x390];
    void *slot[3];
} O;

void BattleEffectLoader_RequestHouguFields(void *loader)
{
    int i;
    int k;
    for (i = 1; i < 3; i++) {
        if (((O *)loader)->slot[i] && (k = BattleEffectLoader_FindHouguFieldId((int)((O *)loader), i != 1)) != -1)
            FieldMap_RequestPak((FieldMap *)(((O *)loader)->slot[i]), k);
    }
}
}
